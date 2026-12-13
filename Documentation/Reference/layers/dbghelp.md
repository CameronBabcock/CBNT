# CBNT Tier 3 `dbghelp.dll` Reference (`DbgHelpExports.h` — `268` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `dbghelp.dll` (`CbNt::Layers::DbgHelp`).

**Total Documented Entries:** `268` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `dbghelp!Ordinal_1101`

**Kind:** `OrdinalOnly` | **Ordinal:** `1101` | **RVA:** `0x164760` | **CC:** `stdcall` | **x86 stack:** `40B`

Performs `dbghelp` `sym enum source lines ex` operation in `dbghelp.dll` (exported by ordinal `#1101`; PDB symbol `SymEnumSourceLinesEx`); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!EnumSourceLines`, `dbghelp!FreeIt`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!EnumSourceLines`, `dbghelp!FreeIt`
- **Callers (1 across corpus):** `dbghelp!SymEnumSourceLines`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1101(HANDLE process, std::uint64_t baseOfDll, const char* objName, const char* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::uint32_t flags, void* callback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base of dll. |
| 2 | `objName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying obj name. |
| 3 | `fileName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying file name. |
| 4 | `lineNumber` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying line number. |
| 5 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 7 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 8 | `userContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing user context storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1101(nullptr, 0ULL, "", "", 0U, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1102`

**Kind:** `OrdinalOnly` | **Ordinal:** `1102` | **RVA:** `0x164850` | **CC:** `stdcall` | **x86 stack:** `40B`

Performs `dbghelp` `sym enum source lines ex w` operation in `dbghelp.dll` (exported by ordinal `#1102`; PDB symbol `SymEnumSourceLinesExW`); delegates to `dbghelp!EnumSourceLines`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumSourceLines`
- **Callers (2 across corpus):** `dbgeng!EnumSourceLines::EnumByName`, `dbghelp!SymEnumSourceLinesW`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1102(HANDLE process, std::uint64_t baseOfDll, const wchar_t* objName, const wchar_t* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::uint32_t flags, void* callback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base of dll. |
| 2 | `objName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying obj name. |
| 3 | `fileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying file name. |
| 4 | `lineNumber` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying line number. |
| 5 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 7 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 8 | `userContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing user context storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1102(nullptr, 0ULL, L"", L"", 0U, nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1103`

**Kind:** `OrdinalOnly` | **Ordinal:** `1103` | **RVA:** `0x164BE0` | **CC:** `stdcall` | **x86 stack:** `24B`

Performs `dbghelp` `sym get line from addr ex w64` operation in `dbghelp.dll` (exported by ordinal `#1103`; PDB symbol `SymGetLineFromAddrExW64`); delegates to `dbghelp!SymGetLineFromInlineContextExW`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`
- **Callers (1 across corpus):** `dbgeng!Breakpoint::GetSourceLineEx`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1103(void* objectContext, std::uint64_t value64, void* context, std::uint32_t* outValue, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 4 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1103(nullptr, 0ULL, nullptr, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1104`

**Kind:** `OrdinalOnly` | **Ordinal:** `1104` | **RVA:** `0x164CF0` | **CC:** `stdcall` | **x86 stack:** `28B`

Performs `dbghelp` `sym get line from name ex w64` operation in `dbghelp.dll` (exported by ordinal `#1104`; PDB symbol `SymGetLineFromNameExW64`); delegates to `ucrtbase!memset`, `dbghelp!FindProcessEntry`, `dbghelp!FindModule`, `dbghelp!GetLineFromName`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_ZState_BD6C & 0x100`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`, `dbghelp!FindModule`, `dbghelp!GetLineFromName`, `dbghelp!sciw2llinew`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!FindSourceFileInHintList`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!SymGetLineFromNameEx64`, `dbghelp!SymGetLineFromNameW64`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1104(void* objectContext, const std::uint16_t* inputWords, const std::uint16_t* inputWords2, std::uint32_t flags, void* context, std::int32_t* outInt, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `inputWords2` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words2. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 5 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 6 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_MOD_NOT_FOUND`, `ERROR_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::int32_t outIntVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1104(nullptr, nullptr, nullptr, 0U, nullptr, &outIntVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1105`

**Kind:** `OrdinalOnly` | **Ordinal:** `1105` | **RVA:** `0x1653E0` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `dbghelp` `sym get line next ex w64` operation in `dbghelp.dll` (exported by ordinal `#1105`; PDB symbol `SymGetLineNextExW64`); delegates to `dbghelp!GetLineNextPrev`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!GetLineNextPrev`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1105(void* objectContext, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1105(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1106`

**Kind:** `OrdinalOnly` | **Ordinal:** `1106` | **RVA:** `0x165490` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `dbghelp` `sym get line prev ex w64` operation in `dbghelp.dll` (exported by ordinal `#1106`; PDB symbol `SymGetLinePrevExW64`); delegates to `dbghelp!GetLineNextPrev`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!GetLineNextPrev`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1106(void* objectContext, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1106(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1107`

**Kind:** `OrdinalOnly` | **Ordinal:** `1107` | **RVA:** `0xEFE0` | **CC:** `stdcall` | **x86 stack:** `24B`

Performs `dbghelp` `sym get line from addr ex64` operation in `dbghelp.dll` (exported by ordinal `#1107`; PDB symbol `SymGetLineFromAddrEx64`); delegates to `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1107(void* objectContext, std::uint64_t value64, void* context, std::uint32_t* outValue, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 4 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1107(nullptr, 0ULL, nullptr, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1108`

**Kind:** `OrdinalOnly` | **Ordinal:** `1108` | **RVA:** `0x164C20` | **CC:** `stdcall` | **x86 stack:** `28B`

Performs `dbghelp` `sym get line from name ex64` operation in `dbghelp.dll` (exported by ordinal `#1108`; PDB symbol `SymGetLineFromNameEx64`); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!SymGetLineFromNameExW64`, `dbghelp!FreeIt`, `dbghelp!llinew2lline`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymGetLineFromNameExW64`, `dbghelp!FreeIt`, `dbghelp!llinew2lline`
- **Callers (1 across corpus):** `dbghelp!SymGetLineFromName64`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1108(void* objectContext, const char* text, const char* text2, std::uint32_t flags, void* context, std::int32_t* outInt, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `text` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text. |
| 2 | `text2` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying text2. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 5 | `outInt` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out int on output. |
| 6 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::int32_t outIntVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1108(nullptr, "", "", 0U, nullptr, &outIntVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1109`

**Kind:** `OrdinalOnly` | **Ordinal:** `1109` | **RVA:** `0x165350` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `dbghelp` `sym get line next ex64` operation in `dbghelp.dll` (exported by ordinal `#1109`; PDB symbol `SymGetLineNextEx64`); delegates to `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`
- **Callers (1 across corpus):** `dbghelp!SymGetLineNext64`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1109(void* objectContext, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1109(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1110`

**Kind:** `OrdinalOnly` | **Ordinal:** `1110` | **RVA:** `0x165400` | **CC:** `stdcall` | **x86 stack:** `12B`

Performs `dbghelp` `sym get line prev ex64` operation in `dbghelp.dll` (exported by ordinal `#1110`; PDB symbol `SymGetLinePrevEx64`); delegates to `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`
- **Callers (1 across corpus):** `dbghelp!SymGetLinePrev64`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1110(void* objectContext, void* context, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1110(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1115`

**Kind:** `OrdinalOnly` | **Ordinal:** `1115` | **RVA:** `0xF930` | **CC:** `stdcall` | **x86 stack:** `36B`

Performs `dbghelp` `sym get line from inline context ex` operation in `dbghelp.dll` (exported by ordinal `#1115`; PDB symbol `SymGetLineFromInlineContextEx`); delegates to `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Callers (1 across corpus):** `dbghelp!SymGetLineFromInlineContext`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1115(void* objectContext, std::uint64_t value64, std::uint32_t flags, void* context, std::uint64_t value642, std::uint32_t* outValue, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `value642` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value642. |
| 5 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 6 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1115(nullptr, 0ULL, 0U, nullptr, 0ULL, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1116`

**Kind:** `OrdinalOnly` | **Ordinal:** `1116` | **RVA:** `0xFB30` | **CC:** `stdcall` | **x86 stack:** `36B`

Performs `dbghelp` `sym get line from inline context ex w` operation in `dbghelp.dll` (exported by ordinal `#1116`; PDB symbol `SymGetLineFromInlineContextExW`); delegates to `ucrtbase!memset`, `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_ZState_BD6C & 0x20`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!srcline2sciw`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FindLineInSource`, `dbghelp!GetModuleForDLLBase`, `dbghelp!ValidateInlineFrame`, `dbghelp!diaGetLineFromAddr`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `dbgeng!GetLineFromAddr`, `dbghelp!SymGetLineFromAddrEx64`, `dbghelp!SymGetLineFromAddrExW64`, `dbghelp!SymGetLineFromInlineContextEx`, `dbghelp!SymGetLineFromAddr64`, `dbghelp!SymGetLineFromAddrW64`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1116(void* objectContext, std::uint64_t value64, std::uint32_t flags, void* context, std::uint64_t value642, std::uint32_t* outValue, void* context2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `value642` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value642. |
| 5 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 6 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_ADDRESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1116(nullptr, 0ULL, 0U, nullptr, 0ULL, &outValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1117`

**Kind:** `OrdinalOnly` | **Ordinal:** `1117` | **RVA:** `0x164640` | **CC:** `stdcall` | **x86 stack:** `28B`

Performs `dbghelp` `sym enum source files ex` operation in `dbghelp.dll` (exported by ordinal `#1117`; PDB symbol `SymEnumSourceFilesEx`); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!EnumSourceFiles`, `dbghelp!FreeIt`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `ntdll!RtlSetLastWin32Error`, `dbghelp!EnumSourceFiles`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!SymEnumSourceFiles`, `dbghelp!srcfiles`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1117(HANDLE process, std::uint64_t baseOfDll, const char* mask, void* remappingPrefs, void* callback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base of dll. |
| 2 | `mask` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying mask. |
| 3 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 4 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 5 | `userContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing user context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1117(nullptr, 0ULL, "", nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1118`

**Kind:** `OrdinalOnly` | **Ordinal:** `1118` | **RVA:** `0x1646F0` | **CC:** `stdcall` | **x86 stack:** `28B`

Performs `dbghelp` `sym enum source files ex w` operation in `dbghelp.dll` (exported by ordinal `#1118`; PDB symbol `SymEnumSourceFilesExW`); delegates to `dbghelp!EnumSourceFiles`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!EnumSourceFiles`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymEnumSourceFilesW`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1118(HANDLE process, std::uint64_t baseOfDll, const wchar_t* mask, void* remappingPrefs, void* callback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base of dll. |
| 2 | `mask` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying mask. |
| 3 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 4 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 5 | `userContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing user context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1118(nullptr, 0ULL, L"", nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!Ordinal_1119`

**Kind:** `OrdinalOnly` | **Ordinal:** `1119` | **RVA:** `0x164A20` | **CC:** `stdcall` | **x86 stack:** `20B`

Performs `dbghelp` `sym find next matching inline frame` operation in `dbghelp.dll` (exported by ordinal `#1119`; PDB symbol `SymFindNextMatchingInlineFrame`); delegates to `dbghelp!FindProcessEntry`, `dbghelp!FindNextMatchingInlineFrame`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FindNextMatchingInlineFrame`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!Debugger::TargetComposition::Host::StackProviderInje`, `dbgeng!TargetInfo::GetInlineStackFramesForServiceUnwind`
- **Signature:** `std::uint32_t CBNT_WINAPI Ordinal_1119(HANDLE process, std::uint64_t address, std::uint32_t inlineContext, std::int32_t* outHasMore)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying address. |
| 2 | `inlineContext` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying inline context. |
| 3 | `outHasMore` | `std::int32_t*` | `out` | `8/4B` | Pointer (`std::int32_t*`) to caller-supplied storage receiving out has more on output. |

- **Returns:** `std::uint32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::int32_t outHasMoreVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1119(nullptr, 0ULL, 0U, &outHasMoreVal);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!Ordinal_1120`

**Kind:** `OrdinalOnly` | **Ordinal:** `1120` | **RVA:** `0x1648E0` | **CC:** `stdcall` | **x86 stack:** `28B`

Performs `dbghelp` `sym enum symbols for xfg hash w` operation in `dbghelp.dll` (exported by ordinal `#1120`; PDB symbol `SymEnumSymbolsForXfgHashW`); delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!diaEnumSymForXfgHash`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!diaEnumSymForXfgHash`, `dbghelp!quit`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!LookupXfgFunctionSignatures`
- **Signature:** `std::int32_t CBNT_WINAPI Ordinal_1120(HANDLE process, std::uint64_t baseOfDll, std::uint64_t xfgHash, void* callback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base of dll. |
| 2 | `xfgHash` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying xfg hash. |
| 3 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing user context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeOrdinal_1120(nullptr, 0ULL, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!DbgHelpCreateUserDump`

**Kind:** `Function` | **Ordinal:** `1131` | **RVA:** `0x1701C0` | **CC:** `stdcall` | **x86 stack:** `12B`

Build 26340 `Debug Support` constant-return stub for `help create user dump` in `dbghelp.dll` (accepts `3` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `false`.
- **Signature:** `std::int32_t CBNT_WINAPI DbgHelpCreateUserDump(const char* fileName, void* callback, void* userData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying file name. |
| 1 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 2 | `userData` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing user data storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeDbgHelpCreateUserDump("", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!DbgHelpCreateUserDumpW`

**Kind:** `Function` | **Ordinal:** `1132` | **RVA:** `0x1701C0` | **CC:** `stdcall` | **x86 stack:** `12B`

Build 26340 `Debug Support` constant-return stub for `help create user dump w` in `dbghelp.dll` (accepts `3` ABI parameter(s)): returns `false` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `false`.
- **Signature:** `std::int32_t CBNT_WINAPI DbgHelpCreateUserDumpW(const wchar_t* fileName, void* callback, void* userData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying file name. |
| 1 | `callback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback storage. |
| 2 | `userData` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing user data storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeDbgHelpCreateUserDumpW(L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumDirTree`

**Kind:** `Function` | **Ordinal:** `1133` | **RVA:** `0x16A5A0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumdirtree)

Enumerates all occurrences of the specified file in the specified directory tree.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!ansi2wcs`, `dbghelp!lEnumDirTree`, `dbghelp!wcs2ansi`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SearchTreeForFile`
- **Signature:** `std::int32_t CBNT_WINAPI EnumDirTree(HANDLE hProcess, const char* rootPath, const char* inputPathName, char* outputPathBuffer, void* cb, void* data)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in, opt` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `rootPath` | `const char*` | `in` | `8/4B` | The path where the function should begin searching for the file. |
| 2 | `inputPathName` | `const char*` | `in` | `8/4B` | The name of the file to be found. You can specify a partial path. |
| 3 | `outputPathBuffer` | `char*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the full path of the file. If the function fails or does not find a matching file, this buffer will still contain the last full path that was found. This parameter is optional and can be NULL . |
| 4 | `cb` | `void*` | `in, opt` | `8/4B` | An application-defined callback function, or NULL . For more information, see EnumDirTreeProc . |
| 5 | `data` | `void*` | `in, opt` | `8/4B` | The user-defined data or NULL . This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char outputPathBufferBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeEnumDirTree(nullptr, "", "", outputPathBufferBuf, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumDirTreeW`

**Kind:** `Function` | **Ordinal:** `1134` | **RVA:** `0x16A6D0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumdirtreew)

Enumerates all occurrences of the specified file in the specified directory tree.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!lEnumDirTree`
- **Callers (2 across corpus):** `dbghelp!FindExecutable`, `dbghelp!SearchTreeForFileW`
- **Signature:** `std::int32_t CBNT_WINAPI EnumDirTreeW(HANDLE hProcess, const wchar_t* rootPath, const wchar_t* inputPathName, wchar_t* outputPathBuffer, void* cb, void* data)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in, opt` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `rootPath` | `const wchar_t*` | `in` | `8/4B` | The path where the function should begin searching for the file. |
| 2 | `inputPathName` | `const wchar_t*` | `in` | `8/4B` | The name of the file to be found. You can specify a partial path. |
| 3 | `outputPathBuffer` | `wchar_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the full path of the file. If the function fails or does not find a matching file, this buffer will still contain the last full path that was found. This parameter is optional and can be NULL . |
| 4 | `cb` | `void*` | `in, opt` | `8/4B` | An application-defined callback function, or NULL . For more information, see EnumDirTreeProc . |
| 5 | `data` | `void*` | `in, opt` | `8/4B` | The user-defined data or NULL . This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t outputPathBufferBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeEnumDirTreeW(nullptr, L"", L"", outputPathBufferBuf, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumerateLoadedModules`

**Kind:** `Function` | **Ordinal:** `1135` | **RVA:** `0x1659D0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumerateloadedmodules)

Enumerates the loaded modules for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `enumLoadedModulesCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~21 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!GetProcessModules`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!EnumerateLoadedModules64`
- **Signature:** `std::int32_t CBNT_WINAPI EnumerateLoadedModules(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process whose modules will be enumerated. |
| 1 | `enumLoadedModulesCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. For more information, see EnumerateLoadedModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeEnumerateLoadedModules(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumerateLoadedModules64`

**Kind:** `Function` | **Ordinal:** `1136` | **RVA:** `0x1659D0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumerateloadedmodules64)

Enumerates the loaded modules for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `enumLoadedModulesCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~21 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!GetProcessModules`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!EnumerateLoadedModules64`
- **Signature:** `std::int32_t CBNT_WINAPI EnumerateLoadedModules64(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process whose modules will be enumerated. |
| 1 | `enumLoadedModulesCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. For more information, see EnumerateLoadedModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeEnumerateLoadedModules64(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumerateLoadedModulesEx`

**Kind:** `Function` | **Ordinal:** `1137` | **RVA:** `0x165A30` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumerateloadedmodulesex)

Enumerates the loaded modules for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `enumLoadedModulesCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!GetProcessModules`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!EnumerateLoadedModulesEx`
- **Signature:** `std::int32_t CBNT_WINAPI EnumerateLoadedModulesEx(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process whose modules will be enumerated. |
| 1 | `enumLoadedModulesCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. For more information, see EnumerateLoadedModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeEnumerateLoadedModulesEx(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumerateLoadedModulesExW`

**Kind:** `Function` | **Ordinal:** `1138` | **RVA:** `0x165A90` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumerateloadedmodulesexw)

Enumerates the loaded modules for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `enumLoadedModulesCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~19 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!GetProcessModules`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!EnumerateLoadedModulesExW`
- **Signature:** `std::int32_t CBNT_WINAPI EnumerateLoadedModulesExW(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process whose modules will be enumerated. |
| 1 | `enumLoadedModulesCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. For more information, see EnumerateLoadedModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeEnumerateLoadedModulesExW(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!EnumerateLoadedModulesW64`

**Kind:** `Function` | **Ordinal:** `1139` | **RVA:** `0xA170` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-enumerateloadedmodulesw64)

Enumerates the loaded modules for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `enumLoadedModulesCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~19 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!GetProcessModules`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!EnumerateLoadedModulesW64`
- **Signature:** `std::int32_t CBNT_WINAPI EnumerateLoadedModulesW64(HANDLE hProcess, void* enumLoadedModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process whose modules will be enumerated. |
| 1 | `enumLoadedModulesCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. For more information, see EnumerateLoadedModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeEnumerateLoadedModulesW64(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!ExtensionApiVersion`

**Kind:** `Function` | **Ordinal:** `1140` | **RVA:** `0x153B00` | **CC:** `stdcall` | **x86 stack:** `0B`

Executes Kernel Executive `tension api version` operation in `dbghelp.dll`; operates directly in `dbghelp.dll` with `0` parameter(s).

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Signature:** `void* CBNT_WINAPI ExtensionApiVersion()`

- **Returns:** `void*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeExtensionApiVersion();
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindDebugInfoFile`

**Kind:** `Function` | **Ordinal:** `1141` | **RVA:** `0x16A730` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-finddebuginfofile)

Locates a debug (.dbg) file . To provide a callback function to verify the symbol file located, use the FindDebugInfoFileEx function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!FindDebugInfoFileEx`
- **Callers (2 across corpus):** `imagehlp!FindDebugInfoFile`, `imagehlp!UpdateDebugInfoFileEx`
- **Signature:** `HANDLE CBNT_WINAPI FindDebugInfoFile(const char* fileName, const char* symbolPath, char* debugFilePath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const char*` | `in` | `8/4B` | The name of the .dbg file that is desired. You can use a partial path. |
| 1 | `symbolPath` | `const char*` | `in` | `8/4B` | The path where symbol files are located. This can be multiple paths separated by semicolons. To retrieve the symbol path, use the SymGetSearchPath function. |
| 2 | `debugFilePath` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the full path of the .dbg file. This buffer must be at least MAX_PATH+1 characters. |

- **Returns:** If the function succeeds, the return value is an open handle to the .dbg file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
char debugFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindDebugInfoFile("", "", debugFilePathBuf);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindDebugInfoFileEx`

**Kind:** `Function` | **Ordinal:** `1142` | **RVA:** `0x16A750` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-finddebuginfofileex)

Locates the specified debug (.dbg) file . In `dbghelp.dll`, it accepts 5 parameter(s) (`fileName`, `symbolPath`, `debugFilePath`, `callback` (+1 more)); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!FindDbg`; returns `HANDLE`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!FindDbg`, `dbghelp!FreeIt`, `dbghelp!wcs2ansi`
- **Callers (2 across corpus):** `dbghelp!FindDebugInfoFile`, `imagehlp!FindDebugInfoFileEx`
- **Signature:** `HANDLE CBNT_WINAPI FindDebugInfoFileEx(const char* fileName, const char* symbolPath, char* debugFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const char*` | `in` | `8/4B` | The name of the .dbg file to locate. You can use a partial path. |
| 1 | `symbolPath` | `const char*` | `in` | `8/4B` | The path where symbol files are located. This can be multiple paths separated by semicolons. To retrieve the symbol path, use the SymGetSearchPath function. |
| 2 | `debugFilePath` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the full path of the .dbg file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in, opt` | `8/4B` | An application-defined callback function that verifies whether the correct file was found or the function should continue its search. For more information, see FindDebugInfoFileProc . This parameter may be NULL . |
| 4 | `callerData` | `void*` | `in, opt` | `8/4B` | Optional user-defined data to pass to the callback function. |

- **Returns:** If the function succeeds, the return value is an open handle to the .dbg file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
char debugFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindDebugInfoFileEx("", "", debugFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindDebugInfoFileExW`

**Kind:** `Function` | **Ordinal:** `1143` | **RVA:** `0x263E0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-finddebuginfofileexw)

Locates the specified debug (.dbg) file . In `dbghelp.dll`, it accepts 5 parameter(s) (`fileName`, `symbolPath`, `debugFilePath`, `callback` (+1 more)); delegates to `dbghelp!FindDbg`; returns `HANDLE`.

- **Internal Behavior / Modes:** Straight-line execution (~25 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!FindDbg`
- **Callers (1 across corpus):** `dbghelp!GetDebugData`
- **Signature:** `HANDLE CBNT_WINAPI FindDebugInfoFileExW(const wchar_t* fileName, const wchar_t* symbolPath, wchar_t* debugFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the .dbg file to locate. You can use a partial path. |
| 1 | `symbolPath` | `const wchar_t*` | `in` | `8/4B` | The path where symbol files are located. This can be multiple paths separated by semicolons. To retrieve the symbol path, use the SymGetSearchPath function. |
| 2 | `debugFilePath` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the full path of the .dbg file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in, opt` | `8/4B` | An application-defined callback function that verifies whether the correct file was found or the function should continue its search. For more information, see FindDebugInfoFileProc . This parameter may be NULL . |
| 4 | `callerData` | `void*` | `in, opt` | `8/4B` | Optional user-defined data to pass to the callback function. |

- **Returns:** If the function succeeds, the return value is an open handle to the .dbg file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t debugFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindDebugInfoFileExW(L"", L"", debugFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindExecutableImage`

**Kind:** `Function` | **Ordinal:** `1144` | **RVA:** `0x16A820` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-findexecutableimage)

Locates an executable file. To specify a callback function, use the FindExecutableImageEx function.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!FindExecutableImageEx`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (1 across corpus):** `imagehlp!FindExecutableImage`
- **Signature:** `HANDLE CBNT_WINAPI FindExecutableImage(const char* fileName, const char* symbolPath, char* imageFilePath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const char*` | `in` | `8/4B` | The name of the symbol file to be located. This parameter can be a partial path. |
| 1 | `symbolPath` | `const char*` | `in` | `8/4B` | The path where symbol files are located. This can be multiple paths separated by semicolons. To retrieve the symbol path, use the SymGetSearchPath function. |
| 2 | `imageFilePath` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the full path of the executable file. This buffer must be at least MAX_PATH+1 characters. |

- **Returns:** If the function succeeds, the return value is an open handle to the executable file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char imageFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindExecutableImage("", "", imageFilePathBuf);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindExecutableImageEx`

**Kind:** `Function` | **Ordinal:** `1145` | **RVA:** `0x16A840` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-findexecutableimageex)

Locates the specified executable file. In `dbghelp.dll`, it accepts 5 parameter(s) (`fileName`, `symbolPath`, `imageFilePath`, `callback` (+1 more)); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `HANDLE`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!CvtAnsi2Wcs`, `dbghelp!AnsiToUnicode`, `dbghelp!FreeIt`, `dbghelp!FindExe`, `dbghelp!CvtWcs2Ansi`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (2 across corpus):** `dbghelp!FindExecutableImage`, `imagehlp!FindExecutableImageEx`
- **Signature:** `HANDLE CBNT_WINAPI FindExecutableImageEx(const char* fileName, const char* symbolPath, char* imageFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const char*` | `in` | `8/4B` | The name of the symbol file to be located. This parameter can be a partial path. |
| 1 | `symbolPath` | `const char*` | `in` | `8/4B` | The path where symbol files are located. This string can contain multiple paths separated by semicolons. To retrieve the symbol path, use the SymGetSearchPath function. |
| 2 | `imageFilePath` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the full path of the executable file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in, opt` | `8/4B` | An application-defined callback function that verifies whether the correct executable file was found, or whether the function should continue its search. For more information, see FindExecutableImageProc . This parameter can be NULL . |
| 4 | `callerData` | `void*` | `in, opt` | `8/4B` | Optional user-defined data for the callback function. This parameter can be NULL . |

- **Returns:** If the function succeeds, the return value is an open handle to the executable file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char imageFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindExecutableImageEx("", "", imageFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindExecutableImageExW`

**Kind:** `Function` | **Ordinal:** `1146` | **RVA:** `0x16A940` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-findexecutableimageexw)

Locates the specified executable file. In `dbghelp.dll`, it accepts 5 parameter(s) (`fileName`, `symbolPath`, `imageFilePath`, `callback` (+1 more)); delegates to `dbghelp!FindExe`; returns `HANDLE`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!FindExe`
- **Callers (2 across corpus):** `dbgeng!FindImageFile`, `dbghelp!imgReadFromDisk`
- **Signature:** `HANDLE CBNT_WINAPI FindExecutableImageExW(const wchar_t* fileName, const wchar_t* symbolPath, wchar_t* imageFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the symbol file to be located. This parameter can be a partial path. |
| 1 | `symbolPath` | `const wchar_t*` | `in` | `8/4B` | The path where symbol files are located. This string can contain multiple paths separated by semicolons. To retrieve the symbol path, use the SymGetSearchPath function. |
| 2 | `imageFilePath` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the full path of the executable file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in, opt` | `8/4B` | An application-defined callback function that verifies whether the correct executable file was found, or whether the function should continue its search. For more information, see FindExecutableImageProc . This parameter can be NULL . |
| 4 | `callerData` | `void*` | `in, opt` | `8/4B` | Optional user-defined data for the callback function. This parameter can be NULL . |

- **Returns:** If the function succeeds, the return value is an open handle to the executable file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t imageFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindExecutableImageExW(L"", L"", imageFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!FindFileInPath`

**Kind:** `Function` | **Ordinal:** `1147` | **RVA:** `0x16A990` | **CC:** `stdcall` | **x86 stack:** `32B`

Searches for file in path within the DbgHelp symbol/image diagnostics; delegates to `dbghelp!SymFindFileInPath` (locates a symbol file or executable image).

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymFindFileInPath`
- **Callers (1 across corpus):** `imagehlp!FindFileInPath`
- **Signature:** `std::int32_t CBNT_WINAPI FindFileInPath(HANDLE hprocess, const char* searchPath, const char* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, char* filePath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hprocess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target hprocess. |
| 1 | `searchPath` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying search path. |
| 2 | `fileName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying file name. |
| 3 | `id` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing id storage. |
| 4 | `two` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying two. |
| 5 | `three` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying three. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 7 | `filePath` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for file path. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
char filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindFileInPath(nullptr, "", "", nullptr, 0U, 0U, 0U, filePathBuf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!FindFileInSearchPath`

**Kind:** `Function` | **Ordinal:** `1148` | **RVA:** `0x16A9E0` | **CC:** `stdcall` | **x86 stack:** `28B`

Searches for file in search path within the DbgHelp symbol/image diagnostics; delegates to `dbghelp!SymFindFileInPath` (locates a symbol file or executable image).

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymFindFileInPath`
- **Callers (1 across corpus):** `imagehlp!FindFileInSearchPath`
- **Signature:** `std::int32_t CBNT_WINAPI FindFileInSearchPath(HANDLE hprocess, const char* searchPath, const char* fileName, std::uint32_t one, std::uint32_t two, std::uint32_t three, char* filePath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hprocess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target hprocess. |
| 1 | `searchPath` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying search path. |
| 2 | `fileName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying file name. |
| 3 | `one` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying one. |
| 4 | `two` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying two. |
| 5 | `three` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying three. |
| 6 | `filePath` | `char*` | `in` | `8/4B` | Pointer to a writable narrow character buffer for file path. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
char filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeFindFileInSearchPath(nullptr, "", "", 0U, 0U, 0U, filePathBuf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!GetSymLoadError`

**Kind:** `Function` | **Ordinal:** `1149` | **RVA:** `0x32580` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-getsymloaderror)

Gets the last symbol load error. In `dbghelp.dll`, it takes no parameters; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `imagehlp!GetSymLoadError`
- **Signature:** `std::uint32_t CBNT_WINAPI GetSymLoadError()`

- **Returns:** The last symbol load error.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeGetSymLoadError();
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!GetTimestampForLoadedLibrary`

**Kind:** `Function` | **Ordinal:** `1150` | **RVA:** `0x155FF0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-gettimestampforloadedlibrary)

Retrieves the time stamp of a loaded image. In `dbghelp.dll`, it accepts 1 parameter(s) (`module`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!OutputModuleIdInfo`
- **Signature:** `std::uint32_t CBNT_WINAPI GetTimestampForLoadedLibrary(HMODULE module)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `module` | `HMODULE` | `in` | `8/4B` | The base address of an image that is mapped into memory by a call to the MapViewOfFile function. |

- **Returns:** If the function succeeds, the return value is the time stamp from the image. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeGetTimestampForLoadedLibrary(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!ImageDirectoryEntryToData`

**Kind:** `Function` | **Ordinal:** `1151` | **RVA:** `0x1FB00` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagedirectoryentrytodata)

Obtains access to image-specific data. This function has been superseded by the ImageDirectoryEntryToDataEx function. Use ImageDirectoryEntryToDataEx to retrieve the section header.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!ImageDirectoryEntryToDataEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `devinv!GetProcedureAddress`, `xwtpdui!sub_180026A48`, `xwtpw32!sub_1800152B8`
- **Signature:** `void* CBNT_WINAPI ImageDirectoryEntryToData(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `base` | `void*` | `in` | `8/4B` | The base address of the image. |
| 1 | `mappedAsImage` | `std::uint8_t` | `in` | `1/1B` | If this parameter is TRUE , the file is mapped by the system as an image. If the flag is FALSE , the file is mapped as a data file by the MapViewOfFile function. |
| 2 | `directoryEntry` | `std::uint16_t` | `in` | `2/2B` | The index number of the desired directory entry. This parameter can be one of the following values. |
| 3 | `size` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the size of the data for the directory entry, in bytes. |

- **Returns:** If the function succeeds, the return value is a pointer to the directory entry's data. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeImageDirectoryEntryToData(nullptr, 0U, 0U, &sizeVal);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!ImageDirectoryEntryToDataEx`

**Kind:** `Function` | **Ordinal:** `1152` | **RVA:** `0x20D10` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagedirectoryentrytodataex)

Locates a directory entry within the image header and returns the address of the data for the directory entry. This function returns the section header for the data located, if one exists.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!ImageNtHeader`, `dbghelp!ImageDirectoryEntryToData64`, `dbghelp!ImageDirectoryEntryToData32`, `ntdll!RtlSetLastWin32Error`, `dbghelp!ImageDirectoryEntryToDataRom`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!ProcClrDataTarget::GetMetadata`, `dbghelp!ImageDirectoryEntryToData`
- **Signature:** `void* CBNT_WINAPI ImageDirectoryEntryToDataEx(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size, IMAGE_SECTION_HEADER** foundHeader)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `base` | `void*` | `in` | `8/4B` | The base address of the image or data file. |
| 1 | `mappedAsImage` | `std::uint8_t` | `in` | `1/1B` | If the flag is TRUE , the file is mapped by the system as an image. If this flag is FALSE , the file is mapped as a data file by the MapViewOfFile function. |
| 2 | `directoryEntry` | `std::uint16_t` | `in` | `2/2B` | The directory entry to be located. The value must be one of the following values. |
| 3 | `size` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a variable that receives the size of the data for the directory entry that is located. |
| 4 | `foundHeader` | `void*` | `out, opt` | `8/4B` | A pointer to an IMAGE_SECTION_HEADER structure that receives the data. If the section header does not exist, this parameter is NULL . |

- **Returns:** If the function succeeds, the return value is a pointer to the data for the directory entry.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeImageDirectoryEntryToDataEx(void* base, std::uint8_t mappedAsImage, std::uint16_t directoryEntry, std::uint32_t* size, IMAGE_SECTION_HEADER** foundHeader);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!ImageNtHeader`

**Kind:** `Function` | **Ordinal:** `1153` | **RVA:** `0x20E50` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagentheader)

Locates the IMAGE_NT_HEADERS structure in a PE image and returns a pointer to the data.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!RtlpImageNtHeader`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (11 across corpus):** `dbgeng!LiveUserDebugServices::DbgIsModule32`, `dbgeng!EnumInProcImageExports`, `dbgeng!LiveUserDebugServices::GetImageArchitecture`, `dbgeng!ProcClrDataTarget::GetMetadata`, `dbgeng!MapImageFile`, `dbgeng!DbsSplayTreeRangeMap::RawAddPeImageSections`
- **Signature:** `void* CBNT_WINAPI ImageNtHeader(void* base)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `base` | `void*` | `in` | `8/4B` | The base address of an image that is mapped into memory by a call to the MapViewOfFile function. |

- **Returns:** If the function succeeds, the return value is a pointer to an IMAGE_NT_HEADERS structure. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_BAD_EXE_FORMAT`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeImageNtHeader(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!ImageRvaToSection`

**Kind:** `Function` | **Ordinal:** `1154` | **RVA:** `0x155F00` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagervatosection)

Locates a relative virtual address (RVA) within the image header of a file that is mapped as a file and returns a pointer to the section table entry for that RVA.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!ImageRvaToVa`
- **Signature:** `void* CBNT_WINAPI ImageRvaToSection(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ntHeaders` | `void*` | `in` | `8/4B` | A pointer to an IMAGE_NT_HEADERS structure. This structure can be obtained by calling the ImageNtHeader function. |
| 1 | `base` | `void*` | `in` | `8/4B` | This parameter is reserved. |
| 2 | `rva` | `std::uint32_t` | `in` | `4/4B` | The relative virtual address to be located. |

- **Returns:** If the function succeeds, the return value is a pointer to an IMAGE_SECTION_HEADER structure. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeImageRvaToSection(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!ImageRvaToVa`

**Kind:** `Function` | **Ordinal:** `1155` | **RVA:** `0x155F60` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagervatova)

Locates a relative virtual address (RVA) within the image header of a file that is mapped as a file and returns the virtual address of the corresponding byte in the file.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!ImageRvaToSection`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!ProcClrDataTarget::GetMetadata`
- **Signature:** `void* CBNT_WINAPI ImageRvaToVa(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva, IMAGE_SECTION_HEADER** lastRvaSection)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `ntHeaders` | `void*` | `in` | `8/4B` | A pointer to an IMAGE_NT_HEADERS structure. This structure can be obtained by calling the ImageNtHeader function. |
| 1 | `base` | `void*` | `in` | `8/4B` | The base address of an image that is mapped into memory through a call to the MapViewOfFile function. |
| 2 | `rva` | `std::uint32_t` | `in` | `4/4B` | The relative virtual address to be located. |
| 3 | `lastRvaSection` | `void*` | `in, opt` | `8/4B` | A pointer to an IMAGE_SECTION_HEADER structure that specifies the last RVA section. This is an optional parameter. When specified, it points to a variable that contains the last section value used for the specified image to translate an RVA to a VA. |

- **Returns:** If the function succeeds, the return value is the virtual address in the mapped file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeImageRvaToVa(IMAGE_NT_HEADERS* ntHeaders, void* base, std::uint32_t rva, IMAGE_SECTION_HEADER** lastRvaSection);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!ImagehlpApiVersion`

**Kind:** `Function` | **Ordinal:** `1156` | **RVA:** `0x16AA30` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagehlpapiversion)

Retrieves the version information of the DbgHelp library installed on the system. To indicate the version of the library with which the application was built, use the ImagehlpApiVersionEx function.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `imagehlp!ImagehlpApiVersion`
- **Signature:** `void* CBNT_WINAPI ImagehlpApiVersion()`

- **Returns:** The return value is a pointer to an API_VERSION structure.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeImagehlpApiVersion();
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!ImagehlpApiVersionEx`

**Kind:** `Function` | **Ordinal:** `1157` | **RVA:** `0x30330` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-imagehlpapiversionex)

Modifies the version information of the library used by the application.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~10 decompiled lines.
- **Callers (2 across corpus):** `dbgeng!CheckSessionInitialize`, `imagehlp!ImagehlpApiVersionEx`
- **Signature:** `void* CBNT_WINAPI ImagehlpApiVersionEx(void* appVersion)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `appVersion` | `void*` | `in` | `8/4B` | A pointer to an API_VERSION structure that contains valid version information for your application. |

- **Returns:** The return value is a pointer to an API_VERSION structure.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeImagehlpApiVersionEx(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!MakeSureDirectoryPathExists`

**Kind:** `Function` | **Ordinal:** `1158` | **RVA:** `0x13390` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-makesuredirectorypathexists)

Creates all the directories in the specified path, beginning with the root.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `FileAttributes & 0x10`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!LengthOfUntrustedStringA`, `dbghelp!pMemAlloc`, `dbghelp!CopyUntrustedMemory`, `dbghelp!LoadDynamicCalls`, `dbghelp!afnGetFileAttributes`, `kernelbase!GetLastError`, `dbghelp!FreeIt`, `kernelbase!CreateDirectoryA`, `dbghelp!CharNext`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtClose`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (1 across corpus):** `imagehlp!MakeSureDirectoryPathExists`
- **Signature:** `std::int32_t CBNT_WINAPI MakeSureDirectoryPathExists(const char* dirPath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dirPath` | `const char*` | `in` | `8/4B` | A valid path name. If the final component of the path is a directory, not a file name, the string must end with a backslash (\\) character. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_MOD_NOT_FOUND`, `ERROR_ALREADY_EXISTS`, `ERROR_PATH_NOT_FOUND`, `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_HANDLE_NOT_CLOSABLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeMakeSureDirectoryPathExists("");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!MiniDumpReadDumpStream`

**Kind:** `Forwarded` | **Ordinal:** `1159` | **CC:** `stdcall` | **Forwards to:** `dbgcore.MiniDumpReadDumpStream` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/minidumpapiset/nf-minidumpapiset-minidumpreaddumpstream)

Reads a stream from a user-mode minidump file. (Forwarded directly from `dbghelp!MiniDumpReadDumpStream` to `dbgcore.MiniDumpReadDumpStream`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `dbgcore!MiniDumpReadDumpStream`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbgcore!MiniDumpReadDumpStream`
- **Signature:** `std::int32_t CBNT_WINAPI MiniDumpReadDumpStream(void* baseOfDump, std::uint32_t streamNumber, void* dir, void** streamPointer, std::uint32_t* streamSize)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `baseOfDump` | `void*` | `in` | `8/4B` | A pointer to the base of the mapped minidump file. The file should have been mapped into memory using the MapViewOfFile function. |
| 1 | `streamNumber` | `std::uint32_t` | `in` | `4/4B` | The type of data to be read from the minidump file. This member can be one of the values in the MINIDUMP_STREAM_TYPE enumeration. |
| 2 | `dir` | `void*` | `out` | `8/4B` | A pointer to a MINIDUMP_DIRECTORY structure. |
| 3 | `streamPointer` | `void**` | `out` | `8/4B` | A pointer to the beginning of the minidump stream. The format of this stream depends on the value of StreamNumber . For more information, see MINIDUMP_STREAM_TYPE . |
| 4 | `streamSize` | `std::uint32_t*` | `out` | `8/4B` | The size of the stream pointed to by StreamPointer , in bytes. |

- **Returns:** If the function succeeds, the return value is TRUE ; otherwise, the return value is FALSE .
- **Possible Error / Status Codes:** `Reports Win32 error via SetLastError() on failure`
```cpp
void* streamPointerOut = nullptr;
std::uint32_t streamSizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeMiniDumpReadDumpStream(nullptr, 0U, nullptr, &streamPointerOut, &streamSizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!MiniDumpWriteDump`

**Kind:** `Forwarded` | **Ordinal:** `1160` | **CC:** `stdcall` | **Forwards to:** `dbgcore.MiniDumpWriteDump` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/minidumpapiset/nf-minidumpapiset-minidumpwritedump)

Writes user-mode minidump information to the specified file. (Forwarded directly from `dbghelp!MiniDumpWriteDump` to `dbgcore.MiniDumpWriteDump`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `dbgcore!MiniDumpWriteDump`; Accesses per-thread `TEB` state (`NtCurrentTeb()`); Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `dbgcore!MiniDumpWriteDump`
- **Signature:** `std::int32_t CBNT_WINAPI MiniDumpWriteDump(HANDLE hProcess, std::uint32_t processId, HANDLE hFile, std::uint32_t dumpType, void* exceptionParam, void* userStreamParam, void* callbackParam)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process for which the information is to be generated. This handle must have PROCESS_QUERY_INFORMATION and PROCESS_VM_READ access to the process. |
| 1 | `processId` | `std::uint32_t` | `in` | `4/4B` | The identifier of the process for which the information is to be generated. |
| 2 | `hFile` | `HANDLE` | `in` | `8/4B` | A handle to the file in which the information is to be written. |
| 3 | `dumpType` | `std::uint32_t` | `in` | `4/4B` | The type of information to be generated. This parameter can be one or more of the values from the MINIDUMP_TYPE enumeration. |
| 4 | `exceptionParam` | `void*` | `in` | `8/4B` | A pointer to a MINIDUMP_EXCEPTION_INFORMATION structure describing the client exception that caused the minidump to be generated. If the value of this parameter is NULL , no exception information is included in the minidump file. |
| 5 | `userStreamParam` | `void*` | `in` | `8/4B` | A pointer to a MINIDUMP_USER_STREAM_INFORMATION structure. If the value of this parameter is NULL , no user-defined information is included in the minidump file. |
| 6 | `callbackParam` | `void*` | `in` | `8/4B` | A pointer to a MINIDUMP_CALLBACK_INFORMATION structure that specifies a callback routine which is to receive extended minidump information. If the value of this parameter is NULL , no callbacks are performed. |

- **Returns:** If the function succeeds, the return value is TRUE ; otherwise, the return value is FALSE . To retrieve extended error information, call GetLastError . Note that the last error will be an HRESULT value. If the operation is canceled, the last error code is HRESULT_FROM_WIN32(ERROR_CANCELLED) .
- **Possible Error / Status Codes:** `ERROR_CANCELLED`, `E_OUTOFMEMORY`, `S_OK`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeMiniDumpWriteDump(nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!RangeMapAddPeImageSections`

**Kind:** `Function` | **Ordinal:** `1161` | **RVA:** `0x1F9C0` | **CC:** `stdcall` | **x86 stack:** `36B`

Executes DbgHelp symbol/image diagnostics `range map add pe image sections` operation in `dbghelp.dll`; delegates to `dbghelp!DbsSplayTreeRangeMap::AddPeImageSections`, `dbghelp!DbsStatusToWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `MappingFlags & 0xFFFFFF8`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!DbsSplayTreeRangeMap::AddPeImageSections`, `ntdll!RtlSetLastWin32Error`, `dbghelp!DbsStatusToWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!AlterImageMappingForARM64X`, `wer!WerpMapImageIntoCache`
- **Signature:** `std::int32_t CBNT_WINAPI RangeMapAddPeImageSections(void* rmapHandle, const wchar_t* imageName, void* mappedImage, std::uint32_t mappingBytes, std::uint64_t imageBase, std::uint64_t userTag, std::uint32_t mappingFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rmapHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rmap handle storage. |
| 1 | `imageName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying image name. |
| 2 | `mappedImage` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing mapped image storage. |
| 3 | `mappingBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of mapping bytes. |
| 4 | `imageBase` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying image base. |
| 5 | `userTag` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying user tag. |
| 6 | `mappingFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling mapping flags behavior. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeRangeMapAddPeImageSections(nullptr, L"", nullptr, 0U, 0ULL, 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!RangeMapCreate`

**Kind:** `Function` | **Ordinal:** `1162` | **RVA:** `0x2F2C0` | **CC:** `stdcall` | **x86 stack:** `0B`

Executes DbgHelp symbol/image diagnostics `range map create` operation in `dbghelp.dll`; delegates to `dbghelp!operator new`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!operator new`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!AlterImageMappingForARM64X`, `wer!WerpMapImageIntoCache`
- **Signature:** `void* CBNT_WINAPI RangeMapCreate()`

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeRangeMapCreate();
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!RangeMapFree`

**Kind:** `Function` | **Ordinal:** `1163` | **RVA:** `0x2F9D0` | **CC:** `stdcall` | **x86 stack:** `4B`

Executes DbgHelp symbol/image diagnostics `range map free` operation in `dbghelp.dll`; delegates to `dbghelp!DbsSplayTreeRangeMap::`scalar deleting destructor'`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!DbsSplayTreeRangeMap::`scalar deleting destructor'`
- **Callers (3 across corpus):** `dbghelp!AlterImageMappingForARM64X`, `wer!tlx::unique_any<tlx::handle_traits<...> >::~unique_a`, `wer!WerpMapImageIntoCache`
- **Signature:** `void CBNT_WINAPI RangeMapFree(void* rmapHandle)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rmapHandle` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing rmap handle storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeRangeMapFree(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!RangeMapRead`

**Kind:** `Function` | **Ordinal:** `1164` | **RVA:** `0x2B4C0` | **CC:** `stdcall` | **x86 stack:** `28B`

Executes DbgHelp symbol/image diagnostics `range map read` operation in `dbghelp.dll`; delegates to `dbghelp!DbsStatusToWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!DbsStatusToWin32Error`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `wer!WerpReadFromDiskImage`
- **Signature:** `std::int32_t CBNT_WINAPI RangeMapRead(void* rmapHandle, std::uint64_t offset, void* buffer, std::uint32_t requestBytes, std::uint32_t flags, std::uint32_t* doneBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rmapHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rmap handle storage. |
| 1 | `offset` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying offset. |
| 2 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 3 | `requestBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of request bytes. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `doneBytes` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing done bytes storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t doneBytesVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeRangeMapRead(nullptr, 0ULL, nullptr, 0U, 0U, &doneBytesVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!RangeMapRemove`

**Kind:** `Function` | **Ordinal:** `1165` | **RVA:** `0x17FAD0` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes DbgHelp symbol/image diagnostics `range map remove` operation in `dbghelp.dll`; delegates to `dbghelp!DbsSplayTree<DbsSplayTreeRangeMap::TreeNode>::Remove`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!DbsSplayTree<DbsSplayTreeRangeMap::TreeNode>::Remove`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI RangeMapRemove(void* rmapHandle, std::uint64_t userTag)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rmapHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rmap handle storage. |
| 1 | `userTag` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying user tag. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeRangeMapRemove(nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!RangeMapWrite`

**Kind:** `Function` | **Ordinal:** `1166` | **RVA:** `0x17FB50` | **CC:** `stdcall` | **x86 stack:** `28B`

Executes DbgHelp symbol/image diagnostics `range map write` operation in `dbghelp.dll`; delegates to `dbghelp!DbsStatusToWin32Error`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!DbsStatusToWin32Error`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI RangeMapWrite(void* rmapHandle, std::uint64_t offset, void* buffer, std::uint32_t requestBytes, std::uint32_t flags, std::uint32_t* doneBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rmapHandle` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing rmap handle storage. |
| 1 | `offset` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying offset. |
| 2 | `buffer` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 3 | `requestBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of request bytes. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 5 | `doneBytes` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing done bytes storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t doneBytesVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeRangeMapWrite(nullptr, 0ULL, nullptr, 0U, 0U, &doneBytesVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!RemoveInvalidModuleList`

**Kind:** `Function` | **Ordinal:** `1167` | **RVA:** `0x30320` | **CC:** `stdcall` | **x86 stack:** `4B`

Removes invalid module list within the DbgHelp symbol/image diagnostics; invoked by `dbgeng!TargetInfo::Reload`, `dbghelp!std::_Work_stealing_team<std::_Sort_work_item_impl<.`, `dbghelp!std::vector<std::_Work_stealing_deque<std::_Sort_wor`.

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Callers (7 across corpus):** `dbgeng!TargetInfo::Reload`, `dbghelp!std::_Work_stealing_team<std::_Sort_work_item_impl<.`, `dbghelp!std::vector<std::_Work_stealing_deque<std::_Sort_wor`, `dbghelp!`dynamic atexit destructor for 'TypeMergingLock''`, `imagehlp!RemoveInvalidModuleList`
- **Signature:** `void CBNT_WINAPI RemoveInvalidModuleList(HANDLE hProcess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeRemoveInvalidModuleList(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!ReportSymbolLoadSummary`

**Kind:** `Function` | **Ordinal:** `1168` | **RVA:** `0x26430` | **CC:** `stdcall` | **x86 stack:** `12B`

Reports symbol load summary within the DbgHelp symbol/image diagnostics; delegates to `dbghelp!FindProcessEntry`, `dbghelp!spew`, `dbghelp!_pwprint`, `dbghelp!SymSetOptions`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!spew`, `dbghelp!_pwprint`, `ntdll!RtlSetLastWin32Error`, `dbghelp!SymSetOptions`, `dbghelp!SymMatchFileNameW`, `dbghelp!_pewprint`, `dbghelp!DisplayModuleSymLoadError`, `dbghelp!DisplayTrailingMessages`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!TargetInfo::Reload`, `imagehlp!ReportSymbolLoadSummary`
- **Signature:** `std::int32_t CBNT_WINAPI ReportSymbolLoadSummary(HANDLE hProcess, const wchar_t* pLoadModule, void* pSymbolData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `pLoadModule` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying load module. |
| 2 | `pSymbolData` | `void*` | `inout` | `8/4B` | Pointer (`void*`) referencing symbol data storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeReportSymbolLoadSummary(nullptr, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SearchTreeForFile`

**Kind:** `Function` | **Ordinal:** `1169` | **RVA:** `0x16AA40` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-searchtreeforfile)

Searches a directory tree for a specified file. In `dbghelp.dll`, it accepts 3 parameter(s) (`rootPath`, `inputPathName`, `outputPathBuffer`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!EnumDirTree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SearchTreeForFile`
- **Signature:** `std::int32_t CBNT_WINAPI SearchTreeForFile(const char* rootPath, const char* inputPathName, char* outputPathBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rootPath` | `const char*` | `in` | `8/4B` | The path where the function should begin searching for the file. |
| 1 | `inputPathName` | `const char*` | `in` | `8/4B` | The file for which the function will search. You can use a partial path. |
| 2 | `outputPathBuffer` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the full path to the file that is found. This string is not modified if the return value is FALSE . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char outputPathBufferBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSearchTreeForFile("", "", outputPathBufferBuf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SearchTreeForFileW`

**Kind:** `Function` | **Ordinal:** `1170` | **RVA:** `0x16AA70` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-searchtreeforfilew)

Searches a directory tree for a specified file. In `dbghelp.dll`, it accepts 3 parameter(s) (`rootPath`, `inputPathName`, `outputPathBuffer`); delegates to `dbghelp!EnumDirTreeW`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!EnumDirTreeW`
- **Signature:** `std::int32_t CBNT_WINAPI SearchTreeForFileW(const wchar_t* rootPath, const wchar_t* inputPathName, wchar_t* outputPathBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `rootPath` | `const wchar_t*` | `in` | `8/4B` | The path where the function should begin searching for the file. |
| 1 | `inputPathName` | `const wchar_t*` | `in` | `8/4B` | The file for which the function will search. You can use a partial path. |
| 2 | `outputPathBuffer` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the full path to the file that is found. This string is not modified if the return value is FALSE . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t outputPathBufferBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSearchTreeForFileW(L"", L"", outputPathBufferBuf);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SetCheckUserInterruptShared`

**Kind:** `Function` | **Ordinal:** `1171` | **RVA:** `0x30320` | **CC:** `stdcall` | **x86 stack:** `4B`

Executes Security Reference Monitor `t check user interrupt shared` operation in `dbghelp.dll`; invoked by `dbgeng!TargetInfo::Reload`, `dbghelp!std::_Work_stealing_team<std::_Sort_work_item_impl<.`, `dbghelp!std::vector<std::_Work_stealing_deque<std::_Sort_wor`.

- **Internal Behavior / Modes:** Straight-line execution (~8 decompiled lines, zero internal branches).
- **Callers (7 across corpus):** `dbgeng!TargetInfo::Reload`, `dbghelp!std::_Work_stealing_team<std::_Sort_work_item_impl<.`, `dbghelp!std::vector<std::_Work_stealing_deque<std::_Sort_wor`, `dbghelp!`dynamic atexit destructor for 'TypeMergingLock''`, `imagehlp!RemoveInvalidModuleList`
- **Signature:** `void CBNT_WINAPI SetCheckUserInterruptShared(void* startAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `startAddress` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing start address storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeSetCheckUserInterruptShared(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!SetSymLoadError`

**Kind:** `Function` | **Ordinal:** `1172` | **RVA:** `0x165AF0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-setsymloaderror)

Sets a symbol load error. In `dbghelp.dll`, it accepts 1 parameter(s) (`error`); returns `void`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (2 across corpus):** `dbgeng!<lambda_1cc75f85e5bd0d63693ee149d793b8e6>::operator(`, `imagehlp!SetSymLoadError`
- **Signature:** `void CBNT_WINAPI SetSymLoadError(std::uint32_t error)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `error` | `std::uint32_t` | `in` | `4/4B` | A symbol load error. |

- **Returns:** This function does not return a value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeSetSymLoadError(0U); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!StackWalk`

**Kind:** `Function` | **Ordinal:** `1173` | **RVA:** `0x2B9E0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-stackwalk)

Obtains a stack trace. In `dbghelp.dll`, it accepts 9 parameter(s) (`machineType`, `hProcess`, `hThread`, `stackFrame` (+5 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 2 loop(s) across ~107 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!StackWalk2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `faultrep!UtilGetStackTrace`, `imagehlp!StackWalk64`
- **Signature:** `std::int32_t CBNT_WINAPI StackWalk(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `machineType` | `std::uint32_t` | `in` | `4/4B` | The architecture type of the computer for which the stack trace is generated. This parameter can be one of the following values. |
| 1 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process for which the stack trace is generated. If the caller supplies a valid callback pointer for the ReadMemoryRoutine parameter, then this value does not have to be a valid process handle. |
| 2 | `hThread` | `HANDLE` | `in` | `8/4B` | A handle to the thread for which the stack trace is generated. If the caller supplies a valid callback pointer for the ReadMemoryRoutine parameter, then this value does not have to be a valid thread handle. |
| 3 | `stackFrame` | `void*` | `inout` | `8/4B` | A pointer to a STACKFRAME64 structure. This structure receives information for the next frame, if the function call succeeds. |
| 4 | `contextRecord` | `void*` | `inout` | `8/4B` | A pointer to a CONTEXT structure. This parameter is required only when the MachineType parameter is not IMAGE_FILE_MACHINE_I386 . |
| 5 | `readMemoryRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides memory read services. When the StackWalk64 function needs to read memory from the process's address space, the ReadProcessMemoryProc64 callback is used. |
| 6 | `functionTableAccessRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides access to the run-time function table for the process. |
| 7 | `getModuleBaseRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides a module base for any given virtual address. This parameter is required. |
| 8 | `translateAddress` | `void*` | `in, opt` | `8/4B` | A callback routine that provides address translation for 16-bit addresses. For more information, see TranslateAddressProc64 . Most callers of StackWalk64 can safely pass NULL for this parameter. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . Note that StackWalk64 generally does not set the last error code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeStackWalk(0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!StackWalk2`

**Kind:** `Function` | **Ordinal:** `1174` | **RVA:** `0x2BBA0` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-stackwalk2)

Obtains a stack trace. In `dbghelp.dll`, it accepts 11 parameter(s) (`machineType`, `hProcess`, `hThread`, `stackFrame` (+7 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!ValidateInlineFrame`, `dbghelp!DoUnwindStackFrameUsingServices`, `dbghelp!InlineFrameType`, `dbghelp!FindNextMatchingInlineFrame`, `ntdll!RtlSetLastWin32Error`, `dbghelp!TrySymInit`, `dbghelp!InlineFrameWithReturnedAddr`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `dbgeng!TargetInfo::GetTargetStackFrames2`, `dbghelp!StackWalk64`, `dbghelp!StackWalkEx`, `imagehlp!StackWalk2`
- **Signature:** `std::int32_t CBNT_WINAPI StackWalk2(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress, void* getTargetAttributeValue, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `machineType` | `std::uint32_t` | `in` | `4/4B` | The architecture type of the computer for which the stack trace is generated. This parameter can be one of the following values. |
| 1 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process for which the stack trace is generated. If the caller supplies a valid callback pointer for the *ReadMemoryRoutine* parameter, then this value does not have to be a valid process handle. |
| 2 | `hThread` | `HANDLE` | `in` | `8/4B` | A handle to the thread for which the stack trace is generated. If the caller supplies a valid callback pointer for the *ReadMemoryRoutine* parameter, then this value does not have to be a valid thread handle. |
| 3 | `stackFrame` | `void*` | `inout` | `8/4B` | A pointer to a STACKFRAME_EX structure. This structure receives information for the next frame, if the function call succeeds. |
| 4 | `contextRecord` | `void*` | `inout` | `8/4B` | A pointer to an ARM64_NT_CONTEXT structure. This parameter is required only when the *MachineType* parameter is not IMAGE_FILE_MACHINE_I386. |
| 5 | `readMemoryRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides memory read services. When the StackWalk2 function needs to read memory from the process's address space, the ReadProcessMemoryProc64 callback function is used. |
| 6 | `functionTableAccessRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides access to the run-time function table for the process. |
| 7 | `getModuleBaseRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides a module base for any given virtual address. This parameter is required. |
| 8 | `translateAddress` | `void*` | `in, opt` | `8/4B` | A callback routine that provides address translation for 16-bit addresses. For more information, see PTRANSLATE_ADDRESS_ROUTINE64 callback function. Most callers of StackWalk2 can safely pass NULL for this parameter. |
| 9 | `getTargetAttributeValue` | `void*` | `in, opt` | `8/4B` | A callback routine that provides the values of target attributes required to walk the stack. |
| 10 | `flags` | `std::uint32_t` | `in` | `4/4B` | A combination of zero or more flags. SYM_STKWALK_DEFAULT (0) SYM_STKWALK_FORCE_FRAMEPTR (1) |

- **Returns:** If the function succeeds, the return value is TRUE. If the function fails, the return value is FALSE. Note that StackWalk2 generally does not set the last error code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeStackWalk2(0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!StackWalk64`

**Kind:** `Function` | **Ordinal:** `1175` | **RVA:** `0x2B9E0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-stackwalk64)

Obtains a stack trace. In `dbghelp.dll`, it accepts 9 parameter(s) (`machineType`, `hProcess`, `hThread`, `stackFrame` (+5 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 2 loop(s) across ~107 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!StackWalk2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `faultrep!UtilGetStackTrace`, `imagehlp!StackWalk64`
- **Signature:** `std::int32_t CBNT_WINAPI StackWalk64(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `machineType` | `std::uint32_t` | `in` | `4/4B` | The architecture type of the computer for which the stack trace is generated. This parameter can be one of the following values. |
| 1 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process for which the stack trace is generated. If the caller supplies a valid callback pointer for the ReadMemoryRoutine parameter, then this value does not have to be a valid process handle. |
| 2 | `hThread` | `HANDLE` | `in` | `8/4B` | A handle to the thread for which the stack trace is generated. If the caller supplies a valid callback pointer for the ReadMemoryRoutine parameter, then this value does not have to be a valid thread handle. |
| 3 | `stackFrame` | `void*` | `inout` | `8/4B` | A pointer to a STACKFRAME64 structure. This structure receives information for the next frame, if the function call succeeds. |
| 4 | `contextRecord` | `void*` | `inout` | `8/4B` | A pointer to a CONTEXT structure. This parameter is required only when the MachineType parameter is not IMAGE_FILE_MACHINE_I386 . |
| 5 | `readMemoryRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides memory read services. When the StackWalk64 function needs to read memory from the process's address space, the ReadProcessMemoryProc64 callback is used. |
| 6 | `functionTableAccessRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides access to the run-time function table for the process. |
| 7 | `getModuleBaseRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides a module base for any given virtual address. This parameter is required. |
| 8 | `translateAddress` | `void*` | `in, opt` | `8/4B` | A callback routine that provides address translation for 16-bit addresses. For more information, see TranslateAddressProc64 . Most callers of StackWalk64 can safely pass NULL for this parameter. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . Note that StackWalk64 generally does not set the last error code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeStackWalk64(0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!StackWalkEx`

**Kind:** `Function` | **Ordinal:** `1176` | **RVA:** `0x174920` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-stackwalkex)

Obtains a stack trace. In `dbghelp.dll`, it accepts 10 parameter(s) (`machineType`, `hProcess`, `hThread`, `stackFrame` (+6 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~28 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!StackWalk2`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!StackWalkEx`
- **Signature:** `std::int32_t CBNT_WINAPI StackWalkEx(std::uint32_t machineType, HANDLE hProcess, HANDLE hThread, void* stackFrame, void* contextRecord, void* readMemoryRoutine, void* functionTableAccessRoutine, void* getModuleBaseRoutine, void* translateAddress, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `machineType` | `std::uint32_t` | `in` | `4/4B` | The architecture type of the computer for which the stack trace is generated. This parameter can be one of the following values. |
| 1 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process for which the stack trace is generated. If the caller supplies a valid callback pointer for the ReadMemoryRoutine parameter, then this value does not have to be a valid process handle. |
| 2 | `hThread` | `HANDLE` | `in` | `8/4B` | A handle to the thread for which the stack trace is generated. If the caller supplies a valid callback pointer for the ReadMemoryRoutine parameter, then this value does not have to be a valid thread handle. |
| 3 | `stackFrame` | `void*` | `inout` | `8/4B` | A pointer to a STACKFRAME_EX structure. This structure receives information for the next frame, if the function call succeeds. |
| 4 | `contextRecord` | `void*` | `inout` | `8/4B` | A pointer to a CONTEXT structure. This parameter is required only when the MachineType parameter is not IMAGE_FILE_MACHINE_I386 . |
| 5 | `readMemoryRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides memory read services. When the StackWalkEx function needs to read memory from the process's address space, the ReadProcessMemoryProc64 callback is used. |
| 6 | `functionTableAccessRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides access to the run-time function table for the process. |
| 7 | `getModuleBaseRoutine` | `void*` | `in, opt` | `8/4B` | A callback routine that provides a module base for any given virtual address. This parameter is required. |
| 8 | `translateAddress` | `void*` | `in, opt` | `8/4B` | A callback routine that provides address translation for 16-bit addresses. For more information, see TranslateAddressProc64 . Most callers of StackWalkEx can safely pass NULL for this parameter. |
| 9 | `flags` | `std::uint32_t` | `in` | `4/4B` | A combination of zero or more flags. SYM_STKWALK_DEFAULT (0) SYM_STKWALK_FORCE_FRAMEPTR (1) |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . Note that StackWalkEx generally does not set the last error code.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeStackWalkEx(0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymAddSourceStream`

**Kind:** `Function` | **Ordinal:** `1177` | **RVA:** `0x165B00` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symaddsourcestream)

Adds the stream to the specified module for use by the Source Server .

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymAddSourceStreamW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtQueryInformationFile`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (1 across corpus):** `dbghelp!SymAddSourceStream`
- **Signature:** `std::int32_t CBNT_WINAPI SymAddSourceStream(HANDLE hProcess, std::uint64_t base, const char* streamFile, std::uint8_t* buffer, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `streamFile` | `const char*` | `in, opt` | `8/4B` | A null-terminated string that contains the absolute or relative path to a file that contains the source indexing stream. Can be NULL if Buffer is not NULL . |
| 3 | `buffer` | `std::uint8_t*` | `in, opt` | `8/4B` | A buffer that contains the source indexing stream. Can be NULL if StreamFile is not NULL . |
| 4 | `size` | `std::size_t` | `in` | `8/4B` | Size, in bytes, of the Buffer buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `INVALID_HANDLE_VALUE`, `NO_ERROR`, `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAddSourceStream(nullptr, 0ULL, "", nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymAddSourceStreamA`

**Kind:** `Function` | **Ordinal:** `1178` | **RVA:** `0x165B10` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symaddsourcestream)

Adds the stream to the specified module for use by the Source Server .

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymAddSourceStreamW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtQueryInformationFile`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (1 across corpus):** `dbghelp!SymAddSourceStream`
- **Signature:** `std::int32_t CBNT_WINAPI SymAddSourceStreamA(HANDLE hProcess, std::uint64_t base, const char* streamFile, std::uint8_t* buffer, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `streamFile` | `const char*` | `in, opt` | `8/4B` | A null-terminated string that contains the absolute or relative path to a file that contains the source indexing stream. Can be NULL if Buffer is not NULL . |
| 3 | `buffer` | `std::uint8_t*` | `in, opt` | `8/4B` | A buffer that contains the source indexing stream. Can be NULL if StreamFile is not NULL . |
| 4 | `size` | `std::size_t` | `in` | `8/4B` | Size, in bytes, of the Buffer buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `INVALID_HANDLE_VALUE`, `NO_ERROR`, `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAddSourceStreamA(nullptr, 0ULL, "", nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymAddSourceStreamW`

**Kind:** `Function` | **Ordinal:** `1179` | **RVA:** `0x165B80` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symaddsourcestreamw)

Adds the stream to the specified module for use by the Source Server .

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `kernelbase!CreateFileW`, `kernelbase!GetFileSize`, `kernelbase!CloseHandle`, `ntdll!RtlSetLastWin32Error`, `dbghelp!pMemAlloc`, `kernelbase!ReadFile`, `dbghelp!FreeIt`, `ucrtbase!memmove`
- **Syscall Reach:** `NtQueryInformationFile`, `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`
- **Callers (1 across corpus):** `dbghelp!SymAddSourceStreamA`
- **Signature:** `std::int32_t CBNT_WINAPI SymAddSourceStreamW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, std::uint8_t* buffer, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `fileSpec` | `const wchar_t*` | `in` | `8/4B` | A null-terminated string that contains the absolute or relative path to a file that contains the source indexing stream. Can be NULL if Buffer is not NULL . |
| 3 | `buffer` | `std::uint8_t*` | `in, opt` | `8/4B` | A buffer that contains the source indexing stream. Can be NULL if StreamFile is not NULL . |
| 4 | `size` | `std::size_t` | `in` | `8/4B` | Size, in bytes, of the Buffer buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `INVALID_HANDLE_VALUE`, `NO_ERROR`, `ERROR_SUCCESS`, `ERROR_BAD_LENGTH`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_IO_PENDING`, `ERROR_ALERTED`, `ERROR_USER_APC`, `ERROR_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_PENDING`, `STATUS_ALERTED`, `STATUS_USER_APC`, `STATUS_INVALID_INFO_CLASS`, `STATUS_FILE_HANDLE_REVOKED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAddSourceStreamW(nullptr, 0ULL, L"", nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymAddSymbol`

**Kind:** `Function` | **Ordinal:** `1180` | **RVA:** `0x165D20` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symaddsymbol)

Adds a virtual symbol to the specified module. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `baseOfDll`, `name`, `address` (+2 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymAddSymbolW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!LoadTxtSym`
- **Signature:** `std::int32_t CBNT_WINAPI SymAddSymbol(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, std::uint64_t address, std::uint32_t size, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `name` | `const char*` | `in` | `8/4B` | The name of the symbol. The maximum size of a symbol name is MAX_SYM_NAME characters. |
| 3 | `address` | `std::uint64_t` | `in` | `8/8B` | The address of the symbol. This address must be within the address range of the specified module. |
| 4 | `size` | `std::uint32_t` | `in, opt` | `4/4B` | The size of the symbol, in bytes. This parameter is optional. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is unused. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAddSymbol(nullptr, 0ULL, "", 0ULL, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymAddSymbolW`

**Kind:** `Function` | **Ordinal:** `1181` | **RVA:** `0x165DA0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symaddsymbolw)

Adds a virtual symbol to the specified module. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `baseOfDll`, `name`, `address` (+2 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!vsAddSymbol`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!DebugClient::AddSyntheticSymbolWide`, `dbgeng!ProcessInfo::SynthesizeSymbols`, `dbghelp!SymAddSymbol`
- **Signature:** `std::int32_t CBNT_WINAPI SymAddSymbolW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, std::uint64_t address, std::uint32_t size, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `name` | `const wchar_t*` | `in` | `8/4B` | The name of the symbol. The maximum size of a symbol name is MAX_SYM_NAME characters. |
| 3 | `address` | `std::uint64_t` | `in` | `8/8B` | The address of the symbol. This address must be within the address range of the specified module. |
| 4 | `size` | `std::uint32_t` | `in, opt` | `4/4B` | The size of the symbol, in bytes. This parameter is optional. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is unused. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAddSymbolW(nullptr, 0ULL, L"", 0ULL, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymAddrIncludeInlineTrace`

**Kind:** `Function` | **Ordinal:** `1182` | **RVA:** `0x165EB0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symaddrincludeinlinetrace)

Indicates whether the specified address is within an inline frame. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `address`); delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!diaVerifyInlineContextFromRVA`, `dbghelp!spew`, `dbghelp!_pwprint`
- **Callers (7 across corpus):** `dbgeng!ProcessInfo::ProcessInfo`, `dbgeng!OutputSymAddr`, `dbgeng!ParseGoCmd`, `dbgeng!RawWaitForEvent`, `dbgeng!SetExecStepTrace`, `dbgeng!StepTracePass`
- **Signature:** `std::uint32_t CBNT_WINAPI SymAddrIncludeInlineTrace(HANDLE hProcess, std::uint64_t address)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address. |

- **Returns:** Returns zero if the address is not within an inline frame.
- **Possible Error / Status Codes:** `ERROR_MOD_LOAD_FAIL`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAddrIncludeInlineTrace(nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymAllocDiaString`

**Kind:** `Function` | **Ordinal:** `1111` | **RVA:** `0x164620` | **CC:** `stdcall` | **x86 stack:** `4B`

Allocates dia string within the DbgHelp symbol engine; delegates to `dbghelp!DiaAllocString`.

- **Internal Behavior / Modes:** Executes 0 conditional branch(es) and 1 loop(s) across ~13 decompiled lines.
- **Direct Callees:** `dbghelp!DiaAllocString`
- **Callers (2 across corpus):** `dbgeng!Priv_DiaAlloc`, `imagehlp!SymAllocDiaString`
- **Signature:** `std::uint16_t* CBNT_WINAPI SymAllocDiaString(const std::uint16_t* inputWords)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |

- **Returns:** `std::uint16_t*`: valid handle/pointer on success, or `nullptr` on failure.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymAllocDiaString(nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymCleanup`

**Kind:** `Function` | **Ordinal:** `1183` | **RVA:** `0xA7F0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symcleanup)

Deallocates all resources associated with the process handle. In `dbghelp.dll`, it accepts 1 parameter(s) (`hProcess`); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `dbghelp!lSymCleanup`, `ntdll!RtlLeaveCriticalSection`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (11 across corpus):** `appverifui!OnDelete<...>::~OnDelete<...>`, `appverifui!ProcessBinaryFile`, `dbgeng!Debugger::TargetComposition::Services::LegacyPathSea`, `dbgeng!ProcessInfo::~ProcessInfo`, `dbgeng!Debugger::TargetComposition::Utility::Symbols::Symbo`, `dbgeng!GetTargetSymbolNameAddress`
- **Signature:** `std::int32_t CBNT_WINAPI SymCleanup(HANDLE hProcess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymCleanup(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymCompareInlineTrace`

**Kind:** `Function` | **Ordinal:** `1184` | **RVA:** `0x166040` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symcompareinlinetrace)

Compares two inline traces. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `address1`, `inlineContext1`, `retAddress1` (+2 more)); delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!diaCompareInlineTrace`, `dbghelp!spew`, `dbghelp!_pwprint`, `dbghelp!diaGetSymbolIndexId`
- **Callers (2 across corpus):** `dbgeng!StepTracePass`, `imagehlp!SymCompareInlineTrace`
- **Signature:** `std::uint32_t CBNT_WINAPI SymCompareInlineTrace(HANDLE hProcess, std::uint64_t address1, std::uint32_t inlineContext1, std::uint64_t retAddress1, std::uint64_t address2, std::uint64_t retAddress2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address1` | `std::uint64_t` | `in` | `8/8B` | The first address to be compared. |
| 2 | `inlineContext1` | `std::uint32_t` | `in` | `4/4B` | The inline context for the first trace to be compared. |
| 3 | `retAddress1` | `std::uint64_t` | `in` | `8/8B` | The return address of the first trace to be compared. |
| 4 | `address2` | `std::uint64_t` | `in` | `8/8B` | The second address to be compared. |
| 5 | `retAddress2` | `std::uint64_t` | `in` | `8/8B` | The return address of the second trace to be compared. |

- **Returns:** Indicates the result of the comparison.
- **Possible Error / Status Codes:** `ERROR_INVALID_PROCESS`, `ERROR_MOD_LOAD_FAIL`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymCompareInlineTrace(nullptr, 0ULL, 0U, 0ULL, 0ULL, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymDeleteSymbol`

**Kind:** `Function` | **Ordinal:** `1185` | **RVA:** `0x1665B0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symdeletesymbol)

Deletes a virtual symbol from the specified module. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `baseOfDll`, `name`, `address` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymDeleteSymbolW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymDeleteSymbol(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, std::uint64_t address, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `name` | `const char*` | `in, opt` | `8/4B` | The name of the symbol. |
| 3 | `address` | `std::uint64_t` | `in` | `8/8B` | The address of the symbol. This address must be within the address range of the specified module. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is unused. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymDeleteSymbol(nullptr, 0ULL, "", 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymDeleteSymbolW`

**Kind:** `Function` | **Ordinal:** `1186` | **RVA:** `0x166620` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symdeletesymbolw)

Deletes a virtual symbol from the specified module. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `baseOfDll`, `name`, `address` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!vsMatchSymbol`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!DebugClient::RemoveSyntheticSymbol`, `dbghelp!SymDeleteSymbol`
- **Signature:** `std::int32_t CBNT_WINAPI SymDeleteSymbolW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, std::uint64_t address, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `name` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the symbol. |
| 3 | `address` | `std::uint64_t` | `in` | `8/8B` | The address of the symbol. This address must be within the address range of the specified module. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is unused. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymDeleteSymbolW(nullptr, 0ULL, L"", 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumLines`

**Kind:** `Function` | **Ordinal:** `1187` | **RVA:** `0x166780` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumlines)

Enumerates all lines in the specified module. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `base`, `obj`, `file` (+2 more)); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!EnumLines`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!EnumLines`, `dbghelp!FreeIt`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumLines(HANDLE hProcess, std::uint64_t base, const char* obj, const char* file, void* enumLinesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `obj` | `const char*` | `in, opt` | `8/4B` | The name of an .obj file within the module. The scope of the enumeration is limited to this file. If this parameter is NULL or an empty string, all .obj files are searched. |
| 3 | `file` | `const char*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the source files to be searched. If this parameter is NULL or an empty string, all files are searched. |
| 4 | `enumLinesCallback` | `void*` | `in` | `8/4B` | A SymEnumLinesProc callback function that receives the line information. |
| 5 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumLines(nullptr, 0ULL, "", "", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumLinesW`

**Kind:** `Function` | **Ordinal:** `1188` | **RVA:** `0x166850` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumlinesw)

Enumerates all lines in the specified module. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `base`, `obj`, `file` (+2 more)); delegates to `dbghelp!EnumLines`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumLines`
- **Callers (1 across corpus):** `dbgeng!EnumSourceLines::EnumByName`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumLinesW(HANDLE hProcess, std::uint64_t base, const wchar_t* obj, const wchar_t* file, void* enumLinesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `obj` | `const wchar_t*` | `in, opt` | `8/4B` | The name of an .obj file within the module. The scope of the enumeration is limited to this file. If this parameter is NULL or an empty string, all .obj files are searched. |
| 3 | `file` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the source files to be searched. If this parameter is NULL or an empty string, all files are searched. |
| 4 | `enumLinesCallback` | `void*` | `in` | `8/4B` | A SymEnumLinesProc callback function that receives the line information. |
| 5 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumLinesW(nullptr, 0ULL, L"", L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumProcesses`

**Kind:** `Function` | **Ordinal:** `1189` | **RVA:** `0x1668C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumprocesses)

Enumerates each process that has called the SymInitialize function. In `dbghelp.dll`, it accepts 2 parameter(s) (`enumProcessesCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumProcesses(void* enumProcessesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `enumProcessesCallback` | `void*` | `in` | `8/4B` | A SymEnumProcessesProc callback function that receives the process information. |
| 1 | `userContext` | `void*` | `in` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumProcesses(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSourceFileTokens`

**Kind:** `Function` | **Ordinal:** `1190` | **RVA:** `0x166950` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsourcefiletokens)

Enumerates all individual entries in a module's source server data, if available.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!srcsrvEnumTokens`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSourceFileTokens(HANDLE hProcess, std::uint64_t base, void* callback)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `callback` | `void*` | `in` | `8/4B` | A SymEnumSourceFileTokensProc callback function that receives the symbol information. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSourceFileTokens(nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSourceFiles`

**Kind:** `Function` | **Ordinal:** `1191` | **RVA:** `0x166A00` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsourcefiles)

Enumerates all source files in a process. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `modBase`, `mask`, `cbSrcFiles` (+1 more)); delegates to `dbghelp!SymEnumSourceFilesEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSourceFilesEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSourceFiles(HANDLE hProcess, std::uint64_t modBase, const char* mask, void* cbSrcFiles, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `modBase` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `mask` | `const char*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the source files to be enumerated. To specify a module name, use the ! mod syntax. If this parameter is NULL , the function will enumerate all files. |
| 3 | `cbSrcFiles` | `void*` | `in` | `8/4B` | Pointer to a SymEnumSourceFilesProc callback function that receives the source file information. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | User-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSourceFiles(nullptr, 0ULL, "", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSourceFilesW`

**Kind:** `Function` | **Ordinal:** `1192` | **RVA:** `0x166A30` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsourcefilesw)

Enumerates all source files in a process. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `modBase`, `mask`, `cbSrcFiles` (+1 more)); delegates to `dbghelp!SymEnumSourceFilesExW`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSourceFilesExW`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSourceFilesW(HANDLE hProcess, std::uint64_t modBase, const wchar_t* mask, void* cbSrcFiles, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `modBase` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `mask` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the source files to be enumerated. To specify a module name, use the ! mod syntax. If this parameter is NULL , the function will enumerate all files. |
| 3 | `cbSrcFiles` | `void*` | `in` | `8/4B` | Pointer to a SymEnumSourceFilesProc callback function that receives the source file information. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | User-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSourceFilesW(nullptr, 0ULL, L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSourceLines`

**Kind:** `Function` | **Ordinal:** `1193` | **RVA:** `0x166A60` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsourcelines)

Enumerates all source lines in a module. In `dbghelp.dll`, it accepts 8 parameter(s) (`hProcess`, `base`, `obj`, `file` (+4 more)); delegates to `dbghelp!SymEnumSourceLinesEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSourceLinesEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSourceLines(HANDLE hProcess, std::uint64_t base, const char* obj, const char* file, std::uint32_t line, std::uint32_t flags, void* enumLinesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `obj` | `const char*` | `in, opt` | `8/4B` | The name of an .obj file within the module. The scope of the enumeration is limited to this file. If this parameter is NULL or an empty string, all .obj files are searched. |
| 3 | `file` | `const char*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the source files to be searched. If this parameter is NULL or an empty string, all files are searched. |
| 4 | `line` | `std::uint32_t` | `in, opt` | `4/4B` | The line number of a line within the module. The scope of the enumeration is limited to this line. If this parameter is 0, all lines are searched. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | If this parameter is ESLFLAG_FULLPATH, the function matches the full path in the File parameter. |
| 6 | `enumLinesCallback` | `void*` | `in` | `8/4B` | A SymEnumLinesProc callback function that receives the line information. |
| 7 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSourceLines(nullptr, 0ULL, "", "", 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSourceLinesW`

**Kind:** `Function` | **Ordinal:** `1194` | **RVA:** `0x166AB0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsourcelinesw)

Enumerates all source lines in a module. In `dbghelp.dll`, it accepts 8 parameter(s) (`hProcess`, `base`, `obj`, `file` (+4 more)); delegates to `dbghelp!SymEnumSourceLinesExW`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSourceLinesExW`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSourceLinesW(HANDLE hProcess, std::uint64_t base, const wchar_t* obj, const wchar_t* file, std::uint32_t line, std::uint32_t flags, void* enumLinesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `obj` | `const wchar_t*` | `in, opt` | `8/4B` | The name of an .obj file within the module. The scope of the enumeration is limited to this file. If this parameter is NULL or an empty string, all .obj files are searched. |
| 3 | `file` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the source files to be searched. If this parameter is NULL or an empty string, all files are searched. |
| 4 | `line` | `std::uint32_t` | `in, opt` | `4/4B` | The line number of a line within the module. The scope of the enumeration is limited to this line. If this parameter is 0, all lines are searched. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | If this parameter is ESLFLAG_FULLPATH, the function matches the full path in the File parameter. |
| 6 | `enumLinesCallback` | `void*` | `in` | `8/4B` | A SymEnumLinesProc callback function that receives the line information. |
| 7 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSourceLinesW(nullptr, 0ULL, L"", L"", 0U, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSym`

**Kind:** `Function` | **Ordinal:** `1195` | **RVA:** `0x166B00` | **CC:** `stdcall` | **x86 stack:** `20B`

Enumerates sym within the DbgHelp symbol engine; delegates to `dbghelp!SymEnumSymbolsEx` (enumerates all symbols in a process).

- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSymbolsEx`
- **Callers (1 across corpus):** `imagehlp!SymEnumSym`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSym(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base of dll. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing enum symbols callback storage. |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing user context storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSym(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSymbols`

**Kind:** `Function` | **Ordinal:** `1196` | **RVA:** `0x166B30` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsymbols)

Enumerates all symbols in a process. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `baseOfDll`, `mask`, `enumSymbolsCallback` (+1 more)); delegates to `dbghelp!SymEnumSymbolsEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSymbolsEx`
- **Callers (1 across corpus):** `imagehlp!SymEnumSymbols`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSymbols(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `mask` | `const char*` | `in, opt` | `8/4B` | A wildcard string that indicates the names of the symbols to be enumerated. The text can optionally contain the wildcards, "*" and "?". |
| 3 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A SymEnumSymbolsProc callback function that receives the symbol information. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSymbols(nullptr, 0ULL, "", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSymbolsEx`

**Kind:** `Function` | **Ordinal:** `1197` | **RVA:** `0x166B60` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsymbolsex)

Enumerates all symbols in a process. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `baseOfDll`, `mask`, `enumSymbolsCallback` (+2 more)); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!EnumSymbols`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!EnumSymbols`, `dbghelp!FreeIt`
- **Callers (3 across corpus):** `dbghelp!SymEnumSym`, `dbghelp!SymEnumSymbols`, `imagehlp!SymEnumSymbolsEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSymbolsEx(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext, std::uint32_t options)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `mask` | `const char*` | `in, opt` | `8/4B` | A wildcard string that indicates the names of the symbols to be enumerated. The text can optionally contain the wildcards, "*" and "?". |
| 3 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A SymEnumSymbolsProc callback function that receives the symbol information. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |
| 5 | `options` | `std::uint32_t` | `in` | `4/4B` | Indicates possible options. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSymbolsEx(nullptr, 0ULL, "", nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSymbolsExW`

**Kind:** `Function` | **Ordinal:** `1198` | **RVA:** `0x166C00` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsymbolsexw)

Enumerates all symbols in a process. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `baseOfDll`, `mask`, `enumSymbolsCallback` (+2 more)); delegates to `dbghelp!EnumSymbols`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumSymbols`
- **Callers (4 across corpus):** `dbgeng!EnumModuleTypedData`, `dbgeng!EnumSymbolInfoRaw`, `dbghelp!SymEnumSymbolsW`, `imagehlp!SymEnumSymbolsExW`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSymbolsExW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext, std::uint32_t options)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `mask` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard string that indicates the names of the symbols to be enumerated. The text can optionally contain the wildcards, "*" and "?". |
| 3 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A SymEnumSymbolsProcW callback function that receives the symbol information. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |
| 5 | `options` | `std::uint32_t` | `in` | `4/4B` | Indicates possible options. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSymbolsExW(nullptr, 0ULL, L"", nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSymbolsForAddr`

**Kind:** `Function` | **Ordinal:** `1199` | **RVA:** `0x166C70` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsymbolsforaddr)

Enumerates the symbols for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `address`, `enumSymbolsCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!EnumSymForAddr`, `dbghelp!quit`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymEnumSymbolsForAddr`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSymbolsForAddr(HANDLE hProcess, std::uint64_t address, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address for which symbols are to be located. The address does not have to be on a symbol boundary. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. This function is called for every symbol found at Address . For more information, see SymEnumSymbolsProc . |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSymbolsForAddr(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSymbolsForAddrW`

**Kind:** `Function` | **Ordinal:** `1200` | **RVA:** `0x166DC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsymbolsforaddrw)

Enumerates the symbols for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `address`, `enumSymbolsCallback`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!EnumSymForAddr`, `dbghelp!quit`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!EnumModuleTypedData`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSymbolsForAddrW(HANDLE hProcess, std::uint64_t address, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address for which symbols are to be located. The address does not have to be on a symbol boundary. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | An application-defined callback function. This function is called for every symbol found at Address . For more information, see SymEnumSymbolsProc . |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | Optional user-defined data. This value is passed to the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSymbolsForAddrW(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumSymbolsW`

**Kind:** `Function` | **Ordinal:** `1201` | **RVA:** `0x166F10` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumsymbolsw)

Enumerates all symbols in a process. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `baseOfDll`, `mask`, `enumSymbolsCallback` (+1 more)); delegates to `dbghelp!SymEnumSymbolsExW`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymEnumSymbolsExW`
- **Callers (8 across corpus):** `dbgeng!CheckForTypeInfo`, `dbgeng!DbgTypes::CollectParams`, `dbgeng!UnmanagedStackFrameInfo::EnumLocalsStatic`, `dbgeng!EnumerateTypes`, `dbgeng!FindLocalSymbol`, `dbgeng!FindTypeInfoInMod`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumSymbolsW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `mask` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard string that indicates the names of the symbols to be enumerated. The text can optionally contain the wildcards, "*" and "?". |
| 3 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A SymEnumSymbolsProc callback function that receives the symbol information. |
| 4 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumSymbolsW(nullptr, 0ULL, L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumTypes`

**Kind:** `Function` | **Ordinal:** `1202` | **RVA:** `0x166F40` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumtypes)

Enumerates all user-defined types. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `enumSymbolsCallback`, `userContext`); delegates to `dbghelp!EnumTypes`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumTypes`
- **Callers (1 across corpus):** `imagehlp!SymEnumTypes`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumTypes(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A pointer to an SymEnumSymbolsProc callback function that receives the symbol information. |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value to be passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context information for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumTypes(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumTypesByName`

**Kind:** `Function` | **Ordinal:** `1203` | **RVA:** `0x166F90` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumtypesbyname)

Enumerates all user-defined types. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `baseOfDll`, `mask`, `enumSymbolsCallback` (+1 more)); delegates to `dbghelp!ansi2wcs`, `dbghelp!EnumTypes`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!ansi2wcs`, `dbghelp!EnumTypes`
- **Callers (2 across corpus):** `imagehlp!SymEnumTypesByName`, `tdh!InternalBinPlaceWppFmt`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumTypesByName(HANDLE hProcess, std::uint64_t baseOfDll, const char* mask, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `mask` | `const char*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the symbols to be enumerated. To specify a module name, use the ! mod syntax. |
| 3 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A pointer to an SymEnumSymbolsProc callback function that receives the symbol information. |
| 4 | `userContext` | `void*` | `in` | `8/4B` | A user-defined value to be passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context information for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumTypesByName(nullptr, 0ULL, "", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumTypesByNameW`

**Kind:** `Function` | **Ordinal:** `1204` | **RVA:** `0x167060` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumtypesbynamew)

Enumerates all user-defined types. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `baseOfDll`, `mask`, `enumSymbolsCallback` (+1 more)); delegates to `dbghelp!EnumTypes`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumTypes`
- **Callers (3 across corpus):** `dbgeng!EnumerateTypes`, `dbgeng!GetSymbolMatches`, `imagehlp!SymEnumTypesByNameW`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumTypesByNameW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* mask, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `mask` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the symbols to be enumerated. To specify a module name, use the ! mod syntax. |
| 3 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A pointer to an SymEnumSymbolsProc callback function that receives the symbol information. |
| 4 | `userContext` | `void*` | `in` | `8/4B` | A user-defined value to be passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context information for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumTypesByNameW(nullptr, 0ULL, L"", nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumTypesW`

**Kind:** `Function` | **Ordinal:** `1205` | **RVA:** `0x1670C0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumtypesw)

Enumerates all user-defined types. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `enumSymbolsCallback`, `userContext`); delegates to `dbghelp!EnumTypes`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumTypes`
- **Callers (3 across corpus):** `dbgeng!CheckForTypeInfo`, `dbgeng!FindTypeInfoInMod`, `imagehlp!SymEnumTypesW`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumTypesW(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A pointer to an SymEnumSymbolsProc callback function that receives the symbol information. |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value to be passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context information for the callback function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumTypesW(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateModules`

**Kind:** `Function` | **Ordinal:** `1206` | **RVA:** `0x167110` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratemodules)

Enumerates all modules that have been loaded for the process by the SymLoadModule64 or SymLoadModuleEx function.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!EnumerateModules`
- **Callers (1 across corpus):** `imagehlp!SymEnumerateModules64`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateModules(HANDLE hProcess, void* enumModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `enumModulesCallback` | `void*` | `in` | `8/4B` | The enumeration callback function. This function is called once per module. For more information, see SymEnumerateModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateModules(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateModules64`

**Kind:** `Function` | **Ordinal:** `1207` | **RVA:** `0x167110` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratemodules64)

Enumerates all modules that have been loaded for the process by the SymLoadModule64 or SymLoadModuleEx function.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!EnumerateModules`
- **Callers (1 across corpus):** `imagehlp!SymEnumerateModules64`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateModules64(HANDLE hProcess, void* enumModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `enumModulesCallback` | `void*` | `in` | `8/4B` | The enumeration callback function. This function is called once per module. For more information, see SymEnumerateModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateModules64(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateModulesW64`

**Kind:** `Function` | **Ordinal:** `1208` | **RVA:** `0x167150` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratemodulesw64)

Enumerates all modules that have been loaded for the process by the SymLoadModule64 or SymLoadModuleEx function.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!EnumerateModules`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateModulesW64(HANDLE hProcess, void* enumModulesCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `enumModulesCallback` | `void*` | `in` | `8/4B` | The enumeration callback function. This function is called once per module. For more information, see SymEnumerateModulesProc64 . |
| 2 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateModulesW64(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateSymbols`

**Kind:** `Function` | **Ordinal:** `1209` | **RVA:** `0x167190` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratesymbols)

Enumerates all the symbols for a specified module. Note This function is provided only for compatibility. Applications should use SymEnumSymbols , which is faster and more powerful.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumSymbols`
- **Callers (1 across corpus):** `imagehlp!SymEnumerateSymbols64`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateSymbols(HANDLE hProcess, std::uint32_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint32_t` | `in` | `4/4B` | The base address of the module for which symbols are to be enumerated. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | The callback function that receives the symbol information. For more information, see SymEnumerateSymbolsProc64 . |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is passed to the callback function. Typically, this parameter is used by an application to pass a pointer to a data structure that enables the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateSymbols(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateSymbols64`

**Kind:** `Function` | **Ordinal:** `1210` | **RVA:** `0x167190` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratesymbols64)

Enumerates all the symbols for a specified module. Note This function is provided only for compatibility. Applications should use SymEnumSymbols , which is faster and more powerful.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumSymbols`
- **Callers (1 across corpus):** `imagehlp!SymEnumerateSymbols64`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateSymbols64(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module for which symbols are to be enumerated. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | The callback function that receives the symbol information. For more information, see SymEnumerateSymbolsProc64 . |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is passed to the callback function. Typically, this parameter is used by an application to pass a pointer to a data structure that enables the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateSymbols64(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateSymbolsW`

**Kind:** `Function` | **Ordinal:** `1211` | **RVA:** `0x1671E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratesymbolsw)

Enumerates all the symbols for a specified module. Note This function is provided only for compatibility. Applications should use SymEnumSymbols , which is faster and more powerful.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumSymbols`
- **Callers (1 across corpus):** `imagehlp!SymEnumerateSymbolsW64`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateSymbolsW(HANDLE hProcess, std::uint32_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint32_t` | `in` | `4/4B` | The base address of the module for which symbols are to be enumerated. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | The callback function that receives the symbol information. For more information, see SymEnumerateSymbolsProc64 . |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is passed to the callback function. Typically, this parameter is used by an application to pass a pointer to a data structure that enables the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateSymbolsW(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymEnumerateSymbolsW64`

**Kind:** `Function` | **Ordinal:** `1212` | **RVA:** `0x1671E0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symenumeratesymbolsw64)

Enumerates all the symbols for a specified module. Note This function is provided only for compatibility. Applications should use SymEnumSymbols , which is faster and more powerful.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!EnumSymbols`
- **Callers (1 across corpus):** `imagehlp!SymEnumerateSymbolsW64`
- **Signature:** `std::int32_t CBNT_WINAPI SymEnumerateSymbolsW64(HANDLE hProcess, std::uint64_t baseOfDll, void* enumSymbolsCallback, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module for which symbols are to be enumerated. |
| 2 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | The callback function that receives the symbol information. For more information, see SymEnumerateSymbolsProc64 . |
| 3 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is passed to the callback function. Typically, this parameter is used by an application to pass a pointer to a data structure that enables the callback function establish some type of context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymEnumerateSymbolsW64(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFindDebugInfoFile`

**Kind:** `Function` | **Ordinal:** `1213` | **RVA:** `0x16AAA0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfinddebuginfofile)

Locates a .dbg file in the process search path. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `fileName`, `debugFilePath`, `callback` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `HANDLE`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!AnsiToUnicode`, `dbghelp!FindDbg`, `dbghelp!FreeIt`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `HANDLE CBNT_WINAPI SymFindDebugInfoFile(HANDLE hProcess, const char* fileName, char* debugFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `fileName` | `const char*` | `in` | `8/4B` | The name of the .dbg file. You can use a partial path. |
| 2 | `debugFilePath` | `char*` | `out` | `8/4B` | The fully qualified path of the .dbg file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in, opt` | `8/4B` | An application-defined callback function that verifies whether the correct file was found or the function should continue its search. For more information, see FindDebugInfoFileProc . This parameter can be NULL . |
| 4 | `callerData` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. This parameter is typically used by an application to pass a pointer to a data structure that provides some context for the callback function. |

- **Returns:** If the function succeeds, the return value is an open handle to the .dbg file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char debugFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFindDebugInfoFile(nullptr, "", debugFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymFindDebugInfoFileW`

**Kind:** `Function` | **Ordinal:** `1214` | **RVA:** `0x16AB90` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfinddebuginfofilew)

Locates a .dbg file in the process search path. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `fileName`, `debugFilePath`, `callback` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `HANDLE`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FindDbg`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `HANDLE CBNT_WINAPI SymFindDebugInfoFileW(HANDLE hProcess, const wchar_t* fileName, wchar_t* debugFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the .dbg file. You can use a partial path. |
| 2 | `debugFilePath` | `wchar_t*` | `out` | `8/4B` | The fully qualified path of the .dbg file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in, opt` | `8/4B` | An application-defined callback function that verifies whether the correct file was found or the function should continue its search. For more information, see FindDebugInfoFileProc . This parameter can be NULL . |
| 4 | `callerData` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. This parameter is typically used by an application to pass a pointer to a data structure that provides some context for the callback function. |

- **Returns:** If the function succeeds, the return value is an open handle to the .dbg file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t debugFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFindDebugInfoFileW(nullptr, L"", debugFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymFindExecutableImage`

**Kind:** `Function` | **Ordinal:** `1215` | **RVA:** `0x16AC20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfindexecutableimage)

Locates an executable file in the process search path. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `fileName`, `imageFilePath`, `callback` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `HANDLE`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!CvtAnsi2Wcs`, `dbghelp!FindExe`, `dbghelp!CvtWcs2Ansi`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `HANDLE CBNT_WINAPI SymFindExecutableImage(HANDLE hProcess, const char* fileName, char* imageFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `fileName` | `const char*` | `in` | `8/4B` | The name of the executable file. You can use a partial path. |
| 2 | `imageFilePath` | `char*` | `out` | `8/4B` | The fully qualified path of the executable file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in` | `8/4B` | An application-defined callback function that verifies whether the correct executable file was found, or whether the function should continue its search. For more information, see FindExecutableImageProc . This parameter can be NULL . |
| 4 | `callerData` | `void*` | `in` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. This parameter is typically used by an application to pass a pointer to a data structure that provides some context for the callback function. |

- **Returns:** If the function succeeds, the return value is an open handle to the executable file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char imageFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFindExecutableImage(nullptr, "", imageFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymFindExecutableImageW`

**Kind:** `Function` | **Ordinal:** `1216` | **RVA:** `0x16AD20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfindexecutableimagew)

Locates an executable file in the process search path. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `fileName`, `imageFilePath`, `callback` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `HANDLE`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FindExe`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `HANDLE CBNT_WINAPI SymFindExecutableImageW(HANDLE hProcess, const wchar_t* fileName, wchar_t* imageFilePath, void* callback, void* callerData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the executable file. You can use a partial path. |
| 2 | `imageFilePath` | `wchar_t*` | `out` | `8/4B` | The fully qualified path of the executable file. This buffer must be at least MAX_PATH+1 characters. |
| 3 | `callback` | `void*` | `in` | `8/4B` | An application-defined callback function that verifies whether the correct executable file was found, or whether the function should continue its search. For more information, see FindExecutableImageProc . This parameter can be NULL . |
| 4 | `callerData` | `void*` | `in` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. This parameter is typically used by an application to pass a pointer to a data structure that provides some context for the callback function. |

- **Returns:** If the function succeeds, the return value is an open handle to the executable file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t imageFilePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFindExecutableImageW(nullptr, L"", imageFilePathBuf, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymFindFileInPath`

**Kind:** `Function` | **Ordinal:** `1217` | **RVA:** `0x16ADB0` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfindfileinpath)

Locates a symbol file or executable image. In `dbghelp.dll`, it accepts 10 parameter(s) (`hprocess`, `searchPath`, `fileName`, `id` (+6 more)); delegates to `dbghelp!pMemAlloc`, `dbghelp!AnsiToUnicode`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `flags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!pMemAlloc`, `dbghelp!AnsiToUnicode`, `dbghelp!FindFile`, `dbghelp!FreeIt`, `dbghelp!wcs2ansi`
- **Callers (3 across corpus):** `dbghelp!FindFileInPath`, `dbghelp!FindFileInSearchPath`, `imagehlp!SymFindFileInPath`
- **Signature:** `std::int32_t CBNT_WINAPI SymFindFileInPath(HANDLE hprocess, const char* searchPath, const char* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, char* foundFile, void* callback, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hprocess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `searchPath` | `const char*` | `in, opt` | `8/4B` | The search path. This can be multiple paths separated by semicolons. It can include both directories and symbol servers. If this parameter is NULL , the function uses the search path set using the SymSetSearchPath or SymInitialize function. |
| 2 | `fileName` | `const char*` | `in` | `8/4B` | The name of the file. You can specify a path; however, only the file name is used. |
| 3 | `id` | `void*` | `in, opt` | `8/4B` | The first of three identifying parameters (see Remarks). |
| 4 | `two` | `std::uint32_t` | `in` | `4/4B` | The second of three identifying parameters (see Remarks). |
| 5 | `three` | `std::uint32_t` | `in` | `4/4B` | The third of three identifying parameters (see Remarks). |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | The format of the id parameter. This parameter can be one of the following values. |
| 7 | `foundFile` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path to the symbol file. This buffer must be at least MAX_PATH+1 characters. |
| 8 | `callback` | `void*` | `in, opt` | `8/4B` | A SymFindFileInPathProc callback function. |
| 9 | `context` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. This parameter is typically used by an application to pass a pointer to a data structure that provides some context for the callback function. |

- **Returns:** If the server locates a valid symbol file, it returns TRUE ; otherwise, it returns FALSE and GetLastError returns a value that indicates why the symbol file was not returned.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
char foundFileBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFindFileInPath(nullptr, "", "", nullptr, 0U, 0U, 0U, foundFileBuf, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFindFileInPathW`

**Kind:** `Function` | **Ordinal:** `1218` | **RVA:** `0x2FE40` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfindfileinpathw)

Locates a symbol file or executable image. In `dbghelp.dll`, it accepts 10 parameter(s) (`hprocess`, `searchPath`, `fileName`, `id` (+6 more)); delegates to `dbghelp!FindFile`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~34 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!FindFile`
- **Callers (5 across corpus):** `dbgeng!<lambda_2d5bc099df916c3b4d2caf8ea1617962>::operator(`, `dbgeng!<lambda_da228ece56d907d94dc1ee970195c9ec>::operator(`, `dbgeng!FindImageFile`, `dbghelp!SymGetSymbolFileW`, `imagehlp!SymFindFileInPathW`
- **Signature:** `std::int32_t CBNT_WINAPI SymFindFileInPathW(HANDLE hprocess, const wchar_t* searchPath, const wchar_t* fileName, void* id, std::uint32_t two, std::uint32_t three, std::uint32_t flags, wchar_t* foundFile, void* callback, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hprocess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `searchPath` | `const wchar_t*` | `in, opt` | `8/4B` | The search path. This can be multiple paths separated by semicolons. It can include both directories and symbol servers. If this parameter is NULL , the function uses the search path set using the SymSetSearchPath or SymInitialize function. |
| 2 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The name of the file. You can specify a path; however, only the file name is used. |
| 3 | `id` | `void*` | `in, opt` | `8/4B` | The first of three identifying parameters (see Remarks). |
| 4 | `two` | `std::uint32_t` | `in` | `4/4B` | The second of three identifying parameters (see Remarks). |
| 5 | `three` | `std::uint32_t` | `in` | `4/4B` | The third of three identifying parameters (see Remarks). |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | The format of the id parameter. This parameter can be one of the following values. |
| 7 | `foundFile` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path to the symbol file. This buffer must be at least MAX_PATH+1 characters. |
| 8 | `callback` | `void*` | `in, opt` | `8/4B` | A SymFindFileInPathProc callback function. |
| 9 | `context` | `void*` | `in, opt` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. This parameter is typically used by an application to pass a pointer to a data structure that provides some context for the callback function. |

- **Returns:** If the server locates a valid symbol file, it returns TRUE ; otherwise, it returns FALSE and GetLastError returns a value that indicates why the symbol file was not returned.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
wchar_t foundFileBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFindFileInPathW(nullptr, L"", L"", nullptr, 0U, 0U, 0U, foundFileBuf, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFreeDiaString`

**Kind:** `Function` | **Ordinal:** `1112` | **RVA:** `0x164A90` | **CC:** `stdcall` | **x86 stack:** `4B`

Releases dia string within the DbgHelp symbol engine; delegates to `kernelbase!LocalFree` (frees the specified local memory object and invalidates its handle); reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!LocalFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `void CBNT_WINAPI SymFreeDiaString(std::uint16_t* outputWords)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeSymFreeDiaString(nullptr); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!SymFromAddr`

**Kind:** `Function` | **Ordinal:** `1219` | **RVA:** `0xEF70` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromaddr)

Retrieves symbol information for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `address`, `displacement`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SympGetSymFromAddr`, `dbghelp!siw2si`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `imagehlp!SymFromAddr`, `tdh!ProcessFunctionName`, `windows.globalization.phonenumberformatting!sub_180078640`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromAddr(HANDLE hProcess, std::uint64_t address, std::uint64_t* displacement, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address for which a symbol should be located. The address does not have to be on a symbol boundary. If the address comes after the beginning of a symbol and before the end of the symbol, the symbol is found. |
| 2 | `displacement` | `std::uint64_t*` | `out, opt` | `8/4B` | The displacement from the beginning of the symbol, or zero. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. The symbol name is variable in length; therefore this buffer must be large enough to hold the name stored at the end of the SYMBOL_INFO structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t displacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromAddr(nullptr, 0ULL, &displacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromAddrW`

**Kind:** `Function` | **Ordinal:** `1220` | **RVA:** `0x2D520` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromaddrw)

Retrieves symbol information for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `address`, `displacement`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymFromInlineContextW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (14 across corpus):** `dbgeng!DebugClient::AddSyntheticSymbolWide`, `dbgeng!GetAdjacentSymOffsets`, `dbgeng!MachineInfo::GetDecodeCodeFlow`, `dbgeng!GetNearSymbol`, `dbgeng!GetThisAdjustForCurrentScope`, `dbgeng!IgnoreEnumeratedSymbol`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromAddrW(HANDLE hProcess, std::uint64_t address, std::uint64_t* displacement, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address for which a symbol should be located. The address does not have to be on a symbol boundary. If the address comes after the beginning of a symbol and before the end of the symbol, the symbol is found. |
| 2 | `displacement` | `std::uint64_t*` | `out, opt` | `8/4B` | The displacement from the beginning of the symbol, or zero. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. The symbol name is variable in length; therefore this buffer must be large enough to hold the name stored at the end of the SYMBOL_INFO structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t displacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromAddrW(nullptr, 0ULL, &displacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromIndex`

**Kind:** `Function` | **Ordinal:** `1221` | **RVA:** `0x167230` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromindex)

Retrieves symbol information for the specified index. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `index`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~18 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!SymFromIndexW`, `dbghelp!siw2si`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromIndex(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `index` | `std::uint32_t` | `in` | `4/4B` | A unique value for the symbol. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromIndex(nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromIndexW`

**Kind:** `Function` | **Ordinal:** `1222` | **RVA:** `0x1672D0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromindexw)

Retrieves symbol information for the specified index. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `index`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!GetSymFromIndex`, `dbghelp!siw2siw`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `dbgeng!DebugClient::GetSymbolEntryInformation`, `dbgeng!DebugClient::GetSymbolEntryStringWide`, `dbgeng!DebugClient::RemoveSyntheticSymbol`, `dbghelp!SymFromIndex`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromIndexW(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `index` | `std::uint32_t` | `in` | `4/4B` | A unique value for the symbol. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_NOT_FOUND`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromIndexW(nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromInlineContext`

**Kind:** `Function` | **Ordinal:** `1223` | **RVA:** `0xF0D0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfrominlinecontext)

Retrieves symbol information for the specified address and inline context.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SympGetSymFromAddr`, `dbghelp!siw2si`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymFromInlineContext`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromInlineContext(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext, std::uint64_t* displacement, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address for which a symbol should be located. The address does not have to be on a symbol boundary. If the address comes after the beginning of a symbol and before the end of the symbol, the symbol is found. |
| 2 | `inlineContext` | `std::uint32_t` | `in` | `4/4B` | The inline context for which a symbol should be located. |
| 3 | `displacement` | `std::uint64_t*` | `out, opt` | `8/4B` | The displacement from the beginning of the symbol, or zero. |
| 4 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. The symbol name is variable in length; therefore this buffer must be large enough to hold the name stored at the end of the SYMBOL_INFO structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t displacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromInlineContext(nullptr, 0ULL, 0U, &displacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromInlineContextW`

**Kind:** `Function` | **Ordinal:** `1224` | **RVA:** `0x2D550` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfrominlinecontextw)

Retrieves symbol information for the specified address and inline context.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SympGetSymFromAddr`, `dbghelp!siw2siw`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `dbgeng!DotFrameEbpFix`, `dbgeng!Breakpoint::EvalAddrExpression`, `dbgeng!TypedData::FindSymbolByOffset`, `dbgeng!SetSymbolMatchBp`, `dbghelp!SymFromAddrW`, `imagehlp!SymFromInlineContextW`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromInlineContextW(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext, std::uint64_t* displacement, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address for which a symbol should be located. The address does not have to be on a symbol boundary. If the address comes after the beginning of a symbol and before the end of the symbol, the symbol is found. |
| 2 | `inlineContext` | `std::uint32_t` | `in` | `4/4B` | The inline context for which a symbol should be located. |
| 3 | `displacement` | `std::uint64_t*` | `out, opt` | `8/4B` | The displacement from the beginning of the symbol, or zero. |
| 4 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. The symbol name is variable in length; therefore this buffer must be large enough to hold the name stored at the end of the SYMBOL_INFO structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t displacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromInlineContextW(nullptr, 0ULL, 0U, &displacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromName`

**Kind:** `Function` | **Ordinal:** `1225` | **RVA:** `0x1673D0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromname)

Retrieves symbol information for the specified name. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `name`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!AnsiToUnicode`, `dbghelp!GetSymFromName`, `dbghelp!FreeIt`, `dbghelp!siw2si`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymFromName`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromName(HANDLE hProcess, const char* name, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `name` | `const char*` | `in` | `8/4B` | The name of the symbol to be located. |
| 2 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromName(nullptr, "", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromNameW`

**Kind:** `Function` | **Ordinal:** `1226` | **RVA:** `0x167460` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromnamew)

Retrieves symbol information for the specified name. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `name`, `symbol`); delegates to `dbghelp!GetSymFromName`, `dbghelp!siw2siw`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!GetSymFromName`, `dbghelp!siw2siw`
- **Callers (5 across corpus):** `dbgeng!CppEvalExpression::CollectTemplateName`, `dbgeng!Debugger::TargetComposition::Utility::Symbols::Symbo`, `dbgeng!GetKdTargetMacAddress`, `dbgeng!Microsoft::Debuggers::CompressedPages::GetSymFromNam`, `dbgeng!GetTargetSymbolNameAddress`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromNameW(HANDLE hProcess, const wchar_t* name, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `name` | `const wchar_t*` | `in` | `8/4B` | The name of the symbol to be located. |
| 2 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromNameW(nullptr, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromToken`

**Kind:** `Function` | **Ordinal:** `1227` | **RVA:** `0x167490` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromtoken)

Retrieves symbol information for the specified managed code token. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `base`, `token`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`, `dbghelp!si2siw`, `dbghelp!SymFromTokenW`, `dbghelp!siw2si`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromToken(HANDLE hProcess, std::uint64_t base, std::uint32_t token, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the managed code module. |
| 2 | `token` | `std::uint32_t` | `in` | `4/4B` | The managed code token. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_ADDRESS`, `ERROR_MOD_NOT_FOUND`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromToken(nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFromTokenW`

**Kind:** `Function` | **Ordinal:** `1228` | **RVA:** `0x167550` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfromtokenw)

Retrieves symbol information for the specified managed code token. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `base`, `token`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!diaGetSymFromToken`, `dbghelp!siw2siw`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!Breakpoint::GetSourceLineEx`, `dbgeng!DebugClient::GetSymbolEntryByToken`, `dbghelp!SymFromToken`
- **Signature:** `std::int32_t CBNT_WINAPI SymFromTokenW(HANDLE hProcess, std::uint64_t base, std::uint32_t token, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the managed code module. |
| 2 | `token` | `std::uint32_t` | `in` | `4/4B` | The managed code token. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_ADDRESS`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFromTokenW(nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymFunctionTableAccess`

**Kind:** `Function` | **Ordinal:** `1229` | **RVA:** `0x2FC60` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfunctiontableaccess)

Retrieves the function table entry for the specified address. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `addrBase`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `void*`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymFunctionTableAccess64AccessRoutines`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `dbgeng!FindFpoDataForModule`, `dbgeng!DebugClient::GetFunctionEntryByOffset`, `dbgeng!OutputFunctionEntry`, `dbgeng!SwFunctionTableAccess`, `dbgeng!SynthesizeKnownFpo`, `imagehlp!SymFunctionTableAccess64`
- **Signature:** `void* CBNT_WINAPI SymFunctionTableAccess(HANDLE hProcess, std::uint32_t addrBase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `addrBase` | `std::uint32_t` | `in` | `4/4B` | The base address for which function table information is required. |

- **Returns:** If the function succeeds, the return value is a pointer to the function table entry. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_ADDRESS`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFunctionTableAccess(nullptr, 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymFunctionTableAccess64`

**Kind:** `Function` | **Ordinal:** `1230` | **RVA:** `0x2FC60` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfunctiontableaccess64)

Retrieves the function table entry for the specified address. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `addrBase`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `void*`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymFunctionTableAccess64AccessRoutines`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `dbgeng!FindFpoDataForModule`, `dbgeng!DebugClient::GetFunctionEntryByOffset`, `dbgeng!OutputFunctionEntry`, `dbgeng!SwFunctionTableAccess`, `dbgeng!SynthesizeKnownFpo`, `imagehlp!SymFunctionTableAccess64`
- **Signature:** `void* CBNT_WINAPI SymFunctionTableAccess64(HANDLE hProcess, std::uint64_t addrBase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `addrBase` | `std::uint64_t` | `in` | `8/8B` | The base address for which function table information is required. |

- **Returns:** If the function succeeds, the return value is a pointer to the function table entry. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_ADDRESS`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFunctionTableAccess64(nullptr, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymFunctionTableAccess64AccessRoutines`

**Kind:** `Function` | **Ordinal:** `1231` | **RVA:** `0xE360` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symfunctiontableaccess64accessroutines)

Finds a function table entry or frame pointer omission (FPO) record for an address. Use SymFunctionTableAccess64 instead.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!GetFeCache`, `dbghelp!FunctionEntryCache::FindDirect`, `dbghelp!GetTlsPtr`, `ucrtbase!memmove`, `ntdll!RtlSetLastWin32Error`, `dbghelp!LookupFunctionEntryX86`, `ucrtbase!_o__wcsicmp`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!FunctionTableAccessRoutineLocal`, `imagehlp!SymFunctionTableAccess64AccessRoutines`
- **Signature:** `void* CBNT_WINAPI SymFunctionTableAccess64AccessRoutines(HANDLE hProcess, std::uint64_t addrBase, void* readMemoryRoutine, void* getModuleBaseRoutine)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `addrBase` | `std::uint64_t` | `in` | `8/8B` | The base address for which function table information is required. |
| 2 | `readMemoryRoutine` | `void*` | `in, opt` | `8/4B` | Pointer to a read memory callback function. |
| 3 | `getModuleBaseRoutine` | `void*` | `in, opt` | `8/4B` | Pointer to a get module base callback function. |

- **Returns:** `void*`: valid handle/pointer on success; `nullptr` (or `INVALID_HANDLE_VALUE`) on failure with `GetLastError()` set.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_INVALID_ADDRESS`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymFunctionTableAccess64AccessRoutines(nullptr, 0ULL, nullptr, nullptr);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymGetDiaSession`

**Kind:** `Function` | **Ordinal:** `1113` | **RVA:** `0x164AA0` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves dia session within the DbgHelp symbol engine; delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModFromAddr`, `dbghelp!ATL::CComPtr<IDiaSymbol>::~CComPtr<IDiaSymbol>`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModFromAddr`, `dbghelp!ATL::CComPtr<IDiaSymbol>::~CComPtr<IDiaSymbol>`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `dbgeng!GetFunctionPrototypeString`, `dbgeng!Debugger::DataModel::Host::DataModelHost::InternalGe`, `dbgeng!Debugger::DataModel::Host::DataModelHost::InternalLo`, `dbgeng!Debugger::TargetComposition::Host::LegacyBridgeServi`, `imagehlp!SymGetDiaSession`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetDiaSession(void* objectContext, std::uint64_t value64, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetDiaSession(nullptr, 0ULL, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetDiaSource`

**Kind:** `Function` | **Ordinal:** `1114` | **RVA:** `0x164B40` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves dia source within the DbgHelp symbol engine; delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModFromAddr`, `dbghelp!ATL::CComPtr<IDiaSymbol>::~CComPtr<IDiaSymbol>`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModFromAddr`, `dbghelp!ATL::CComPtr<IDiaSymbol>::~CComPtr<IDiaSymbol>`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymGetDiaSource`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetDiaSource(void* objectContext, std::uint64_t value64, void** outPointer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetDiaSource(nullptr, 0ULL, &outPointerOut);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetExtendedOption`

**Kind:** `Function` | **Ordinal:** `1232` | **RVA:** `0x2D650` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetextendedoption)

Gets whether the specified extended symbol option on or off. In `dbghelp.dll`, it accepts 1 parameter(s) (`option`); returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Callers (4 across corpus):** `dbgeng!Debugger::DataModel::Host::Objects::SymbolsAdvancedS`, `dbghelp!PrepRE4Srch`, `dbghelp!aPrepRE4Srch`, `imagehlp!SymGetExtendedOption`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetExtendedOption(std::uint32_t option)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `option` | `std::uint32_t` | `in` | `4/4B` | The extended symbol option to check. The following are valid values. |

- **Returns:** The value of the specified symbol option.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetExtendedOption(0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetFileLineOffsets64`

**Kind:** `Function` | **Ordinal:** `1233` | **RVA:** `0x157FB0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetfilelineoffsets64)

Locates line information for the specified module and file name. In `dbghelp.dll`, it accepts 5 parameter(s) (`hProcess`, `moduleName`, `fileName`, `buffer` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_operatorState_BD6C & 0x400000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!aFindModule`, `dbghelp!GetFileLineOffsets`, `dbghelp!LoadSymbols`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!DebugClient::GetSourceFileLineOffsets`
- **Signature:** `std::uint32_t CBNT_WINAPI SymGetFileLineOffsets64(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint64_t* buffer, std::uint32_t bufferLines)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `moduleName` | `const char*` | `in, opt` | `8/4B` | The name of the module in which lines are to be located. If this parameter is NULL , the function searches all modules. |
| 2 | `fileName` | `const char*` | `in` | `8/4B` | The name of the file in which lines are to be located. |
| 3 | `buffer` | `std::uint64_t*` | `out` | `8/4B` | An array of offsets for each line. The offset for the line n is stored in element n-1. Array elements for lines that do not have line information are left unchanged. |
| 4 | `bufferLines` | `std::uint32_t` | `in` | `4/4B` | The size of the Buffer array, in elements. |

- **Returns:** If the function succeeds, the return value is the highest line number found. This value is zero if no line information was found. If the function fails, the return value is LINE_ERROR. To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t bufferVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetFileLineOffsets64(nullptr, "", "", &bufferVal, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymGetHomeDirectory`

**Kind:** `Function` | **Ordinal:** `1234` | **RVA:** `0x167660` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgethomedirectory)

Retrieves the home directory used by Dbghelp. In `dbghelp.dll`, it accepts 3 parameter(s) (`type`, `dir`, `size`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `const`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymGetHomeDirectoryW`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!homedir`
- **Signature:** `const void* CBNT_WINAPI SymGetHomeDirectory(std::uint32_t type, char* dir, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `type` | `std::uint32_t` | `in` | `4/4B` | The directory to be retrieved. This parameter can be one of the following values. |
| 1 | `dir` | `char*` | `out` | `8/4B` | A pointer to a string that receives the directory. |
| 2 | `size` | `std::size_t` | `in` | `8/4B` | The size of the output buffer, in characters. |

- **Returns:** If the function succeeds, the return value is a pointer to the dir parameter. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char dirBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetHomeDirectory(0U, dirBuf, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymGetHomeDirectoryW`

**Kind:** `Function` | **Ordinal:** `1235` | **RVA:** `0x1676E0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgethomedirectoryw)

Retrieves the home directory used by Dbghelp. In `dbghelp.dll`, it accepts 3 parameter(s) (`type`, `dir`, `size`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `wchar_t*`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymSetHomeDirectoryW`, `dbghelp!wcscpy_s_ex`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!ExpandCanonicalSearchPaths`, `dbgeng!IsModuleReloadNeeded`, `dbghelp!SymGetHomeDirectory`
- **Signature:** `wchar_t* CBNT_WINAPI SymGetHomeDirectoryW(std::uint32_t type, wchar_t* dir, std::size_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `type` | `std::uint32_t` | `in` | `4/4B` | The directory to be retrieved. This parameter can be one of the following values. |
| 1 | `dir` | `wchar_t*` | `out` | `8/4B` | A pointer to a string that receives the directory. |
| 2 | `size` | `std::size_t` | `in` | `8/4B` | The size of the output buffer, in characters. |

- **Returns:** If the function succeeds, the return value is a pointer to the dir parameter. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t dirBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetHomeDirectoryW(0U, dirBuf, 0ULL);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromAddr`

**Kind:** `Function` | **Ordinal:** `1236` | **RVA:** `0xF850` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefromaddr)

Locates the source line for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `dwAddr`, `pdwDisplacement`, `line`); delegates to `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Callers (3 across corpus):** `appverifui!ResolveSymbolForAddress`, `imagehlp!SymGetLineFromAddr64`, `tdh!ProcessFileLineInfo`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromAddr(HANDLE hProcess, std::uint32_t dwAddr, std::uint32_t* pdwDisplacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint32_t` | `in` | `4/4B` | The address for which a line should be located. It is not necessary for the address to be on a line boundary. If the address appears after the beginning of a line and before the end of the line, the line is found. |
| 2 | `pdwDisplacement` | `std::uint32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 3 | `line` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromAddr(nullptr, 0U, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromAddr64`

**Kind:** `Function` | **Ordinal:** `1237` | **RVA:** `0xF850` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefromaddr64)

Locates the source line for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `qwAddr`, `pdwDisplacement`, `line64`); delegates to `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Callers (3 across corpus):** `appverifui!ResolveSymbolForAddress`, `imagehlp!SymGetLineFromAddr64`, `tdh!ProcessFileLineInfo`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromAddr64(HANDLE hProcess, std::uint64_t qwAddr, std::uint32_t* pdwDisplacement, void* line64)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `qwAddr` | `std::uint64_t` | `in` | `8/8B` | The address for which a line should be located. It is not necessary for the address to be on a line boundary. If the address appears after the beginning of a line and before the end of the line, the line is found. |
| 2 | `pdwDisplacement` | `std::uint32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 3 | `line64` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromAddr64(nullptr, 0ULL, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromAddrEx`

**Kind:** `Function` | **Ordinal:** `1121` | **RVA:** `0xEFE0` | **CC:** `stdcall`

Retrieves line from addr ex within the DbgHelp symbol engine; delegates to `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromAddrEx(HANDLE process, std::uint64_t addr, void* remappingPrefs, std::uint32_t* displacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `addr` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying addr. |
| 2 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 3 | `displacement` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing displacement storage. |
| 4 | `line` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing line storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t displacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromAddrEx(nullptr, 0ULL, nullptr, &displacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromAddrW64`

**Kind:** `Function` | **Ordinal:** `1238` | **RVA:** `0x1677A0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefromaddrw64)

Locates the source line for the specified address. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `dwAddr`, `pdwDisplacement`, `line`); delegates to `dbghelp!SymGetLineFromInlineContextExW`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`
- **Callers (1 across corpus):** `windiag!`anonymous namespace'::sym_module_state::pid_state::`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromAddrW64(HANDLE hProcess, std::uint64_t dwAddr, std::uint32_t* pdwDisplacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint64_t` | `in` | `8/8B` | The address for which a line should be located. It is not necessary for the address to be on a line boundary. If the address appears after the beginning of a line and before the end of the line, the line is found. |
| 2 | `pdwDisplacement` | `std::uint32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 3 | `line` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromAddrW64(nullptr, 0ULL, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromInlineContext`

**Kind:** `Function` | **Ordinal:** `1239` | **RVA:** `0x1677D0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefrominlinecontext)

Locates the source line for the specified inline context. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `qwAddr`, `inlineContext`, `qwModuleBaseAddress` (+2 more)); delegates to `dbghelp!SymGetLineFromInlineContextEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextEx`
- **Callers (1 across corpus):** `imagehlp!SymGetLineFromInlineContext`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromInlineContext(HANDLE hProcess, std::uint64_t qwAddr, std::uint32_t inlineContext, std::uint64_t qwModuleBaseAddress, std::uint32_t* pdwDisplacement, void* line64)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `qwAddr` | `std::uint64_t` | `in` | `8/8B` | The address for which a line should be located. It is not necessary for the address to be on a line boundary. If the address appears after the beginning of a line and before the end of the line, the line is found. |
| 2 | `inlineContext` | `std::uint32_t` | `in` | `4/4B` | The inline context. |
| 3 | `qwModuleBaseAddress` | `std::uint64_t` | `in, opt` | `8/8B` | The base address of the module. |
| 4 | `pdwDisplacement` | `std::uint32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 5 | `line64` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromInlineContext(nullptr, 0ULL, 0U, 0ULL, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromInlineContextW`

**Kind:** `Function` | **Ordinal:** `1240` | **RVA:** `0x167810` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefrominlinecontextw)

Locates the source line for the specified inline context. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `dwAddr`, `inlineContext`, `qwModuleBaseAddress` (+2 more)); delegates to `dbghelp!SymGetLineFromInlineContextExW`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~20 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetLineFromInlineContextExW`
- **Callers (1 across corpus):** `imagehlp!SymGetLineFromInlineContextW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromInlineContextW(HANDLE hProcess, std::uint64_t dwAddr, std::uint32_t inlineContext, std::uint64_t qwModuleBaseAddress, std::uint32_t* pdwDisplacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint64_t` | `in` | `8/8B` | The address for which a line should be located. It is not necessary for the address to be on a line boundary. If the address appears after the beginning of a line and before the end of the line, the line is found. |
| 2 | `inlineContext` | `std::uint32_t` | `in` | `4/4B` | The inline context. |
| 3 | `qwModuleBaseAddress` | `std::uint64_t` | `in, opt` | `8/8B` | The base address of the module. |
| 4 | `pdwDisplacement` | `std::uint32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 5 | `line` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromInlineContextW(nullptr, 0ULL, 0U, 0ULL, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromName`

**Kind:** `Function` | **Ordinal:** `1241` | **RVA:** `0x167850` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefromname)

Locates a source line for the specified module, file name, and line number.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetLineFromNameEx64`
- **Callers (1 across corpus):** `imagehlp!SymGetLineFromName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromName(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `moduleName` | `const char*` | `in, opt` | `8/4B` | The name of the module in which a line is to be located. |
| 2 | `fileName` | `const char*` | `in, opt` | `8/4B` | The name of the file in which a line is to be located. If the application has more than one source file with this name, be sure to specify a full path. |
| 3 | `dwLineNumber` | `std::uint32_t` | `in` | `4/4B` | The line number to be located. |
| 4 | `plDisplacement` | `std::int32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 5 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::int32_t plDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromName(nullptr, "", "", 0U, &plDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromName64`

**Kind:** `Function` | **Ordinal:** `1242` | **RVA:** `0x167850` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefromname64)

Locates a source line for the specified module, file name, and line number.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetLineFromNameEx64`
- **Callers (1 across corpus):** `imagehlp!SymGetLineFromName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromName64(HANDLE hProcess, const char* moduleName, const char* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `moduleName` | `const char*` | `in, opt` | `8/4B` | The name of the module in which a line is to be located. |
| 2 | `fileName` | `const char*` | `in, opt` | `8/4B` | The name of the file in which a line is to be located. If the application has more than one source file with this name, be sure to specify a full path. |
| 3 | `dwLineNumber` | `std::uint32_t` | `in` | `4/4B` | The line number to be located. |
| 4 | `plDisplacement` | `std::int32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 5 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::int32_t plDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromName64(nullptr, "", "", 0U, &plDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromNameEx`

**Kind:** `Function` | **Ordinal:** `1122` | **RVA:** `0x164C20` | **CC:** `stdcall`

Retrieves line from name ex within the DbgHelp symbol engine; delegates to `dbghelp!AnsiToUnicode`, `dbghelp!SymGetLineFromNameExW64`, `dbghelp!FreeIt`, `dbghelp!llinew2lline`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymGetLineFromNameExW64`, `dbghelp!FreeIt`, `dbghelp!llinew2lline`
- **Callers (1 across corpus):** `dbghelp!SymGetLineFromName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromNameEx(HANDLE process, const char* moduleName, const char* fileName, std::uint32_t lineNumber, void* remappingPrefs, std::int32_t* displacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `moduleName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying module name. |
| 2 | `fileName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying file name. |
| 3 | `lineNumber` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying line number. |
| 4 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 5 | `displacement` | `std::int32_t*` | `in` | `8/4B` | Pointer (`std::int32_t*`) referencing displacement storage. |
| 6 | `line` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing line storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::int32_t displacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromNameEx(nullptr, "", "", 0U, nullptr, &displacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineFromNameW64`

**Kind:** `Function` | **Ordinal:** `1243` | **RVA:** `0x167880` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinefromnamew64)

Locates a source line for the specified module, file name, and line number.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetLineFromNameExW64`
- **Callers (1 across corpus):** `dbgeng!DebugClient::GetOffsetByLineWide`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineFromNameW64(HANDLE hProcess, const wchar_t* moduleName, const wchar_t* fileName, std::uint32_t dwLineNumber, std::int32_t* plDisplacement, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `moduleName` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the module in which a line is to be located. |
| 2 | `fileName` | `const wchar_t*` | `in, opt` | `8/4B` | The name of the file in which a line is to be located. If the application has more than one source file with this name, be sure to specify a full path. |
| 3 | `dwLineNumber` | `std::uint32_t` | `in` | `4/4B` | The line number to be located. |
| 4 | `plDisplacement` | `std::int32_t*` | `out` | `8/4B` | The displacement in bytes from the beginning of the line, or zero. |
| 5 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::int32_t plDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineFromNameW64(nullptr, L"", L"", 0U, &plDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineNext`

**Kind:** `Function` | **Ordinal:** `1244` | **RVA:** `0x1678B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinenext)

Retrieves the line information for the next source line. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `line`); delegates to `dbghelp!SymGetLineNextEx64`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetLineNextEx64`
- **Callers (1 across corpus):** `imagehlp!SymGetLineNext64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineNext(HANDLE hProcess, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure that contains the line information. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineNext(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineNext64`

**Kind:** `Function` | **Ordinal:** `1245` | **RVA:** `0x1678B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinenext64)

Retrieves the line information for the next source line. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `line`); delegates to `dbghelp!SymGetLineNextEx64`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetLineNextEx64`
- **Callers (1 across corpus):** `imagehlp!SymGetLineNext64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineNext64(HANDLE hProcess, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure that contains the line information. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineNext64(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineNextEx`

**Kind:** `Function` | **Ordinal:** `1123` | **RVA:** `0x165350` | **CC:** `stdcall`

Retrieves line next ex within the DbgHelp symbol engine; delegates to `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`
- **Callers (1 across corpus):** `dbghelp!SymGetLineNext64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineNextEx(HANDLE process, void* remappingPrefs, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 2 | `line` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing line storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineNextEx(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLineNextW64`

**Kind:** `Function` | **Ordinal:** `1246` | **RVA:** `0x1678C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlinenextw64)

Retrieves the line information for the next source line. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `line`); delegates to `dbghelp!GetLineNextPrev`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!GetLineNextPrev`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLineNextW64(HANDLE hProcess, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure that contains the line information. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLineNextW64(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLinePrev`

**Kind:** `Function` | **Ordinal:** `1247` | **RVA:** `0x1678E0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlineprev)

Retrieves the line information for the previous source line. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `line`); delegates to `dbghelp!SymGetLinePrevEx64`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetLinePrevEx64`
- **Callers (1 across corpus):** `imagehlp!SymGetLinePrev64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLinePrev(HANDLE hProcess, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLinePrev(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLinePrev64`

**Kind:** `Function` | **Ordinal:** `1248` | **RVA:** `0x1678E0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlineprev64)

Retrieves the line information for the previous source line. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `line`); delegates to `dbghelp!SymGetLinePrevEx64`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetLinePrevEx64`
- **Callers (1 across corpus):** `imagehlp!SymGetLinePrev64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLinePrev64(HANDLE hProcess, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLinePrev64(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLinePrevEx`

**Kind:** `Function` | **Ordinal:** `1124` | **RVA:** `0x165400` | **CC:** `stdcall`

Retrieves line prev ex within the DbgHelp symbol engine; delegates to `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!lline2llinew`, `dbghelp!GetLineNextPrev`, `dbghelp!llinew2lline`
- **Callers (1 across corpus):** `dbghelp!SymGetLinePrev64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLinePrevEx(HANDLE process, void* remappingPrefs, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `process` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `remappingPrefs` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing remapping prefs storage. |
| 2 | `line` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing line storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLinePrevEx(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetLinePrevW64`

**Kind:** `Function` | **Ordinal:** `1249` | **RVA:** `0x1678F0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetlineprevw64)

Retrieves the line information for the previous source line. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `line`); delegates to `dbghelp!GetLineNextPrev`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!GetLineNextPrev`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetLinePrevW64(HANDLE hProcess, void* line)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `line` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_LINE64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetLinePrevW64(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetModuleBase`

**Kind:** `Function` | **Ordinal:** `1250` | **RVA:** `0xEE80` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetmodulebase)

Retrieves the base address of the module that contains the specified address.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `faultrep!_werDetail::UtilConvertDbgFrameToWerFrame`, `imagehlp!SymGetModuleBase64`
- **Signature:** `std::uint32_t CBNT_WINAPI SymGetModuleBase(HANDLE hProcess, std::uint32_t dwAddr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint32_t` | `in` | `4/4B` | The virtual address that is contained in one of the modules loaded by the SymLoadModule64 function. |

- **Returns:** If the function succeeds, the return value is a nonzero virtual address. The value is the base address of the module containing the address specified by the dwAddr parameter. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetModuleBase(nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymGetModuleBase64`

**Kind:** `Function` | **Ordinal:** `1251` | **RVA:** `0xEE80` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetmodulebase64)

Retrieves the base address of the module that contains the specified address.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `faultrep!_werDetail::UtilConvertDbgFrameToWerFrame`, `imagehlp!SymGetModuleBase64`
- **Signature:** `std::uint64_t CBNT_WINAPI SymGetModuleBase64(HANDLE hProcess, std::uint64_t qwAddr)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `qwAddr` | `std::uint64_t` | `in` | `8/8B` | The virtual address that is contained in one of the modules loaded by the SymLoadModule64 function. |

- **Returns:** If the function succeeds, the return value is a nonzero virtual address. The value is the base address of the module containing the address specified by the dwAddr parameter. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetModuleBase64(nullptr, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymGetModuleInfo`

**Kind:** `Function` | **Ordinal:** `1252` | **RVA:** `0xF200` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetmoduleinfo)

Retrieves the module information of the specified module. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `dwAddr`, `moduleInfo`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~26 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!SymGetModuleInfoW64`, `dbghelp!SympConvertUnicodeModule64ToAnsiModule64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `appverifui!ResolveSymbolForAddress`, `dbghelp!GetModuleBaseRoutineLocal`, `imagehlp!SymGetModuleInfo64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetModuleInfo(HANDLE hProcess, std::uint32_t dwAddr, void* moduleInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint32_t` | `in` | `4/4B` | The virtual address that is contained in one of the modules loaded by the SymLoadModule64 function |
| 2 | `moduleInfo` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_MODULE64 structure. The SizeOfStruct member must be set to the size of the IMAGEHLP_MODULE64 structure. An invalid value will result in an error. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STRUNCATE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetModuleInfo(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetModuleInfo64`

**Kind:** `Function` | **Ordinal:** `1253` | **RVA:** `0xF200` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetmoduleinfo64)

Retrieves the module information of the specified module. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `qwAddr`, `moduleInfo`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~26 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!SymGetModuleInfoW64`, `dbghelp!SympConvertUnicodeModule64ToAnsiModule64`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `appverifui!ResolveSymbolForAddress`, `dbghelp!GetModuleBaseRoutineLocal`, `imagehlp!SymGetModuleInfo64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetModuleInfo64(HANDLE hProcess, std::uint64_t qwAddr, void* moduleInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `qwAddr` | `std::uint64_t` | `in` | `8/8B` | The virtual address that is contained in one of the modules loaded by the SymLoadModule64 function. |
| 2 | `moduleInfo` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_MODULE64 structure. The SizeOfStruct member must be set to the size of the IMAGEHLP_MODULE64 structure. An invalid value will result in an error. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STRUNCATE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetModuleInfo64(nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetModuleInfoW`

**Kind:** `Function` | **Ordinal:** `1254` | **RVA:** `0xF2C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetmoduleinfow)

Retrieves the module information of the specified module. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `dwAddr`, `moduleInfo`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dispatches `switch (v24)` across 3 case(s) (incl. `808534606`, `1114654028`, `1396986706`); Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `ucrtbase!memset`, `ucrtbase!_o_wcsncat_s`, `ucrtbase!_o__errno`, `ucrtbase!_o_wcscpy_s`, `kernelbase!MultiByteToWideChar`, `ntdll!RtlSetLastWin32Error`, `dbghelp!wcscpy_s_ex`, `dbghelp!ansi2wcs`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (27 across corpus):** `dbgeng!<lambda_1cc75f85e5bd0d63693ee149d793b8e6>::operator(`, `dbgeng!StackFrameInfo::CanUnwind`, `dbgeng!ChangePath`, `dbgeng!CreateCabFromDump`, `dbgeng!DotCopySym`, `dbgeng!DotSendFile`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetModuleInfoW(HANDLE hProcess, std::uint32_t dwAddr, void* moduleInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint32_t` | `in` | `4/4B` | The virtual address that is contained in one of the modules loaded by the SymLoadModule64 function |
| 2 | `moduleInfo` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_MODULE64 structure. The SizeOfStruct member must be set to the size of the IMAGEHLP_MODULE64 structure. An invalid value will result in an error. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STRUNCATE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetModuleInfoW(nullptr, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetModuleInfoW64`

**Kind:** `Function` | **Ordinal:** `1255` | **RVA:** `0xF2C0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetmoduleinfow64)

Retrieves the module information of the specified module. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `qwAddr`, `moduleInfo`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dispatches `switch (v24)` across 3 case(s) (incl. `808534606`, `1114654028`, `1396986706`); Performs multi-byte / UTF-16 character encoding conversion; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `ucrtbase!memset`, `ucrtbase!_o_wcsncat_s`, `ucrtbase!_o__errno`, `ucrtbase!_o_wcscpy_s`, `kernelbase!MultiByteToWideChar`, `ntdll!RtlSetLastWin32Error`, `dbghelp!wcscpy_s_ex`, `dbghelp!ansi2wcs`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (27 across corpus):** `dbgeng!<lambda_1cc75f85e5bd0d63693ee149d793b8e6>::operator(`, `dbgeng!StackFrameInfo::CanUnwind`, `dbgeng!ChangePath`, `dbgeng!CreateCabFromDump`, `dbgeng!DotCopySym`, `dbgeng!DotSendFile`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetModuleInfoW64(HANDLE hProcess, std::uint64_t qwAddr, void* moduleInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `qwAddr` | `std::uint64_t` | `in` | `8/8B` | The virtual address that is contained in one of the modules loaded by the SymLoadModule64 function. |
| 2 | `moduleInfo` | `void*` | `out` | `8/4B` | A pointer to an IMAGEHLP_MODULEW64 structure. The SizeOfStruct member must be set to the size of the IMAGEHLP_MODULEW64 structure. An invalid value will result in an error. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STRUNCATE`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetModuleInfoW64(nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetOmapBlockBase`

**Kind:** `Function` | **Ordinal:** `1125` | **RVA:** `0x1654B0` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves omap block base within the DbgHelp symbol engine; delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModFromAddr`, `dbghelp!GetOmapEntry`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModFromAddr`, `dbghelp!GetOmapEntry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!block`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetOmapBlockBase(void* objectContext, std::uint64_t value64, std::uint64_t* outQword)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetOmapBlockBase(nullptr, 0ULL, &outQwordVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetOmaps`

**Kind:** `Function` | **Ordinal:** `1256` | **RVA:** `0x167910` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetomaps)

Retrieves the omap tables within a loaded module. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `baseOfDll`, `omapTo`, `cOmapTo` (+2 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModFromAddr`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetOmaps(HANDLE hProcess, std::uint64_t baseOfDll, void* omapTo, std::uint64_t* cOmapTo, void* omapFrom, std::uint64_t* cOmapFrom)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `omapTo` | `void*` | `out` | `8/4B` | An array of address map entries to the new image layout taken from the original layout. For details on the map entries, see the OMAP structure. |
| 3 | `cOmapTo` | `std::uint64_t*` | `out` | `8/4B` | The number of entries in the OmapTo array. |
| 4 | `omapFrom` | `void*` | `out` | `8/4B` | An array of address map entries from the new image layout to the original layout (as described by the debug symbols). For details on the map entries, see the OMAP structure. |
| 5 | `cOmapFrom` | `std::uint64_t*` | `out` | `8/4B` | The number of entries in the OmapFrom array. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails (the omap is not found), the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint64_t cOmapToVal{};
std::uint64_t cOmapFromVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetOmaps(nullptr, 0ULL, nullptr, &cOmapToVal, nullptr, &cOmapFromVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetOptions`

**Kind:** `Function` | **Ordinal:** `1257` | **RVA:** `0x2FA80` | **CC:** `stdcall` | **x86 stack:** `0B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetoptions)

Retrieves the current option mask. In `dbghelp.dll`, it takes no parameters; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Callers (11 across corpus):** `dbgeng!<lambda_1cc75f85e5bd0d63693ee149d793b8e6>::operator(`, `dbgeng!DiagnosticLog`, `dbgeng!DotSrcNoisy`, `dbgeng!TypedData::GetSymUdtVtableChildren`, `dbgeng!ParseSrcOptCmd`, `dbgeng!SetSymOptions`
- **Signature:** `std::uint32_t CBNT_WINAPI SymGetOptions()`

- **Returns:** The function returns the current options that have been set. Zero is a valid value and indicates that all options are turned off.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetOptions();
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymGetParentWindow`

**Kind:** `Function` | **Ordinal:** `1258` | **RVA:** `0x167A00` | **CC:** `stdcall` | **x86 stack:** `4B`

Build 26340 `DbgHelp symbol engine` constant-return stub for `get parent window` in `dbghelp.dll` (accepts `1` ABI parameter(s)): returns `true` directly without invoking lower-layer routines.

- **Internal Behavior / Modes:** Trivial constant-return stub returning `true`.
- **Callers (2 across corpus):** `dbgeng!DebugClient::Request`, `imagehlp!SymGetParentWindow`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetParentWindow(HWND* pHwnd)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pHwnd` | `HWND*` | `out` | `8/4B` | Pointer (`HWND*`) to caller-supplied storage receiving hwnd on output. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetParentWindow(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetScope`

**Kind:** `Function` | **Ordinal:** `1259` | **RVA:** `0x167A20` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetscope)

Retrieves the scope for the specified index. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `index`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~19 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!SymGetScopeW`, `dbghelp!siw2si`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetScope(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `index` | `std::uint32_t` | `in` | `4/4B` | A unique value for the symbol. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure. The Scope member contains the scope. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_NOT_SUPPORTED`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetScope(nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetScopeW`

**Kind:** `Function` | **Ordinal:** `1260` | **RVA:** `0x167AC0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetscopew)

Retrieves the scope for the specified index. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `index`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!diaGetParent`, `dbghelp!GetSymFromAddr`, `dbghelp!siw2siw`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymGetScope`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetScopeW(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `index` | `std::uint32_t` | `in` | `4/4B` | A unique value for the symbol. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure. The Scope member contains the scope. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_NOT_SUPPORTED`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetScopeW(nullptr, 0ULL, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSearchPath`

**Kind:** `Function` | **Ordinal:** `1261` | **RVA:** `0x2FAA0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsearchpath)

Retrieves the symbol search path for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `searchPath`, `searchPathLength`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!pMemAlloc`, `ntdll!RtlSetLastWin32Error`, `dbghelp!SymGetSearchPathW`, `dbghelp!wcs2ansi`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymGetSearchPath`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSearchPath(HANDLE hProcess, char* searchPath, std::uint32_t searchPathLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `searchPath` | `char*` | `out` | `8/4B` | A pointer to the buffer that receives the symbol search path. |
| 2 | `searchPathLength` | `std::uint32_t` | `in` | `4/4B` | The size of the SearchPath buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char searchPathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSearchPath(nullptr, searchPathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSearchPathW`

**Kind:** `Function` | **Ordinal:** `1262` | **RVA:** `0x167BF0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsearchpathw)

Retrieves the symbol search path for the specified process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `searchPath`, `searchPathLength`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!wcscat_s_ex`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymGetSearchPath`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSearchPathW(HANDLE hProcess, wchar_t* searchPath, std::uint32_t searchPathLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `searchPath` | `wchar_t*` | `out` | `8/4B` | A pointer to the buffer that receives the symbol search path. |
| 2 | `searchPathLength` | `std::uint32_t` | `in` | `4/4B` | The size of the SearchPath buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t searchPathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSearchPathW(nullptr, searchPathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFile`

**Kind:** `Function` | **Ordinal:** `1263` | **RVA:** `0x167C60` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefile)

Retrieves the specified source file from the source server. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `base`, `params`, `fileSpec` (+2 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetSourceFileTokenByTokenName`, `dbghelp!SymGetSourceFileFromTokenByTokenName`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFile(HANDLE hProcess, std::uint64_t base, const char* params, const char* fileSpec, char* filePath, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `params` | `const char*` | `in, opt` | `8/4B` | This parameter is unused. |
| 3 | `fileSpec` | `const char*` | `in` | `8/4B` | The name of the source file. |
| 4 | `filePath` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path of the source file. |
| 5 | `size` | `std::uint32_t` | `in` | `4/4B` | The size of the FilePath buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFile(nullptr, 0ULL, "", "", filePathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileChecksum`

**Kind:** `Function` | **Ordinal:** `1264` | **RVA:** `0x167D10` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefilechecksum)

Retrieves the specified source file checksum from the source server.

- **Internal Behavior / Modes:** Straight-line execution (~26 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymGetSourceFileChecksumW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileChecksum(HANDLE hProcess, std::uint64_t base, const char* fileSpec, std::uint32_t* pCheckSumType, std::uint8_t* pChecksum, std::uint32_t checksumSize, std::uint32_t* pActualBytesWritten)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `fileSpec` | `const char*` | `in` | `8/4B` | The name of the source file. |
| 3 | `pCheckSumType` | `std::uint32_t*` | `out` | `8/4B` | On success, points to the checksum type. |
| 4 | `pChecksum` | `std::uint8_t*` | `out` | `8/4B` | pointer to a buffer that receives the checksum. If NULL , then when the call returns pActualBytesWritten returns the number of bytes required. |
| 5 | `checksumSize` | `std::uint32_t` | `in` | `4/4B` | The size of the pChecksum buffer, in bytes. |
| 6 | `pActualBytesWritten` | `std::uint32_t*` | `out` | `8/4B` | Pointer to the actual bytes written in the buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pCheckSumTypeVal{};
std::uint32_t pActualBytesWrittenVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileChecksum(nullptr, 0ULL, "", &pCheckSumTypeVal, nullptr, 0U, &pActualBytesWrittenVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileChecksumW`

**Kind:** `Function` | **Ordinal:** `1265` | **RVA:** `0x167DA0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefilechecksumw)

Retrieves the specified source file checksum from the source server.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!diaSymGetSourceFileChecksum`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!DebugClient::GetSourceFileInformationWide`, `dbghelp!SymGetSourceFileChecksum`, `imagehlp!SymGetSourceFileChecksumW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileChecksumW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, std::uint32_t* pCheckSumType, std::uint8_t* pChecksum, std::uint32_t checksumSize, std::uint32_t* pActualBytesWritten)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `fileSpec` | `const wchar_t*` | `in` | `8/4B` | The name of the source file. |
| 3 | `pCheckSumType` | `std::uint32_t*` | `out` | `8/4B` | On success, points to the checksum type. |
| 4 | `pChecksum` | `std::uint8_t*` | `out` | `8/4B` | pointer to a buffer that receives the checksum. If NULL , then when the call returns pActualBytesWritten returns the number of bytes required. |
| 5 | `checksumSize` | `std::uint32_t` | `in` | `4/4B` | The size of the pChecksum buffer, in bytes. |
| 6 | `pActualBytesWritten` | `std::uint32_t*` | `out` | `8/4B` | Pointer to the actual bytes written in the buffer. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_MOD_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pCheckSumTypeVal{};
std::uint32_t pActualBytesWrittenVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileChecksumW(nullptr, 0ULL, L"", &pCheckSumTypeVal, nullptr, 0U, &pActualBytesWrittenVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileFromToken`

**Kind:** `Function` | **Ordinal:** `1266` | **RVA:** `0x167ED0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefilefromtoken)

Retrieves the source file associated with the specified token from the source server.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetSourceFileFromTokenByTokenName`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileFromToken(HANDLE hProcess, void* token, const char* params, char* filePath, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `token` | `void*` | `in` | `8/4B` | A pointer to the token. |
| 2 | `params` | `const char*` | `in, opt` | `8/4B` | This parameter is unused. |
| 3 | `filePath` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path of the source file. |
| 4 | `size` | `std::uint32_t` | `in` | `4/4B` | The size of the FilePath buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileFromToken(nullptr, nullptr, "", filePathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileFromTokenByTokenName`

**Kind:** `Function` | **Ordinal:** `1267` | **RVA:** `0x167F00` | **CC:** `stdcall` | **x86 stack:** `24B`

Retrieves source file from token by token name within the DbgHelp symbol engine; delegates to `dbghelp!AnsiToUnicode`, `dbghelp!pMemAlloc`, `dbghelp!SymGetSourceFileFromTokenByTokenNameW`, `dbghelp!wcs2ansi`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!pMemAlloc`, `dbghelp!SymGetSourceFileFromTokenByTokenNameW`, `dbghelp!wcs2ansi`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbghelp!SymGetSourceFile`, `dbghelp!SymGetSourceFileFromToken`, `imagehlp!SymGetSourceFileFromTokenByTokenName`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileFromTokenByTokenName(HANDLE hProcess, void* token, const char* tokenName, const char* params, char* filePath, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `token` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing token storage. |
| 2 | `tokenName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying token name. |
| 3 | `params` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying params. |
| 4 | `filePath` | `char*` | `in, opt` | `8/4B` | Pointer to a writable narrow character buffer for file path. |
| 5 | `size` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of size. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileFromTokenByTokenName(nullptr, nullptr, "", "", filePathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileFromTokenByTokenNameW`

**Kind:** `Function` | **Ordinal:** `1268` | **RVA:** `0x167FD0` | **CC:** `stdcall` | **x86 stack:** `24B`

Retrieves source file from token by token name w within the DbgHelp symbol engine (UTF-16 wide-character variant); delegates to `dbghelp!FindProcessEntry`, `dbghelp!srcsrvExecToken`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`, `dbghelp!srcsrvExecToken`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `dbgeng!FindSrcFileOnServer`, `dbghelp!SymGetSourceFileFromTokenByTokenName`, `dbghelp!SymGetSourceFileFromTokenW`, `dbghelp!SymGetSourceFileW`, `imagehlp!SymGetSourceFileFromTokenByTokenNameW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileFromTokenByTokenNameW(HANDLE hProcess, void* token, const wchar_t* tokenName, const wchar_t* params, wchar_t* filePath, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `token` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing token storage. |
| 2 | `tokenName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying token name. |
| 3 | `params` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying params. |
| 4 | `filePath` | `wchar_t*` | `in, opt` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for file path. |
| 5 | `size` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of size. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileFromTokenByTokenNameW(nullptr, nullptr, L"", L"", filePathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileFromTokenW`

**Kind:** `Function` | **Ordinal:** `1269` | **RVA:** `0x168060` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefilefromtokenw)

Retrieves the source file associated with the specified token from the source server.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetSourceFileFromTokenByTokenNameW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymGetSourceFileFromTokenW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileFromTokenW(HANDLE hProcess, void* token, const wchar_t* params, wchar_t* filePath, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `token` | `void*` | `in` | `8/4B` | A pointer to the token. |
| 2 | `params` | `const wchar_t*` | `in, opt` | `8/4B` | This parameter is unused. |
| 3 | `filePath` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path of the source file. |
| 4 | `size` | `std::uint32_t` | `in` | `4/4B` | The size of the FilePath buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileFromTokenW(nullptr, nullptr, L"", filePathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileToken`

**Kind:** `Function` | **Ordinal:** `1270` | **RVA:** `0x168090` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefiletoken)

Retrieves token for the specified source file from the source server.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetSourceFileTokenByTokenName`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileToken(HANDLE hProcess, std::uint64_t base, const char* fileSpec, void** token, std::uint32_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `fileSpec` | `const char*` | `in` | `8/4B` | The name of the source file. |
| 3 | `token` | `void**` | `out` | `8/4B` | A pointer to a buffer that receives the token. |
| 4 | `size` | `std::uint32_t*` | `out` | `8/4B` | The size of the Token buffer, in bytes. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* tokenOut = nullptr;
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileToken(nullptr, 0ULL, "", &tokenOut, &sizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileTokenByTokenName`

**Kind:** `Function` | **Ordinal:** `1271` | **RVA:** `0x1680D0` | **CC:** `stdcall` | **x86 stack:** `32B`

Retrieves source file token by token name within the DbgHelp symbol engine; delegates to `dbghelp!AnsiToUnicode`, `dbghelp!SymGetSourceFileTokenByTokenNameW`, `dbghelp!FreeIt`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`.

- **Internal Behavior / Modes:** Straight-line execution (~25 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymGetSourceFileTokenByTokenNameW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbghelp!SymGetSourceFile`, `dbghelp!SymGetSourceFileToken`, `imagehlp!SymGetSourceFileTokenByTokenName`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileTokenByTokenName(HANDLE hProcess, std::uint64_t base, const char* fileSpec, const char* tokenName, const char* tokenParameters, void** token, std::uint32_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base. |
| 2 | `fileSpec` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying file spec. |
| 3 | `tokenName` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying token name. |
| 4 | `tokenParameters` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying token parameters. |
| 5 | `token` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned token. |
| 6 | `size` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing size storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* tokenOut = nullptr;
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileTokenByTokenName(nullptr, 0ULL, "", "", "", &tokenOut, &sizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileTokenByTokenNameW`

**Kind:** `Function` | **Ordinal:** `1272` | **RVA:** `0x168190` | **CC:** `stdcall` | **x86 stack:** `32B`

Retrieves source file token by token name w within the DbgHelp symbol engine (UTF-16 wide-character variant); delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!srcsrvGetToken`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!srcsrvGetToken`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (6 across corpus):** `dbgeng!FindSrcFileOnServer`, `dbgeng!DebugClient::GetSourceFileInformationWide`, `dbghelp!SymGetSourceFileTokenByTokenName`, `dbghelp!SymGetSourceFileTokenW`, `dbghelp!SymGetSourceFileW`, `imagehlp!SymGetSourceFileTokenByTokenNameW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileTokenByTokenNameW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, const wchar_t* tokenName, const wchar_t* tokenParameters, void** token, std::uint32_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying base. |
| 2 | `fileSpec` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying file spec. |
| 3 | `tokenName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying token name. |
| 4 | `tokenParameters` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying token parameters. |
| 5 | `token` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned token. |
| 6 | `size` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing size storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* tokenOut = nullptr;
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileTokenByTokenNameW(nullptr, 0ULL, L"", L"", L"", &tokenOut, &sizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileTokenW`

**Kind:** `Function` | **Ordinal:** `1273` | **RVA:** `0x168270` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefiletokenw)

Retrieves token for the specified source file from the source server.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymGetSourceFileTokenByTokenNameW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!OutputLineAddr`, `imagehlp!SymGetSourceFileTokenW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileTokenW(HANDLE hProcess, std::uint64_t base, const wchar_t* fileSpec, void** token, std::uint32_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `fileSpec` | `const wchar_t*` | `in` | `8/4B` | The name of the source file. |
| 3 | `token` | `void**` | `out` | `8/4B` | A pointer to a buffer that receives the token. |
| 4 | `size` | `std::uint32_t*` | `out` | `8/4B` | The size of the Token buffer, in bytes. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
void* tokenOut = nullptr;
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileTokenW(nullptr, 0ULL, L"", &tokenOut, &sizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceFileW`

**Kind:** `Function` | **Ordinal:** `1274` | **RVA:** `0x1682B0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcefilew)

Retrieves the specified source file from the source server. In `dbghelp.dll`, it accepts 6 parameter(s) (`hProcess`, `base`, `params`, `fileSpec` (+2 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymGetSourceFileTokenByTokenNameW`, `dbghelp!SymGetSourceFileFromTokenByTokenNameW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceFileW(HANDLE hProcess, std::uint64_t base, const wchar_t* params, const wchar_t* fileSpec, wchar_t* filePath, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `base` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `params` | `const wchar_t*` | `in, opt` | `8/4B` | This parameter is unused. |
| 3 | `fileSpec` | `const wchar_t*` | `in` | `8/4B` | The name of the source file. |
| 4 | `filePath` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path of the source file. |
| 5 | `size` | `std::uint32_t` | `in` | `4/4B` | The size of the FilePath buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t filePathBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceFileW(nullptr, 0ULL, L"", L"", filePathBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceVarFromToken`

**Kind:** `Function` | **Ordinal:** `1275` | **RVA:** `0x168360` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcevarfromtoken)

Retrieves the value associated with the specified variable name from the Source Server token.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!pMemAlloc`, `ntdll!RtlSetLastWin32Error`, `dbghelp!AnsiToUnicode`, `dbghelp!SymGetSourceVarFromTokenW`, `dbghelp!wcs2ansi`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceVarFromToken(HANDLE hProcess, void* token, const char* params, const char* varName, char* value, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `token` | `void*` | `in` | `8/4B` | A pointer to the token. |
| 2 | `params` | `const char*` | `in, opt` | `8/4B` | This parameter is unused. |
| 3 | `varName` | `const char*` | `in` | `8/4B` | The name of the variable token whose value you want to retrieve. |
| 4 | `value` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the value associated with the variable token specified in the VarName parameter. |
| 5 | `size` | `std::uint32_t` | `in` | `4/4B` | The size of the Value buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char valueBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceVarFromToken(nullptr, nullptr, "", "", valueBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSourceVarFromTokenW`

**Kind:** `Function` | **Ordinal:** `1276` | **RVA:** `0x168430` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsourcevarfromtokenw)

Retrieves the value associated with the specified variable name from the Source Server token.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!srcsrvResolveTokenVar`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `dbgeng!GetSourceCommandFromToken`, `dbgeng!OutputLineAddr`, `dbgeng!ResolveTokenVar`, `dbghelp!SymGetSourceVarFromToken`, `imagehlp!SymGetSourceVarFromTokenW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSourceVarFromTokenW(HANDLE hProcess, void* token, const wchar_t* params, const wchar_t* varName, wchar_t* value, std::uint32_t size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `token` | `void*` | `in` | `8/4B` | A pointer to the token. |
| 2 | `params` | `const wchar_t*` | `in, opt` | `8/4B` | This parameter is unused. |
| 3 | `varName` | `const wchar_t*` | `in` | `8/4B` | The name of the variable token whose value you want to retrieve. |
| 4 | `value` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the value associated with the variable token specified in the VarName parameter. |
| 5 | `size` | `std::uint32_t` | `in` | `4/4B` | The size of the Value buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t valueBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSourceVarFromTokenW(nullptr, nullptr, L"", L"", valueBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymFromAddr`

**Kind:** `Function` | **Ordinal:** `1277` | **RVA:** `0x2F4E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymfromaddr)

Locates the symbol for the specified address. Note This function is provided only for compatibility. Applications should use SymFromAddr .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SympGetSymFromAddr`, `dbghelp!siw2lsym`
- **Callers (2 across corpus):** `appverifui!ResolveSymbolForAddress`, `imagehlp!SymGetSymFromAddr64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymFromAddr(HANDLE hProcess, std::uint32_t dwAddr, std::uint32_t* pdwDisplacement, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `dwAddr` | `std::uint32_t` | `in` | `4/4B` | The address for which a symbol is to be located. The address does not have to be on a symbol boundary. |
| 2 | `pdwDisplacement` | `std::uint32_t*` | `out, opt` | `8/4B` | The displacement from the beginning of the symbol, or zero. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint32_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymFromAddr(nullptr, 0U, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymFromAddr64`

**Kind:** `Function` | **Ordinal:** `1278` | **RVA:** `0x2F4E0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymfromaddr64)

Locates the symbol for the specified address. Note This function is provided only for compatibility. Applications should use SymFromAddr .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SympGetSymFromAddr`, `dbghelp!siw2lsym`
- **Callers (2 across corpus):** `appverifui!ResolveSymbolForAddress`, `imagehlp!SymGetSymFromAddr64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymFromAddr64(HANDLE hProcess, std::uint64_t qwAddr, std::uint64_t* pdwDisplacement, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `qwAddr` | `std::uint64_t` | `in` | `8/8B` | The address for which a symbol is to be located. The address does not have to be on a symbol boundary. |
| 2 | `pdwDisplacement` | `std::uint64_t*` | `out, opt` | `8/4B` | The displacement from the beginning of the symbol, or zero. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
std::uint64_t pdwDisplacementVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymFromAddr64(nullptr, 0ULL, &pdwDisplacementVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymFromName`

**Kind:** `Function` | **Ordinal:** `1279` | **RVA:** `0x1684E0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymfromname)

Locates a symbol for the specified name. Note This function is provided only for compatibility. Applications should use SymFromName .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!GetSymFromName`, `dbghelp!FreeIt`, `dbghelp!siw2lsym`
- **Callers (1 across corpus):** `imagehlp!SymGetSymFromName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymFromName(HANDLE hProcess, const char* name, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `name` | `const char*` | `in` | `8/4B` | The symbol name for which a symbol is to be located. |
| 2 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymFromName(nullptr, "", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymFromName64`

**Kind:** `Function` | **Ordinal:** `1280` | **RVA:** `0x1684E0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymfromname64)

Locates a symbol for the specified name. Note This function is provided only for compatibility. Applications should use SymFromName .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!GetSymFromName`, `dbghelp!FreeIt`, `dbghelp!siw2lsym`
- **Callers (1 across corpus):** `imagehlp!SymGetSymFromName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymFromName64(HANDLE hProcess, const char* name, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `name` | `const char*` | `in` | `8/4B` | The symbol name for which a symbol is to be located. |
| 2 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymFromName64(nullptr, "", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymNext`

**Kind:** `Function` | **Ordinal:** `1281` | **RVA:** `0x168550` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymnext)

Retrieves the symbol information for the next symbol. Note This function is provided only for compatibility. Applications should use SymNext .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!lsymGetSymNextPrev`
- **Callers (1 across corpus):** `imagehlp!SymGetSymNext64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymNext(HANDLE hProcess, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymNext(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymNext64`

**Kind:** `Function` | **Ordinal:** `1282` | **RVA:** `0x168550` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymnext64)

Retrieves the symbol information for the next symbol. Note This function is provided only for compatibility. Applications should use SymNext .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!lsymGetSymNextPrev`
- **Callers (1 across corpus):** `imagehlp!SymGetSymNext64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymNext64(HANDLE hProcess, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymNext64(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymPrev`

**Kind:** `Function` | **Ordinal:** `1283` | **RVA:** `0x168570` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymprev)

Retrieves the symbol information for the previous symbol. Note This function is provided only for compatibility. Applications should use SymPrev .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!lsymGetSymNextPrev`
- **Callers (1 across corpus):** `imagehlp!SymGetSymPrev64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymPrev(HANDLE hProcess, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymPrev(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymPrev64`

**Kind:** `Function` | **Ordinal:** `1284` | **RVA:** `0x168570` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymprev64)

Retrieves the symbol information for the previous symbol. Note This function is provided only for compatibility. Applications should use SymPrev .

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!lsymGetSymNextPrev`
- **Callers (1 across corpus):** `imagehlp!SymGetSymPrev64`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymPrev64(HANDLE hProcess, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymPrev64(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymbolFile`

**Kind:** `Function` | **Ordinal:** `1285` | **RVA:** `0x16EEC0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymbolfile)

Locates a symbol file in the specified symbol path. In `dbghelp.dll`, it accepts 8 parameter(s) (`hProcess`, `symPath`, `imageFile`, `type` (+4 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!pMemAlloc`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FreeIt`, `dbghelp!AnsiToUnicode`, `dbghelp!SymGetSymbolFileW`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymGetSymbolFile`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymbolFile(HANDLE hProcess, const char* symPath, const char* imageFile, std::uint32_t type, char* symbolFile, std::size_t cSymbolFile, char* dbgFile, std::size_t cDbgFile)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in, opt` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. If this handle is 0, SymPath cannot be NULL . Use this option to load a symbol file without calling SymInitialize or SymCleanup . |
| 1 | `symPath` | `const char*` | `in, opt` | `8/4B` | The symbol path. If this parameter is NULL or an empty string, the function uses the symbol path set using the SymInitialize or SymSetSearchPath function. |
| 2 | `imageFile` | `const char*` | `in` | `8/4B` | The name of the image file. |
| 3 | `type` | `std::uint32_t` | `in` | `4/4B` | The type of symbol file. This parameter can be one of the following values. |
| 4 | `symbolFile` | `char*` | `out` | `8/4B` | A pointer to a null-terminated string that receives the name of the symbol file. |
| 5 | `cSymbolFile` | `std::size_t` | `in` | `8/4B` | The size of the SymbolFile buffer, in characters. |
| 6 | `dbgFile` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path to the symbol file. This buffer must be at least MAX_PATH characters. |
| 7 | `cDbgFile` | `std::size_t` | `in` | `8/4B` | The size of the DbgFile buffer, in characters. |

- **Returns:** If the server locates a valid symbol file, it returns TRUE ; otherwise, it returns FALSE and GetLastError returns a value that indicates why the symbol file was not returned.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `INVALID_HANDLE_VALUE`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char symbolFileBuf[64]{};
char dbgFileBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymbolFile(nullptr, "", "", 0U, symbolFileBuf, 0ULL, dbgFileBuf, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetSymbolFileW`

**Kind:** `Function` | **Ordinal:** `1286` | **RVA:** `0x16EFF0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgetsymbolfilew)

Locates a symbol file in the specified symbol path. In `dbghelp.dll`, it accepts 8 parameter(s) (`hProcess`, `symPath`, `imageFile`, `type` (+4 more)); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!FindProcessEntry`, `dbghelp!SymbolFileName`, `dbghelp!wcscpy_s_ex`, `dbghelp!ReadImageIndexInfo`, `dbghelp!SymFindFileInPathW`, `kernelbase!CreateFileW`, `dbghelp!GetImageDebugInfo`, `kernelbase!CloseHandle`, `dbghelp!ValidGuid`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`, `NtAlertThreadByThreadIdEx`
- **Callers (2 across corpus):** `dbghelp!SymGetSymbolFile`, `imagehlp!SymGetSymbolFileW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetSymbolFileW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* imageFile, std::uint32_t type, wchar_t* symbolFile, std::size_t cSymbolFile, wchar_t* dbgFile, std::size_t cDbgFile)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in, opt` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. If this handle is 0, SymPath cannot be NULL . Use this option to load a symbol file without calling SymInitialize or SymCleanup . |
| 1 | `symPath` | `const wchar_t*` | `in, opt` | `8/4B` | The symbol path. If this parameter is NULL or an empty string, the function uses the symbol path set using the SymInitialize or SymSetSearchPath function. |
| 2 | `imageFile` | `const wchar_t*` | `in` | `8/4B` | The name of the image file. |
| 3 | `type` | `std::uint32_t` | `in` | `4/4B` | The type of symbol file. This parameter can be one of the following values. |
| 4 | `symbolFile` | `wchar_t*` | `out` | `8/4B` | A pointer to a null-terminated string that receives the name of the symbol file. |
| 5 | `cSymbolFile` | `std::size_t` | `in` | `8/4B` | The size of the SymbolFile buffer, in characters. |
| 6 | `dbgFile` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the fully qualified path to the symbol file. This buffer must be at least MAX_PATH characters. |
| 7 | `cDbgFile` | `std::size_t` | `in` | `8/4B` | The size of the DbgFile buffer, in characters. |

- **Returns:** If the server locates a valid symbol file, it returns TRUE ; otherwise, it returns FALSE and GetLastError returns a value that indicates why the symbol file was not returned.
- **Possible Error / Status Codes:** `INVALID_HANDLE_VALUE`, `ERROR_INVALID_HANDLE`, `ERROR_STACK_BUFFER_OVERRUN`, `ERROR_INVALID_PARAMETER`, `ERROR_CALL_NOT_IMPLEMENTED`, `ERROR_NOT_OWNER`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t symbolFileBuf[64]{};
wchar_t dbgFileBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetSymbolFileW(nullptr, L"", L"", 0U, symbolFileBuf, 0ULL, dbgFileBuf, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetTypeFromName`

**Kind:** `Function` | **Ordinal:** `1287` | **RVA:** `0x168580` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgettypefromname)

Retrieves a type index for the specified type name. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `name`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~23 decompiled lines.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!CvtAnsi2Wcs`, `dbghelp!SymGetTypeFromNameW`, `dbghelp!siw2si`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymGetTypeFromName`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetTypeFromName(HANDLE hProcess, std::uint64_t baseOfDll, const char* name, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `name` | `const char*` | `in` | `8/4B` | The name of the type. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure. The TypeIndex member contains the type index. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetTypeFromName(nullptr, 0ULL, "", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetTypeFromNameW`

**Kind:** `Function` | **Ordinal:** `1288` | **RVA:** `0x168650` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgettypefromnamew)

Retrieves a type index for the specified type name. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `baseOfDll`, `name`, `symbol`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForDLLBase`, `ucrtbase!wcschr`, `dbghelp!pMemAlloc`, `ucrtbase!memmove`, `dbghelp!FindModule`, `dbghelp!FreeIt`, `dbghelp!LoadSymbols`, `dbghelp!diaGetTiForUDT`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `dbgeng!CppEvalExpression::CollectTemplateName`, `dbgeng!Microsoft::Debuggers::CompressedPages::InternalSymGe`, `dbghelp!SymGetTypeFromName`, `imagehlp!SymGetTypeFromNameW`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetTypeFromNameW(HANDLE hProcess, std::uint64_t baseOfDll, const wchar_t* name, void* symbol)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `name` | `const wchar_t*` | `in` | `8/4B` | The name of the type. |
| 3 | `symbol` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure. The TypeIndex member contains the type index. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetTypeFromNameW(nullptr, 0ULL, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetTypeInfo`

**Kind:** `Function` | **Ordinal:** `1289` | **RVA:** `0x168790` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgettypeinfo)

Retrieves type information for the specified type index. For larger queries, use the SymGetTypeInfoEx function.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!diaGetSymbolInfo`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (45 across corpus):** `dbgeng!ImageInfo::AddTypeChildren`, `dbgeng!CallInfo::CheckVarArg`, `dbgeng!TypedData::ConvertToMember`, `dbgeng!EnumSymInfoToTypedData`, `dbgeng!TypedData::EstimateChildrenCounts`, `dbgeng!TypedData::FindBaseType`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetTypeInfo(HANDLE hProcess, std::uint64_t modBase, std::uint32_t typeId, std::uint32_t getType, void* pInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `modBase` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `typeId` | `std::uint32_t` | `in` | `4/4B` | The type index. (A number of functions return a type index in the TypeIndex member of the SYMBOL_INFO structure.) |
| 3 | `getType` | `std::uint32_t` | `in` | `4/4B` | The information type. This parameter can be one of more of the values from the IMAGEHLP_SYMBOL_TYPE_INFO enumeration type. |
| 4 | `pInfo` | `void*` | `out` | `8/4B` | The data. The format of the data depends on the value of the GetType parameter. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetTypeInfo(nullptr, 0ULL, 0U, 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetTypeInfoEx`

**Kind:** `Function` | **Ordinal:** `1290` | **RVA:** `0x1687D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symgettypeinfoex)

Retrieves multiple pieces of type information. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `modBase`, `params`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!diaGetTypeInfoEx`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!ImageInfo::AddTypeChildren`, `dbgeng!TypedData::SetToSymUdtMember`, `imagehlp!SymGetTypeInfoEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetTypeInfoEx(HANDLE hProcess, std::uint64_t modBase, void* params)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `modBase` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `params` | `void*` | `inout` | `8/4B` | A pointer to an IMAGEHLP_GET_TYPE_INFO_PARAMS structure that specifies input and output information for the query. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetTypeInfoEx(nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymGetUnwindInfo`

**Kind:** `Function` | **Ordinal:** `1291` | **RVA:** `0x168800` | **CC:** `stdcall` | **x86 stack:** `20B`

Retrieves unwind info within the DbgHelp symbol engine; delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `ucrtbase!memset`, `dbghelp!DbsStackUnwinder::New`, `dbghelp!PSGSI1::EnumPubsByAddr::release`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!Arm64MachineInfo::OutputFunctionEntry`, `dbgeng!ArmMachineInfo::OutputFunctionEntry`, `dbgeng!DebugClient::Request`
- **Signature:** `std::int32_t CBNT_WINAPI SymGetUnwindInfo(HANDLE hProcess, std::uint64_t address, void* buffer, std::uint32_t* size)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target process. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying address. |
| 2 | `buffer` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing buffer storage. |
| 3 | `size` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing size storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t sizeVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymGetUnwindInfo(nullptr, 0ULL, nullptr, &sizeVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymInitialize`

**Kind:** `Function` | **Ordinal:** `1292` | **RVA:** `0x9C30` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-syminitialize)

Initializes the symbol handler for a process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `userSearchPath`, `fInvadeProcess`); transitions via `NtAlertThreadByThreadIdEx`, `NtContinueEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~13 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymInitializeW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (6 across corpus):** `appverifui!ProcessBinaryFile`, `dbgeng!Microsoft::WRL::Details::MakeAndInitialize<...>`, `dbghelp!TrySymInit`, `faultrep!UtilGetStackTrace`, `imagehlp!SymInitialize`, `wudfplatform!CPlatformStackTracker::InnerLoadSymbols`
- **Signature:** `std::int32_t CBNT_WINAPI SymInitialize(HANDLE hProcess, const char* userSearchPath, std::int32_t fInvadeProcess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle that identifies the caller. This value should be unique and nonzero, but need not be a process handle. |
| 1 | `userSearchPath` | `const char*` | `in, opt` | `8/4B` | The path, or series of paths separated by a semicolon (;), that is used to search for symbol files. |
| 2 | `fInvadeProcess` | `std::int32_t` | `in` | `4/4B` | If this value is TRUE , enumerates the loaded modules for the process and effectively calls the SymLoadModule64 function for each module. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NOT_ENOUGH_MEMORY`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_UNSUCCESSFUL`, `STATUS_VARIABLE_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_INFO_CLASS`, `STATUS_DATATYPE_MISALIGNMENT`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymInitialize(nullptr, "", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymInitializeW`

**Kind:** `Function` | **Ordinal:** `1293` | **RVA:** `0x9E80` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-syminitializew)

Initializes the symbol handler for a process. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `userSearchPath`, `fInvadeProcess`); transitions via `NtAlertThreadByThreadIdEx`, `NtContinueEx`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!GetSystemTimeAsFileTime`, `rpcrt4!UuidCreate`, `dbghelp!DbgTelemetryInitializeForSession`, `kernelbase!GetEnvironmentVariableW`, `ucrtbase!_o__wcslwr`, `dbghelp!FindProcessEntry`, `dbghelp!pMemAlloc`, `ucrtbase!memset`, `dbghelp!GetPID`, `dbghelp!SymSetSearchPathW`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (9 across corpus):** `appxdeploymentclient!Common::Deployment::DebugCallStack::GetStackAsString`, `appxdeploymentserver!sub_18024C608`, `dbgeng!ProcessInfo::ProcessInfo`, `dbgeng!FindSrcFileOnServer`, `dbgeng!Debugger::TargetComposition::Utility::Symbols::Symbo`, `dbgeng!GetTargetSymbolNameAddress`
- **Signature:** `std::int32_t CBNT_WINAPI SymInitializeW(HANDLE hProcess, const wchar_t* userSearchPath, std::int32_t fInvadeProcess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle that identifies the caller. This value should be unique and nonzero, but need not be a process handle. |
| 1 | `userSearchPath` | `const wchar_t*` | `in, opt` | `8/4B` | The path, or series of paths separated by a semicolon (;), that is used to search for symbol files. |
| 2 | `fInvadeProcess` | `std::int32_t` | `in` | `4/4B` | If this value is TRUE , enumerates the loaded modules for the process and effectively calls the SymLoadModule64 function for each module. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `ERROR_NOT_ENOUGH_MEMORY`, `RPC_S_OK`, `RPC_S_UUID_LOCAL_ONLY`, `RPC_S_UUID_NO_ADDRESS`, `ERROR_OUTOFMEMORY`, `ERROR_SUCCESS`, `ERROR_ENVVAR_NOT_FOUND`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_GEN_FAILURE`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_UNSUCCESSFUL`, `STATUS_VARIABLE_NOT_FOUND`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_INFO_CLASS`, `STATUS_DATATYPE_MISALIGNMENT`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymInitializeW(nullptr, L"", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymLoadModule`

**Kind:** `Function` | **Ordinal:** `1294` | **RVA:** `0x9C90` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symloadmodule)

Loads the symbol table. This function has been superseded by the SymLoadModuleEx function.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymLoadModuleEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `appverifui!ProcessModuleLoadEntry`, `dbgeng!DotCopySym`, `dbgeng!ParseLoadModules`, `imagehlp!SymLoadModule64`, `wudfplatform!CPlatformStackTracker::LoadModule`
- **Signature:** `std::uint32_t CBNT_WINAPI SymLoadModule(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint32_t baseOfDll, std::uint32_t sizeOfDll)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `hFile` | `HANDLE` | `in, opt` | `8/4B` | A handle to the file for the executable image. This argument is used mostly by debuggers, where the debugger passes the file handle obtained from a debugging event. A value of NULL indicates that hFile is not used. |
| 2 | `imageName` | `const char*` | `in, opt` | `8/4B` | The name of the executable image. This name can contain a partial path, a full path, or no path at all. If the file cannot be located by the name provided, the symbol search path is used. |
| 3 | `moduleName` | `const char*` | `in, opt` | `8/4B` | A shortcut name for the module. If the pointer value is NULL , the library creates a name using the base name of the symbol file. |
| 4 | `baseOfDll` | `std::uint32_t` | `in` | `4/4B` | The load address of the module. If the value is zero, the library obtains the load address from the symbol file. |
| 5 | `sizeOfDll` | `std::uint32_t` | `in` | `4/4B` | The size of the module, in bytes. If the value is zero, the library obtains the size from the symbol file. |

- **Returns:** If the function succeeds, the return value is the base address of the loaded module. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError . If the module is already loaded, the return value is zero and GetLastError returns ERROR_SUCCESS .
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymLoadModule(nullptr, nullptr, "", "", 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymLoadModule64`

**Kind:** `Function` | **Ordinal:** `1295` | **RVA:** `0x9C90` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symloadmodule64)

Loads the symbol table. This function has been superseded by the SymLoadModuleEx function.

- **Internal Behavior / Modes:** Straight-line execution (~14 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SymLoadModuleEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `appverifui!ProcessModuleLoadEntry`, `dbgeng!DotCopySym`, `dbgeng!ParseLoadModules`, `imagehlp!SymLoadModule64`, `wudfplatform!CPlatformStackTracker::LoadModule`
- **Signature:** `std::uint64_t CBNT_WINAPI SymLoadModule64(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint64_t baseOfDll, std::uint32_t sizeOfDll)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `hFile` | `HANDLE` | `in, opt` | `8/4B` | A handle to the file for the executable image. This argument is used mostly by debuggers, where the debugger passes the file handle obtained from a debugging event. A value of NULL indicates that hFile is not used. |
| 2 | `imageName` | `const char*` | `in, opt` | `8/4B` | The name of the executable image. This name can contain a partial path, a full path, or no path at all. If the file cannot be located by the name provided, the symbol search path is used. |
| 3 | `moduleName` | `const char*` | `in, opt` | `8/4B` | A shortcut name for the module. If the pointer value is NULL , the library creates a name using the base name of the symbol file. |
| 4 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The load address of the module. If the value is zero, the library obtains the load address from the symbol file. |
| 5 | `sizeOfDll` | `std::uint32_t` | `in` | `4/4B` | The size of the module, in bytes. If the value is zero, the library obtains the size from the symbol file. |

- **Returns:** If the function succeeds, the return value is the base address of the loaded module. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError . If the module is already loaded, the return value is zero and GetLastError returns ERROR_SUCCESS .
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymLoadModule64(nullptr, nullptr, "", "", 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymLoadModuleEx`

**Kind:** `Function` | **Ordinal:** `1296` | **RVA:** `0x9CD0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symloadmoduleex)

Loads the symbol table for the specified module. In `dbghelp.dll`, it accepts 8 parameter(s) (`hProcess`, `hFile`, `imageName`, `moduleName` (+4 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::uint64_t`.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!LoadModule`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymLoadModule64`
- **Signature:** `std::uint64_t CBNT_WINAPI SymLoadModuleEx(HANDLE hProcess, HANDLE hFile, const char* imageName, const char* moduleName, std::uint64_t baseOfDll, std::uint32_t dllSize, void* data, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `hFile` | `HANDLE` | `in` | `8/4B` | A handle to the file for the executable image. This argument is used mostly by debuggers, where the debugger passes the file handle obtained from a debugging event. A value of NULL indicates that hFile is not used. |
| 2 | `imageName` | `const char*` | `in` | `8/4B` | The name of the executable image. This name can contain a partial path, a full path, or no path at all. If the file cannot be located by the name provided, the symbol search path is used. |
| 3 | `moduleName` | `const char*` | `in` | `8/4B` | A shortcut name for the module. If the pointer value is NULL , the library creates a name using the base name of the symbol file. |
| 4 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The load address of the module. If the value is zero, the library obtains the load address from the symbol file. |
| 5 | `dllSize` | `std::uint32_t` | `in` | `4/4B` | The size of the module, in bytes. If the value is zero, the library obtains the size from the symbol file. |
| 6 | `data` | `void*` | `in, opt` | `8/4B` | A pointer to a MODLOAD_DATA structure that represents headers other than the standard PE header. This parameter is optional and can be NULL . |
| 7 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be zero or one or more of the following values. If this parameter is zero, the function loads the modules and the symbols for the module. |

- **Returns:** If the function succeeds, the return value is the base address of the loaded module. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError . If the module is already loaded, the return value is zero and GetLastError returns ERROR_SUCCESS.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymLoadModuleEx(nullptr, nullptr, "", "", 0ULL, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymLoadModuleExW`

**Kind:** `Function` | **Ordinal:** `1297` | **RVA:** `0xB230` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symloadmoduleexw)

Loads the symbol table for the specified module. In `dbghelp.dll`, it accepts 8 parameter(s) (`hProcess`, `hFile`, `imageName`, `moduleName` (+4 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::uint64_t`.

- **Internal Behavior / Modes:** Straight-line execution (~15 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!LoadModule`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (12 across corpus):** `appxdeploymentclient!Common::Deployment::DebugCallStack::EnumerateModuleC`, `appxdeploymentserver!EnumLoadedModulesCallback`, `dbgeng!<lambda_1cc75f85e5bd0d63693ee149d793b8e6>::operator(`, `dbgeng!<lambda_1ea89a8e492df86e493f6ea10ef9b42c>::operator(`, `dbgeng!<lambda_279977fe39368b34104a25d8ff1b2250>::operator(`, `dbgeng!<lambda_d11bdd0672fe7e5f757953f3c1d17549>::operator(`
- **Signature:** `std::uint64_t CBNT_WINAPI SymLoadModuleExW(HANDLE hProcess, HANDLE hFile, const wchar_t* imageName, const wchar_t* moduleName, std::uint64_t baseOfDll, std::uint32_t dllSize, void* data, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `hFile` | `HANDLE` | `in` | `8/4B` | A handle to the file for the executable image. This argument is used mostly by debuggers, where the debugger passes the file handle obtained from a debugging event. A value of NULL indicates that hFile is not used. |
| 2 | `imageName` | `const wchar_t*` | `in` | `8/4B` | The name of the executable image. This name can contain a partial path, a full path, or no path at all. If the file cannot be located by the name provided, the symbol search path is used. |
| 3 | `moduleName` | `const wchar_t*` | `in` | `8/4B` | A shortcut name for the module. If the pointer value is NULL , the library creates a name using the base name of the symbol file. |
| 4 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The load address of the module. If the value is zero, the library obtains the load address from the symbol file. |
| 5 | `dllSize` | `std::uint32_t` | `in` | `4/4B` | The size of the module, in bytes. If the value is zero, the library obtains the size from the symbol file. |
| 6 | `data` | `void*` | `in, opt` | `8/4B` | A pointer to a MODLOAD_DATA structure that represents headers other than the standard PE header. This parameter is optional and can be NULL . |
| 7 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter can be zero or one or more of the following values. If this parameter is zero, the function loads the modules and the symbols for the module. |

- **Returns:** If the function succeeds, the return value is the base address of the loaded module. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError . If the module is already loaded, the return value is zero and GetLastError returns ERROR_SUCCESS.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymLoadModuleExW(nullptr, nullptr, L"", L"", 0ULL, 0U, nullptr, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymMatchFileName`

**Kind:** `Function` | **Ordinal:** `1298` | **RVA:** `0x1689D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symmatchfilename)

Compares a string to a file name and path. In `dbghelp.dll`, it accepts 4 parameter(s) (`fileName`, `match`, `fileNameStop`, `matchStop`); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!_o_tolower`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (2 across corpus):** `dbghelp!FindNextSourceEntryForFile`, `imagehlp!SymMatchFileName`
- **Signature:** `std::int32_t CBNT_WINAPI SymMatchFileName(const char* fileName, const char* match, char** fileNameStop, char** matchStop)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const char*` | `in` | `8/4B` | The file name to be compared to the Match parameter. |
| 1 | `match` | `const char*` | `in` | `8/4B` | The string to be compared to the FileName parameter. |
| 2 | `fileNameStop` | `void*` | `out, opt` | `8/4B` | A pointer to a string buffer that receives a pointer to the location in FileName where matching stopped. For a complete match, this value can be one character before FileName . This value can also be NULL . |
| 3 | `matchStop` | `void*` | `out, opt` | `8/4B` | A pointer to a string buffer that receives a pointer to the location in Match where matching stopped. For a complete match, this value may be one character before Match . This value may be NULL . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymMatchFileName(const char* fileName, const char* match, char** fileNameStop, char** matchStop);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymMatchFileNameW`

**Kind:** `Function` | **Ordinal:** `1299` | **RVA:** `0x265B0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symmatchfilenamew)

Compares a string to a file name and path. In `dbghelp.dll`, it accepts 4 parameter(s) (`fileName`, `match`, `fileNameStop`, `matchStop`); transitions via `NtAllocateVirtualMemory`, `NtClose`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!_o_towlower`, `ucrtbase!_o_tolower`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (5 across corpus):** `dbgeng!MatchLongestPathComponentSuffix`, `dbgeng!MatchSrcFileName`, `dbghelp!PrintInvalidModuleList`, `dbghelp!ReportSymbolLoadSummary`, `imagehlp!SymMatchFileNameW`
- **Signature:** `std::int32_t CBNT_WINAPI SymMatchFileNameW(const wchar_t* fileName, const wchar_t* match, wchar_t** fileNameStop, wchar_t** matchStop)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `fileName` | `const wchar_t*` | `in` | `8/4B` | The file name to be compared to the Match parameter. |
| 1 | `match` | `const wchar_t*` | `in` | `8/4B` | The string to be compared to the FileName parameter. |
| 2 | `fileNameStop` | `void*` | `out, opt` | `8/4B` | A pointer to a string buffer that receives a pointer to the location in FileName where matching stopped. For a complete match, this value can be one character before FileName . This value can also be NULL . |
| 3 | `matchStop` | `void*` | `out, opt` | `8/4B` | A pointer to a string buffer that receives a pointer to the location in Match where matching stopped. For a complete match, this value may be one character before Match . This value may be NULL . |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `EINVAL`, `ERANGE`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymMatchFileNameW(const wchar_t* fileName, const wchar_t* match, wchar_t** fileNameStop, wchar_t** matchStop);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymMatchString`

**Kind:** `Function` | **Ordinal:** `1300` | **RVA:** `0x168AE0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symmatchstring)

Compares the specified string to the specified wildcard expression. In `dbghelp.dll`, it accepts 3 parameter(s) (`string`, `expression`, `fCase`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!astrcmpre`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!SymMatchStringA`, `imagehlp!SymMatchString`
- **Signature:** `std::int32_t CBNT_WINAPI SymMatchString(const char* string, const char* expression, std::int32_t fCase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `const char*` | `in` | `8/4B` | The string, such as a symbol name, to be compared to the expression parameter. |
| 1 | `expression` | `const char*` | `in` | `8/4B` | The wildcard expression to compare to the string parameter. The wildcard expression supports the inclusion of the * and ? characters. * matches any string and ? matches any single character. |
| 2 | `fCase` | `std::int32_t` | `in` | `4/4B` | A variable that indicates whether or not the comparison is to be case sensitive. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymMatchString("", "", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymMatchStringA`

**Kind:** `Function` | **Ordinal:** `1301` | **RVA:** `0x168B20` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symmatchstring)

Compares the specified string to the specified wildcard expression. In `dbghelp.dll`, it accepts 3 parameter(s) (`string`, `expression`, `fCase`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!astrcmpre`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!SymMatchStringA`, `imagehlp!SymMatchString`
- **Signature:** `std::int32_t CBNT_WINAPI SymMatchStringA(const char* string, const char* expression, std::int32_t fCase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `const char*` | `in` | `8/4B` | The string, such as a symbol name, to be compared to the expression parameter. |
| 1 | `expression` | `const char*` | `in` | `8/4B` | The wildcard expression to compare to the string parameter. The wildcard expression supports the inclusion of the * and ? characters. * matches any string and ? matches any single character. |
| 2 | `fCase` | `std::int32_t` | `in` | `4/4B` | A variable that indicates whether or not the comparison is to be case sensitive. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymMatchStringA("", "", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymMatchStringW`

**Kind:** `Function` | **Ordinal:** `1302` | **RVA:** `0x2F990` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symmatchstringw)

Compares the specified string to the specified wildcard expression. In `dbghelp.dll`, it accepts 3 parameter(s) (`string`, `expression`, `fCase`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!CompareRE`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (28 across corpus):** `dbgeng!CallBreakpointCbForSymbolPattern`, `dbgeng!EnumTypedData::Count`, `dbgeng!DotEvents`, `dbgeng!DotFixImports`, `dbgeng!DotForEach`, `dbgeng!DotHelp`
- **Signature:** `std::int32_t CBNT_WINAPI SymMatchStringW(const wchar_t* string, const wchar_t* expression, std::int32_t fCase)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `string` | `const wchar_t*` | `in` | `8/4B` | The string, such as a symbol name, to be compared to the expression parameter. |
| 1 | `expression` | `const wchar_t*` | `in` | `8/4B` | The wildcard expression to compare to the string parameter. The wildcard expression supports the inclusion of the * and ? characters. * matches any string and ? matches any single character. |
| 2 | `fCase` | `std::int32_t` | `in` | `4/4B` | A variable that indicates whether or not the comparison is to be case sensitive. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymMatchStringW(L"", L"", 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymNext`

**Kind:** `Function` | **Ordinal:** `1303` | **RVA:** `0x168B30` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symnext)

Retrieves symbol information for the next symbol. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `si`); delegates to `ucrtbase!memset`, `dbghelp!si2siw`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!si2siw`, `dbghelp!GetSymNextPrev`, `dbghelp!siw2si`
- **Signature:** `std::int32_t CBNT_WINAPI SymNext(HANDLE hProcess, void* si)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `si` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the current symbol. Upon return, the structure contains information about the next symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymNext(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymNextW`

**Kind:** `Function` | **Ordinal:** `1304` | **RVA:** `0x168BE0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symnextw)

Retrieves symbol information for the next symbol. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `siw`); delegates to `dbghelp!GetSymNextPrev`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!GetSymNextPrev`
- **Callers (3 across corpus):** `dbgeng!GetAdjacentSymOffsets`, `dbgeng!GetNearSymbol`, `dbgeng!ListNearSymbols`
- **Signature:** `std::int32_t CBNT_WINAPI SymNextW(HANDLE hProcess, void* siw)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `siw` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the current symbol. Upon return, the structure contains information about the next symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymNextW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymPrev`

**Kind:** `Function` | **Ordinal:** `1305` | **RVA:** `0x168C00` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symprev)

Retrieves symbol information for the previous symbol. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `si`); delegates to `ucrtbase!memset`, `dbghelp!si2siw`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!si2siw`, `dbghelp!GetSymNextPrev`, `dbghelp!siw2si`
- **Signature:** `std::int32_t CBNT_WINAPI SymPrev(HANDLE hProcess, void* si)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `si` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the current symbol. Upon return, the structure contains information about the previous symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymPrev(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymPrevW`

**Kind:** `Function` | **Ordinal:** `1306` | **RVA:** `0x168CB0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symprevw)

Retrieves symbol information for the previous symbol. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `siw`); delegates to `dbghelp!GetSymNextPrev`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!GetSymNextPrev`
- **Callers (1 across corpus):** `dbgeng!GetNearSymbol`
- **Signature:** `std::int32_t CBNT_WINAPI SymPrevW(HANDLE hProcess, void* siw)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `siw` | `void*` | `inout` | `8/4B` | A pointer to a SYMBOL_INFO structure that provides information about the current symbol. Upon return, the structure contains information about the previous symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymPrevW(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymQueryInlineTrace`

**Kind:** `Function` | **Ordinal:** `1307` | **RVA:** `0x168CC0` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symqueryinlinetrace)

Queries an inline trace. In `dbghelp.dll`, it accepts 7 parameter(s) (`hProcess`, `startAddress`, `startContext`, `startRetAddress` (+3 more)); delegates to `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!diaQueryInlineFrameTrace`, `dbghelp!spew`, `dbghelp!_pwprint`
- **Callers (2 across corpus):** `dbgeng!RawWaitForEvent`, `imagehlp!SymQueryInlineTrace`
- **Signature:** `std::int32_t CBNT_WINAPI SymQueryInlineTrace(HANDLE hProcess, std::uint64_t startAddress, std::uint32_t startContext, std::uint64_t startRetAddress, std::uint64_t curAddress, std::uint32_t* curContext, std::uint32_t* curFrameIndex)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `startAddress` | `std::uint64_t` | `in` | `8/8B` | The start address. |
| 2 | `startContext` | `std::uint32_t` | `in` | `4/4B` | Contains the context of the start of block. |
| 3 | `startRetAddress` | `std::uint64_t` | `in` | `8/8B` | Contains the return address of the start of the current block/ |
| 4 | `curAddress` | `std::uint64_t` | `in` | `8/8B` | Contains the current address. |
| 5 | `curContext` | `std::uint32_t*` | `out` | `8/4B` | Address of a DWORD that receives the current context. |
| 6 | `curFrameIndex` | `std::uint32_t*` | `out` | `8/4B` | If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError . |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `ERROR_INVALID_PROCESS`
```cpp
std::uint32_t curContextVal{};
std::uint32_t curFrameIndexVal{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymQueryInlineTrace(nullptr, 0ULL, 0U, 0ULL, 0ULL, &curContextVal, &curFrameIndexVal);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRefreshModuleList`

**Kind:** `Function` | **Ordinal:** `1308` | **RVA:** `0x169000` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symrefreshmodulelist)

Refreshes the module list for the process. In `dbghelp.dll`, it accepts 1 parameter(s) (`hProcess`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetProcessModules`, `dbghelp!spew`, `dbghelp!_pwprint`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymRefreshModuleList(HANDLE hProcess)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymRefreshModuleList(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRegisterCallback`

**Kind:** `Function` | **Ordinal:** `1309` | **RVA:** `0x1690D0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symregistercallback)

Registers a callback function for use by the symbol handler. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `callbackFunction`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `appverifui!ProcessBinaryFile`, `dbgeng!Debugger::TargetComposition::Utility::Symbols::Symbo`, `imagehlp!SymRegisterCallback64`, `tdh!InitializeGlobals`
- **Signature:** `std::int32_t CBNT_WINAPI SymRegisterCallback(HANDLE hProcess, void* callbackFunction, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `callbackFunction` | `void*` | `in` | `8/4B` | A SymRegisterCallbackProc64 callback function. |
| 2 | `userContext` | `void*` | `in` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterCallback(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRegisterCallback64`

**Kind:** `Function` | **Ordinal:** `1310` | **RVA:** `0x1690D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symregistercallback64)

Registers a callback function for use by the symbol handler. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `callbackFunction`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `appverifui!ProcessBinaryFile`, `dbgeng!Debugger::TargetComposition::Utility::Symbols::Symbo`, `imagehlp!SymRegisterCallback64`, `tdh!InitializeGlobals`
- **Signature:** `std::int32_t CBNT_WINAPI SymRegisterCallback64(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `callbackFunction` | `void*` | `in` | `8/4B` | A SymRegisterCallbackProc64 callback function. |
| 2 | `userContext` | `std::uint64_t` | `in` | `8/8B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterCallback64(nullptr, nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRegisterCallbackW64`

**Kind:** `Function` | **Ordinal:** `1311` | **RVA:** `0x30390` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symregistercallbackw64)

Registers a callback function for use by the symbol handler. In `dbghelp.dll`, it accepts 3 parameter(s) (`hProcess`, `callbackFunction`, `userContext`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!ProcessInfo::ProcessInfo`, `dbgeng!FindSrcFileOnServer`, `dbgeng!GetTargetSymbolNameAddress`
- **Signature:** `std::int32_t CBNT_WINAPI SymRegisterCallbackW64(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `callbackFunction` | `void*` | `in` | `8/4B` | A SymRegisterCallbackProc64 callback function. |
| 2 | `userContext` | `std::uint64_t` | `in` | `8/8B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterCallbackW64(nullptr, nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRegisterFunctionEntryCallback`

**Kind:** `Function` | **Ordinal:** `1312` | **RVA:** `0x169150` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symregisterfunctionentrycallback)

Registers a callback function for use by the stack walking procedure on Alpha computers.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!ProcessInfo::ProcessInfo`, `imagehlp!SymRegisterFunctionEntryCallback64`
- **Signature:** `std::int32_t CBNT_WINAPI SymRegisterFunctionEntryCallback(HANDLE hProcess, void* callbackFunction, void* userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the StackWalk64 function. |
| 1 | `callbackFunction` | `void*` | `in` | `8/4B` | A SymRegisterFunctionEntryCallbackProc64 callback function. |
| 2 | `userContext` | `void*` | `in` | `8/4B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterFunctionEntryCallback(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRegisterFunctionEntryCallback64`

**Kind:** `Function` | **Ordinal:** `1313` | **RVA:** `0x169150` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symregisterfunctionentrycallback64)

Registers a callback function for use by the stack walking procedure on Alpha computers.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!FindProcessEntry`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!ProcessInfo::ProcessInfo`, `imagehlp!SymRegisterFunctionEntryCallback64`
- **Signature:** `std::int32_t CBNT_WINAPI SymRegisterFunctionEntryCallback64(HANDLE hProcess, void* callbackFunction, std::uint64_t userContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the StackWalk64 function. |
| 1 | `callbackFunction` | `void*` | `in` | `8/4B` | A SymRegisterFunctionEntryCallbackProc64 callback function. |
| 2 | `userContext` | `std::uint64_t` | `in` | `8/8B` | A user-defined value or NULL . This value is simply passed to the callback function. Normally, this parameter is used by an application to pass a pointer to a data structure that lets the callback function establish some context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterFunctionEntryCallback64(nullptr, nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymRegisterGetSourcePathPartCallback`

**Kind:** `Function` | **Ordinal:** `1126` | **RVA:** `0x165530` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers get source path part callback within the DbgHelp symbol engine; delegates to `dbghelp!srcsrvInit`, `kernelbase!GetProcAddress`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!srcsrvInit`, `kernelbase!GetProcAddress`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtCreateEvent`, `NtManageHotPatch`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEventEx`
- **Callers (2 across corpus):** `dbgeng!OneTimeInitialization`, `imagehlp!SymRegisterGetSourcePathPartCallback`
- **Signature:** `void CBNT_WINAPI SymRegisterGetSourcePathPartCallback(void* callback1, void* callback2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `callback1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback1 storage. |
| 1 | `callback2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_PROC_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_MOD_NOT_FOUND`, `ERROR_DLL_INIT_FAILED`, `ERROR_BAD_LENGTH`, `ERROR_PRIVILEGE_NOT_HELD`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_DLL_NOT_FOUND`, `STATUS_DLL_INIT_FAILED`, `STATUS_PROCEDURE_NOT_FOUND`, `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterGetSourcePathPartCallback(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!SymRegisterSourceFileUrlListCallback`

**Kind:** `Function` | **Ordinal:** `1127` | **RVA:** `0x1655B0` | **CC:** `stdcall` | **x86 stack:** `8B`

Registers source file url list callback within the DbgHelp symbol engine; invoked by `dbgeng!OneTimeInitialization`, `imagehlp!SymRegisterSourceFileUrlListCallback`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `dbgeng!OneTimeInitialization`, `imagehlp!SymRegisterSourceFileUrlListCallback`
- **Signature:** `void CBNT_WINAPI SymRegisterSourceFileUrlListCallback(void* callback1, void* callback2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `callback1` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback1 storage. |
| 1 | `callback2` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing callback2 storage. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeSymRegisterSourceFileUrlListCallback(nullptr, nullptr); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!SymSearch`

**Kind:** `Function` | **Ordinal:** `1314` | **RVA:** `0x1691D0` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsearch)

Searches for PDB symbols that meet the specified criteria. In `dbghelp.dll`, it accepts 9 parameter(s) (`hProcess`, `baseOfDll`, `index`, `symTag` (+5 more)); delegates to `dbghelp!AnsiToUnicode`, `dbghelp!SearchSymbols`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SearchSymbols`
- **Callers (1 across corpus):** `tdh!InternalBinPlaceWppFmt`
- **Signature:** `std::int32_t CBNT_WINAPI SymSearch(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, std::uint32_t symTag, const char* mask, std::uint64_t address, void* enumSymbolsCallback, void* userContext, std::uint32_t options)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `index` | `std::uint32_t` | `in, opt` | `4/4B` | A unique value for the symbol. |
| 3 | `symTag` | `std::uint32_t` | `in, opt` | `4/4B` | The PDB classification. These values are defined in Dbghelp.h in the SymTagEnum enumeration type. For descriptions, see the PDB documentation. |
| 4 | `mask` | `const char*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the symbols to be enumerated. To specify a module name, use the ! mod syntax. |
| 5 | `address` | `std::uint64_t` | `in, opt` | `8/8B` | The address of the symbol. |
| 6 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A SymEnumSymbolsProc callback function that receives the symbol information. |
| 7 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |
| 8 | `options` | `std::uint32_t` | `in` | `4/4B` | The options that control the behavior of this function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSearch(nullptr, 0ULL, 0U, 0U, "", 0ULL, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSearchW`

**Kind:** `Function` | **Ordinal:** `1315` | **RVA:** `0x169290` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsearchw)

Searches for PDB symbols that meet the specified criteria. In `dbghelp.dll`, it accepts 9 parameter(s) (`hProcess`, `baseOfDll`, `index`, `symTag` (+5 more)); delegates to `dbghelp!SearchSymbols`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~32 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!SearchSymbols`
- **Callers (4 across corpus):** `dbgeng!ImageInfo::FindSysAssert`, `dbgeng!FindTypeInfoInMod`, `dbgeng!DebugClient::GetSymbolInformationWideEx`, `dbgeng!IsFunctionAtAddress`
- **Signature:** `std::int32_t CBNT_WINAPI SymSearchW(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index, std::uint32_t symTag, const wchar_t* mask, std::uint64_t address, void* enumSymbolsCallback, void* userContext, std::uint32_t options)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. If this value is zero and Mask contains an exclamation point (!), the function looks across modules. |
| 2 | `index` | `std::uint32_t` | `in, opt` | `4/4B` | A unique value for the symbol. |
| 3 | `symTag` | `std::uint32_t` | `in, opt` | `4/4B` | The PDB classification. These values are defined in Dbghelp.h in the SymTagEnum enumeration type. For descriptions, see the PDB documentation. |
| 4 | `mask` | `const wchar_t*` | `in, opt` | `8/4B` | A wildcard expression that indicates the names of the symbols to be enumerated. To specify a module name, use the ! mod syntax. |
| 5 | `address` | `std::uint64_t` | `in, opt` | `8/8B` | The address of the symbol. |
| 6 | `enumSymbolsCallback` | `void*` | `in` | `8/4B` | A SymEnumSymbolsProc callback function that receives the symbol information. |
| 7 | `userContext` | `void*` | `in, opt` | `8/4B` | A user-defined value that is passed to the callback function, or NULL . This parameter is typically used by an application to pass a pointer to a data structure that provides context for the callback function. |
| 8 | `options` | `std::uint32_t` | `in` | `4/4B` | The options that control the behavior of this function. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSearchW(nullptr, 0ULL, 0U, 0U, L"", 0ULL, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetContext`

**Kind:** `Function` | **Ordinal:** `1316` | **RVA:** `0x169310` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetcontext)

Sets context information used by the SymEnumSymbols function. This function only works with PDB symbols.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!diaSetModFromIP`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymSetContext`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetContext(HANDLE hProcess, void* stackFrame, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `stackFrame` | `void*` | `in` | `8/4B` | A pointer to an IMAGEHLP_STACK_FRAME structure that contains frame information. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | This parameter is ignored. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetContext(nullptr, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetDiaSession`

**Kind:** `Function` | **Ordinal:** `1128` | **RVA:** `0x1655D0` | **CC:** `stdcall` | **x86 stack:** `16B`

Updates or configures dia session within the DbgHelp symbol engine; delegates to `dbghelp!diaSetRawSession`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `dbghelp!diaSetRawSession`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!Debugger::TargetComposition::Host::LegacyBridgeServi`, `dbgeng!ImageInfo::ValidateSymbolLoad`, `imagehlp!SymSetDiaSession`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetDiaSession(void* objectContext, std::uint64_t value64, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `S_OK`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetDiaSession(nullptr, 0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetExtendedOption`

**Kind:** `Function` | **Ordinal:** `1317` | **RVA:** `0x30420` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetextendedoption)

Turns the specified extended symbol option on or off. In `dbghelp.dll`, it accepts 2 parameter(s) (`option`, `value`); returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~15 decompiled lines.
- **Callers (5 across corpus):** `dbgeng!OneTimeInitialization`, `dbgeng!Debugger::DataModel::Host::Objects::DebugAdvancedSet`, `dbgeng!Debugger::DataModel::Host::Objects::SymbolsAdvancedS`, `faultrep!UtilGetStackTrace`, `imagehlp!SymSetExtendedOption`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetExtendedOption(std::uint32_t option, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `option` | `std::uint32_t` | `in` | `4/4B` | The extended symbol option to turn on or off. The following are valid values. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | The value to set for the specified option, either TRUE or FALSE. |

- **Returns:** The previous value of the specified extended option.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetExtendedOption(0U, 0);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetHomeDirectory`

**Kind:** `Function` | **Ordinal:** `1318` | **RVA:** `0x1693D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsethomedirectory)

Sets the home directory used by Dbghelp. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `dir`); delegates to `dbghelp!ansi2wcs`, `dbghelp!SymSetHomeDirectoryW`; returns `const`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!ansi2wcs`, `dbghelp!SymSetHomeDirectoryW`, `dbghelp!wcs2ansi`
- **Callers (1 across corpus):** `dbghelp!homedir`
- **Signature:** `const void* CBNT_WINAPI SymSetHomeDirectory(HANDLE hProcess, const char* dir)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `dir` | `const char*` | `in, opt` | `8/4B` | The home directory. This directory must be writable, otherwise the home directory is the common application directory specified with CSIDL_COMMON_APPDATA. If this parameter is NULL , the function uses the default directory. |

- **Returns:** If the function succeeds, the return value is a pointer to the dir parameter. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetHomeDirectory(nullptr, "");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSetHomeDirectoryW`

**Kind:** `Function` | **Ordinal:** `1319` | **RVA:** `0x169470` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsethomedirectoryw)

Sets the home directory used by Dbghelp. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `dir`); delegates to `dbghelp!SetHomeDirectory`; returns `wchar_t*`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SetHomeDirectory`
- **Callers (8 across corpus):** `dbghelp!<lambda_f9f22586d8c083d1f766658c3e5ed348>::operator(`, `dbghelp!FindDbg`, `dbghelp!IsCacheDir`, `dbghelp!diaCopyFileToCache`, `dbghelp!diaLocatePdb`, `dbghelp!SymGetHomeDirectoryW`
- **Signature:** `wchar_t* CBNT_WINAPI SymSetHomeDirectoryW(HANDLE hProcess, const wchar_t* dir)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `dir` | `const wchar_t*` | `in, opt` | `8/4B` | The home directory. This directory must be writable, otherwise the home directory is the common application directory specified with CSIDL_COMMON_APPDATA. If this parameter is NULL , the function uses the default directory. |

- **Returns:** If the function succeeds, the return value is a pointer to the dir parameter. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetHomeDirectoryW(nullptr, L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSetOptions`

**Kind:** `Function` | **Ordinal:** `1320` | **RVA:** `0x267F0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetoptions)

Sets the options mask. In `dbghelp.dll`, it accepts 1 parameter(s) (`symOptions`); delegates to `dbghelp!symsrvSetOptions`, `dbghelp!SymSetHomeDirectoryW`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_SymSetOptionsState_BD6C & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!symsrvSetOptions`, `dbghelp!SymSetHomeDirectoryW`, `dbghelp!DoCallback`
- **Callers (16 across corpus):** `appverifui!ProcessBinaryFile`, `dbgeng!<lambda_1cc75f85e5bd0d63693ee149d793b8e6>::operator(`, `dbgeng!DotSrcNoisy`, `dbgeng!EvaluateTypedExpr`, `dbgeng!TypedData::GetSymUdtVtableChildren`, `dbgeng!OneTimeInitialization`
- **Signature:** `std::uint32_t CBNT_WINAPI SymSetOptions(std::uint32_t symOptions)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `symOptions` | `std::uint32_t` | `in` | `4/4B` | The symbol options. Zero is a valid value and indicates that all options are turned off. The options values are combined using the OR operator to form a valid options value. The following are valid values. |

- **Returns:** The function returns the current options mask.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetOptions(0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!SymSetParentWindow`

**Kind:** `Function` | **Ordinal:** `1321` | **RVA:** `0x1694E0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetparentwindow)

Sets the window that the caller will use to display a user interface.

- **Internal Behavior / Modes:** Straight-line execution (~10 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!symsrvSetPrompts`, `dbghelp!srcsrvSetParentWindow`
- **Callers (1 across corpus):** `dbgeng!DebugClient::Request`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetParentWindow(HWND hwnd)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hwnd` | `HWND` | `in` | `8/4B` | A handle to the window. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetParentWindow(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetScopeFromAddr`

**Kind:** `Function` | **Ordinal:** `1322` | **RVA:** `0x169510` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetscopefromaddr)

Sets the local scope to the symbol that matches the specified address.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `dbghelp!SymSetScopeFromInlineContext`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymSetScopeFromAddr`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetScopeFromAddr(HANDLE hProcess, std::uint64_t address)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetScopeFromAddr(nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetScopeFromIndex`

**Kind:** `Function` | **Ordinal:** `1323` | **RVA:** `0x169520` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetscopefromindex)

Sets the local scope to the symbol that matches the specified index.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForDLLBase`, `dbghelp!LoadSymbols`, `dbghelp!diaSetScopeFromIndex`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!SetRawLocalScope`, `imagehlp!SymSetScopeFromIndex`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetScopeFromIndex(HANDLE hProcess, std::uint64_t baseOfDll, std::uint32_t index)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module. |
| 2 | `index` | `std::uint32_t` | `in` | `4/4B` | The unique value for the symbol. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetScopeFromIndex(nullptr, 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetScopeFromInlineContext`

**Kind:** `Function` | **Ordinal:** `1324` | **RVA:** `0x1695E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetscopefrominlinecontext)

Sets the local scope to the symbol that matches the specified address and inline context.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!LoadSymbols`, `dbghelp!diaSetScopeFromAddr`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!SetRawLocalScope`, `dbghelp!SymSetScopeFromAddr`, `imagehlp!SymSetScopeFromInlineContext`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetScopeFromInlineContext(HANDLE hProcess, std::uint64_t address, std::uint32_t inlineContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `address` | `std::uint64_t` | `in` | `8/8B` | The address. |
| 2 | `inlineContext` | `std::uint32_t` | `in` | `4/4B` | The inline context. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetScopeFromInlineContext(nullptr, 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetSearchPath`

**Kind:** `Function` | **Ordinal:** `1325` | **RVA:** `0x1696B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetsearchpath)

Sets the search path for the specified process. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `searchPath`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSetSearchPathW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymSetSearchPath`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetSearchPath(HANDLE hProcess, const char* searchPath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `searchPath` | `const char*` | `in, opt` | `8/4B` | The symbol search path. The string can contain multiple paths separated by semicolons. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_GEN_FAILURE`, `ERROR_ENVVAR_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_BAD_LENGTH`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetSearchPath(nullptr, "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetSearchPathW`

**Kind:** `Function` | **Ordinal:** `1326` | **RVA:** `0xA4C0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsetsearchpathw)

Sets the search path for the specified process. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `searchPath`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_SymSetSearchPathWState_BD6C & 0x1000`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!FreeIt`, `kernelbase!ExpandEnvironmentStringsW`, `dbghelp!StringDup`, `dbghelp!pMemAlloc`, `kernelbase!GetEnvironmentVariableW`, `ucrtbase!_o__errno`, `ucrtbase!_o_wcscpy_s`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbgeng!ChangePath`, `dbghelp!SymInitializeW`, `dbghelp!SymSetSearchPath`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetSearchPathW(HANDLE hProcess, const wchar_t* searchPath)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `searchPath` | `const wchar_t*` | `in, opt` | `8/4B` | The symbol search path. The string can contain multiple paths separated by semicolons. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_GEN_FAILURE`, `ERROR_ENVVAR_NOT_FOUND`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_BAD_LENGTH`, `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetSearchPathW(nullptr, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSetServiceManager`

**Kind:** `Function` | **Ordinal:** `1129` | **RVA:** `0x165600` | **CC:** `stdcall` | **x86 stack:** `8B`

Updates or configures service manager within the DbgHelp symbol engine; delegates to `dbghelp!FindProcessEntry`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`
- **Callers (2 across corpus):** `dbgeng!ProcessInfo::ProcessInfo`, `imagehlp!SymSetServiceManager`
- **Signature:** `std::int32_t CBNT_WINAPI SymSetServiceManager(void* objectContext, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `objectContext` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing object context storage. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** Returns `std::int32_t`.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSetServiceManager(nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvDeltaName`

**Kind:** `Function` | **Ordinal:** `1327` | **RVA:** `0x16F4C0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvdeltaname)

Generates the name for a file that describes the relationship between two different versions of the same symbol or image file. Using this feature prevents applications from having to regenerate such information every time they analyze two files.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvDeltaNameW`, `dbghelp!FreeIt`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `const char* CBNT_WINAPI SymSrvDeltaName(HANDLE hProcess, const char* symPath, const char* type, const char* file1, const char* file2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `symPath` | `const char*` | `in, opt` | `8/4B` | The symbol path. The function uses only the symbol stores described in standard syntax for symbol stores. All other paths are ignored. If this parameter is NULL , the function uses the symbol path set using the SymInitialize or SymSetSearchPath function. |
| 2 | `type` | `const char*` | `in` | `8/4B` | The extension for the generated file name. |
| 3 | `file1` | `const char*` | `in` | `8/4B` | The path of the first version of the symbol or image file. |
| 4 | `file2` | `const char*` | `in` | `8/4B` | The path of the second version of the symbol or image file. |

- **Returns:** If the function succeeds, the return value is the resulting file name. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvDeltaName(nullptr, "", "", "", "");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvDeltaNameW`

**Kind:** `Function` | **Ordinal:** `1328` | **RVA:** `0x16F590` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvdeltanamew)

Generates the name for a file that describes the relationship between two different versions of the same symbol or image file. Using this feature prevents applications from having to regenerate such information every time they analyze two files.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetImageFileDWIndexInfo`, `dbghelp!UnicodeBuffer`, `dbghelp!TokenFromSymbolPath`, `dbghelp!symsrvTest`, `dbghelp!symsrvDeltaName`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymSrvDeltaName`
- **Signature:** `const wchar_t* CBNT_WINAPI SymSrvDeltaNameW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* type, const wchar_t* file1, const wchar_t* file2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `symPath` | `const wchar_t*` | `in, opt` | `8/4B` | The symbol path. The function uses only the symbol stores described in standard syntax for symbol stores. All other paths are ignored. If this parameter is NULL , the function uses the symbol path set using the SymInitialize or SymSetSearchPath function. |
| 2 | `type` | `const wchar_t*` | `in` | `8/4B` | The extension for the generated file name. |
| 3 | `file1` | `const wchar_t*` | `in` | `8/4B` | The path of the first version of the symbol or image file. |
| 4 | `file2` | `const wchar_t*` | `in` | `8/4B` | The path of the second version of the symbol or image file. |

- **Returns:** If the function succeeds, the return value is the resulting file name. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvDeltaNameW(nullptr, L"", L"", L"", L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetFileIndexInfo`

**Kind:** `Function` | **Ordinal:** `1329` | **RVA:** `0x16F740` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetfileindexinfo)

Retrieves the index information for the specified .pdb, .dbg, or image file.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`.
- **Direct Callees:** `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`, `dbghelp!ansi2wcs`, `dbghelp!SymSrvGetFileIndexInfoW`, `dbghelp!CopyWideIndexInfoToIndexInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!doChkSym`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvGetFileIndexInfo(const char* file, void* info, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `file` | `const char*` | `in` | `8/4B` | The name of the file. |
| 1 | `info` | `void*` | `out` | `8/4B` | A SYMSRV_INDEX_INFO structure that receives the index information. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ENOENT`, `EACCES`, `EEXIST`, `EINVAL`, `ENOTEMPTY`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetFileIndexInfo("", nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetFileIndexInfoW`

**Kind:** `Function` | **Ordinal:** `1330` | **RVA:** `0x2E1C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetfileindexinfow)

Retrieves the index information for the specified .pdb, .dbg, or image file.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `ucrtbase!memset`, `ucrtbase!_o__wsplitpath_s`, `ucrtbase!_o__errno`, `ucrtbase!_o_wcscat_s`, `dbghelp!extmatch`, `dbghelp!diaGetPdbIndexInfo`, `dbghelp!ReadImageIndexInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbghelp!SymSrvGetFileIndexInfo`, `windiag!<lambda_7981014a4b33dae1449f67909520e4bc>::<lambda_i`, `windiag!`anonymous namespace'::sym_pdb_info`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvGetFileIndexInfoW(const wchar_t* file, void* info, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `file` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |
| 1 | `info` | `void*` | `out` | `8/4B` | A SYMSRV_INDEX_INFO structure that receives the index information. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ENOENT`, `EACCES`, `EEXIST`, `EINVAL`, `ENOTEMPTY`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetFileIndexInfoW(L"", nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetFileIndexString`

**Kind:** `Function` | **Ordinal:** `1331` | **RVA:** `0x16F840` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetfileindexstring)

Retrieves the index string for the specified .pdb, .dbg, or image file.

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~19 decompiled lines.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvGetFileIndexStringW`, `dbghelp!FreeIt`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymSrvGetFileIndexString`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvGetFileIndexString(HANDLE hProcess, const char* srvPath, const char* file, char* index, std::size_t size, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `srvPath` | `const char*` | `in, opt` | `8/4B` | The path to the symbol server. |
| 2 | `file` | `const char*` | `in` | `8/4B` | The name of the file. |
| 3 | `index` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the index string. |
| 4 | `size` | `std::size_t` | `in` | `8/4B` | The size of the Index buffer, in characters. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char indexBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetFileIndexString(nullptr, "", "", indexBuf, 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetFileIndexStringW`

**Kind:** `Function` | **Ordinal:** `1332` | **RVA:** `0x16F900` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetfileindexstringw)

Retrieves the index string for the specified .pdb, .dbg, or image file.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `dbghelp!SymSrvGetFileIndexesW`, `dbghelp!FindProcessEntry`, `dbghelp!symsrvInit`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!SymSrvGetFileIndexString`, `imagehlp!SymSrvGetFileIndexStringW`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvGetFileIndexStringW(HANDLE hProcess, const wchar_t* srvPath, const wchar_t* file, wchar_t* index, std::size_t size, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `srvPath` | `const wchar_t*` | `in, opt` | `8/4B` | The path to the symbol server. |
| 2 | `file` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |
| 3 | `index` | `wchar_t*` | `out` | `8/4B` | A pointer to a buffer that receives the index string. |
| 4 | `size` | `std::size_t` | `in` | `8/4B` | The size of the Index buffer, in characters. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_NOT_SUPPORTED`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t indexBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetFileIndexStringW(nullptr, L"", L"", indexBuf, 0ULL, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetFileIndexes`

**Kind:** `Function` | **Ordinal:** `1333` | **RVA:** `0x16FA30` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetfileindexes)

Retrieves the indexes for the specified .pdb, .dbg, or image file that would be used to store the file. The combination of these values uniquely identifies the file in the symbol server. They can be used when calling the SymFindFileInPath function to search for a file in a symbol store.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvGetFileIndexesW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymSrvGetFileIndexes`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvGetFileIndexes(const char* file, GUID* id, std::uint32_t* val1, std::uint32_t* val2, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `file` | `const char*` | `in` | `8/4B` | The name of the file. |
| 1 | `id` | `GUID*` | `out` | `8/4B` | The first of three identifying parameters. |
| 2 | `val1` | `std::uint32_t*` | `out` | `8/4B` | The second of three identifying parameters. |
| 3 | `val2` | `std::uint32_t*` | `out, opt` | `8/4B` | The third of three identifying parameters. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t val1Val{};
std::uint32_t val2Val{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetFileIndexes("", nullptr, &val1Val, &val2Val, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetFileIndexesW`

**Kind:** `Function` | **Ordinal:** `1334` | **RVA:** `0x16FAA0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetfileindexesw)

Retrieves the indexes for the specified .pdb, .dbg, or image file that would be used to store the file. The combination of these values uniquely identifies the file in the symbol server. They can be used when calling the SymFindFileInPath function to search for a file in a symbol store.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!extmatch`, `dbghelp!diaGetPdbIndexInfo`, `dbghelp!GetMpdFileIndexInfo`, `dbghelp!GetImageFileIndexInfo`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (4 across corpus):** `dbghelp!SymSrvGetFileIndexStringW`, `dbghelp!SymSrvGetFileIndexes`, `dbghelp!SymSrvStoreFileW`, `imagehlp!SymSrvGetFileIndexesW`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvGetFileIndexesW(const wchar_t* file, GUID* id, std::uint32_t* val1, std::uint32_t* val2, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `file` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |
| 1 | `id` | `GUID*` | `out` | `8/4B` | The first of three identifying parameters. |
| 2 | `val1` | `std::uint32_t*` | `out` | `8/4B` | The second of three identifying parameters. |
| 3 | `val2` | `std::uint32_t*` | `out, opt` | `8/4B` | The third of three identifying parameters. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved for future use. |

- **Returns:** If the function succeeds, the return value is nonzero. If the function fails, the return value is zero. To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t val1Val{};
std::uint32_t val2Val{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetFileIndexesW(L"", nullptr, &val1Val, &val2Val, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetSupplement`

**Kind:** `Function` | **Ordinal:** `1335` | **RVA:** `0x16FB70` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetsupplement)

Retrieves the specified file from the supplement for a symbol store.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvGetSupplementW`, `dbghelp!FreeIt`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `const char* CBNT_WINAPI SymSrvGetSupplement(HANDLE hProcess, const char* symPath, const char* node, const char* file)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `symPath` | `const char*` | `in, opt` | `8/4B` | The symbol path. The function uses only the symbol stores described in standard syntax for symbol stores. All other paths are ignored. If this parameter is NULL , the function uses the symbol path set using the SymInitialize or SymSetSearchPath function. |
| 2 | `node` | `const char*` | `in` | `8/4B` | The symbol file associated with the supplemental file. |
| 3 | `file` | `const char*` | `in` | `8/4B` | The name of the file. |

- **Returns:** If the function succeeds, the return value is the fully qualified path for the supplemental file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetSupplement(nullptr, "", "", "");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvGetSupplementW`

**Kind:** `Function` | **Ordinal:** `1336` | **RVA:** `0x16FC30` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvgetsupplementw)

Retrieves the specified file from the supplement for a symbol store.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!UnicodeBuffer`, `dbghelp!TokenFromSymbolPath`, `dbghelp!symsrvTest`, `dbghelp!symsrvGetSupplement`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymSrvGetSupplement`
- **Signature:** `const wchar_t* CBNT_WINAPI SymSrvGetSupplementW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* node, const wchar_t* file)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `symPath` | `const wchar_t*` | `in, opt` | `8/4B` | The symbol path. The function uses only the symbol stores described in standard syntax for symbol stores. All other paths are ignored. If this parameter is NULL , the function uses the symbol path set using the SymInitialize or SymSetSearchPath function. |
| 2 | `node` | `const wchar_t*` | `in` | `8/4B` | The symbol file associated with the supplemental file. |
| 3 | `file` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |

- **Returns:** If the function succeeds, the return value is the fully qualified path for the supplemental file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvGetSupplementW(nullptr, L"", L"", L"");
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvIsStore`

**Kind:** `Function` | **Ordinal:** `1337` | **RVA:** `0x16FD40` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvisstore)

Determines whether the specified path points to a symbol store. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `path`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvIsStoreW`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvIsStore(HANDLE hProcess, const char* path)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in, opt` | `8/4B` | The handle of a process that you previously passed to the SymInitialize function. |
| 1 | `path` | `const char*` | `in` | `8/4B` | The path to a symbol store. The path can specify the default symbol store (for example, SRV*), point to an HTTP or HTTPS symbol server, or specify a UNC, absolute, or relative path to the store. |

- **Returns:** If the path specifies a symbol store, the function returns TRUE . Otherwise, it returns FALSE . To get extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvIsStore(nullptr, "");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvIsStoreW`

**Kind:** `Function` | **Ordinal:** `1338` | **RVA:** `0x16FD90` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvisstorew)

Determines whether the specified path points to a symbol store. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `path`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!_o__wcsnicmp`, `dbghelp!wcscpy_s_ex`, `dbghelp!wcscat_s_ex`, `dbghelp!FindProcessEntry`, `dbghelp!symsrvIsStore`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymSrvIsStore`
- **Signature:** `std::int32_t CBNT_WINAPI SymSrvIsStoreW(HANDLE hProcess, const wchar_t* path)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in, opt` | `8/4B` | The handle of a process that you previously passed to the SymInitialize function. |
| 1 | `path` | `const wchar_t*` | `in` | `8/4B` | The path to a symbol store. The path can specify the default symbol store (for example, SRV*), point to an HTTP or HTTPS symbol server, or specify a UNC, absolute, or relative path to the store. |

- **Returns:** If the path specifies a symbol store, the function returns TRUE . Otherwise, it returns FALSE . To get extended error information, call the GetLastError function.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvIsStoreW(nullptr, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymSrvStoreFile`

**Kind:** `Function` | **Ordinal:** `1339` | **RVA:** `0x16FE90` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvstorefile)

Stores a file in the specified symbol store. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `srvPath`, `file`, `flags`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `const`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvStoreFileW`, `dbghelp!FreeIt`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `const char* CBNT_WINAPI SymSrvStoreFile(HANDLE hProcess, const char* srvPath, const char* file, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `srvPath` | `const char*` | `in, opt` | `8/4B` | The symbol store. |
| 2 | `file` | `const char*` | `in` | `8/4B` | The name of the file. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | The flags that control the function. This parameter can be one of the following values. |

- **Returns:** If the function succeeds, the return value is a pointer to a null-terminated string that specifies the full-qualified path to the stored file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvStoreFile(nullptr, "", "", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvStoreFileW`

**Kind:** `Function` | **Ordinal:** `1340` | **RVA:** `0x16FF30` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvstorefilew)

Stores a file in the specified symbol store. In `dbghelp.dll`, it accepts 4 parameter(s) (`hProcess`, `srvPath`, `file`, `flags`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `const`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!SymSrvGetFileIndexesW`, `dbghelp!UnicodeBuffer`, `dbghelp!FindProcessEntry`, `dbghelp!symsrvStoreFile`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbghelp!CopyToCache`, `dbghelp!SymSrvStoreFile`
- **Signature:** `const wchar_t* CBNT_WINAPI SymSrvStoreFileW(HANDLE hProcess, const wchar_t* srvPath, const wchar_t* file, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `srvPath` | `const wchar_t*` | `in, opt` | `8/4B` | The symbol store. |
| 2 | `file` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | The flags that control the function. This parameter can be one of the following values. |

- **Returns:** If the function succeeds, the return value is a pointer to a null-terminated string that specifies the full-qualified path to the stored file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvStoreFileW(nullptr, L"", L"", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvStoreSupplement`

**Kind:** `Function` | **Ordinal:** `1341` | **RVA:** `0x170000` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvstoresupplement)

Stores a file in the specified supplement to a symbol store. The file is typically associated with a file in the symbol server.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!AnsiToUnicode`, `dbghelp!SymSrvStoreSupplementW`, `dbghelp!FreeIt`, `dbghelp!AnsiBuffer`, `dbghelp!wcs2ansi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `const char* CBNT_WINAPI SymSrvStoreSupplement(HANDLE hProcess, const char* srvPath, const char* node, const char* file, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `srvPath` | `const char*` | `in, opt` | `8/4B` | The path to the symbol store. |
| 2 | `node` | `const char*` | `in` | `8/4B` | The symbol file associated with the supplemental file. |
| 3 | `file` | `const char*` | `in` | `8/4B` | The name of the file. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | If this parameter is SYMSTOREOPT_COMPRESS , the file is compressed in the symbol store. Currently, there are no other supported values. |

- **Returns:** If the function succeeds, the return value is the fully qualified path for the supplemental file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvStoreSupplement(nullptr, "", "", "", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymSrvStoreSupplementW`

**Kind:** `Function` | **Ordinal:** `1342` | **RVA:** `0x1700D0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symsrvstoresupplementw)

Stores a file in the specified supplement to a symbol store. The file is typically associated with a file in the symbol server.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!UnicodeBuffer`, `dbghelp!TokenFromSymbolPath`, `dbghelp!symsrvTest`, `dbghelp!symsrvStoreSupplement`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbghelp!SymSrvStoreSupplement`
- **Signature:** `const wchar_t* CBNT_WINAPI SymSrvStoreSupplementW(HANDLE hProcess, const wchar_t* symPath, const wchar_t* node, const wchar_t* file, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to a process. This handle must have been previously passed to the SymInitialize function. |
| 1 | `symPath` | `const wchar_t*` | `in, opt` | `8/4B` | The path to the symbol store. |
| 2 | `node` | `const wchar_t*` | `in` | `8/4B` | The symbol file associated with the supplemental file. |
| 3 | `file` | `const wchar_t*` | `in` | `8/4B` | The name of the file. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | If this parameter is SYMSTOREOPT_COMPRESS , the file is compressed in the symbol store. Currently, there are no other supported values. |

- **Returns:** If the function succeeds, the return value is the fully qualified path for the supplemental file. If the function fails, the return value is NULL . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymSrvStoreSupplementW(nullptr, L"", L"", L"", 0U);
if (res.has_value() && (*res != nullptr)) { /* consume *res */ }
```

### `dbghelp!SymUnDName`

**Kind:** `Function` | **Ordinal:** `1343` | **RVA:** `0x169700` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symundname)

Undecorates a decorated C++ symbol name. Applications can also use the UnDecorateSymbolName function.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymUnDNameInternal`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymUnDName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymUnDName(void* sym, char* unDecName, std::uint32_t unDecNameLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sym` | `void*` | `in` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure that specifies the symbol to be undecorated. |
| 1 | `unDecName` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the undecorated name. |
| 2 | `unDecNameLength` | `std::uint32_t` | `in` | `4/4B` | The size of the UnDecName buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char unDecNameBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymUnDName(nullptr, unDecNameBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymUnDName64`

**Kind:** `Function` | **Ordinal:** `1344` | **RVA:** `0x169700` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symundname64)

Undecorates a decorated C++ symbol name. Applications can also use the UnDecorateSymbolName function.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!SymUnDNameInternal`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `imagehlp!SymUnDName64`
- **Signature:** `std::int32_t CBNT_WINAPI SymUnDName64(void* sym, char* unDecName, std::uint32_t unDecNameLength)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sym` | `void*` | `in` | `8/4B` | A pointer to an IMAGEHLP_SYMBOL64 structure that specifies the symbol to be undecorated. |
| 1 | `unDecName` | `char*` | `out` | `8/4B` | A pointer to a buffer that receives the undecorated name. |
| 2 | `unDecNameLength` | `std::uint32_t` | `in` | `4/4B` | The size of the UnDecName buffer, in characters. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char unDecNameBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeSymUnDName64(nullptr, unDecNameBuf, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymUnloadModule`

**Kind:** `Function` | **Ordinal:** `1345` | **RVA:** `0xE690` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symunloadmodule)

Unloads the symbol table. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `baseOfDll`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!FreeModuleEntry`, `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `appverifui!ProcessModuleLoadEntry`, `dbgeng!Debugger::TargetComposition::Services::OS::Windows::`, `dbgeng!ImageInfo::DeleteResources`, `dbgeng!ImageInfo::ReloadSymbols`, `imagehlp!SymUnloadModule64`, `tdh!fnUnload`
- **Signature:** `std::int32_t CBNT_WINAPI SymUnloadModule(HANDLE hProcess, std::uint32_t baseOfDll)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint32_t` | `in` | `4/4B` | The base address of the module that is to be unloaded. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymUnloadModule(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!SymUnloadModule64`

**Kind:** `Function` | **Ordinal:** `1346` | **RVA:** `0xE690` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-symunloadmodule64)

Unloads the symbol table. In `dbghelp.dll`, it accepts 2 parameter(s) (`hProcess`, `baseOfDll`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!FreeModuleEntry`, `ucrtbase!memset`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (7 across corpus):** `appverifui!ProcessModuleLoadEntry`, `dbgeng!Debugger::TargetComposition::Services::OS::Windows::`, `dbgeng!ImageInfo::DeleteResources`, `dbgeng!ImageInfo::ReloadSymbols`, `imagehlp!SymUnloadModule64`, `tdh!fnUnload`
- **Signature:** `std::int32_t CBNT_WINAPI SymUnloadModule64(HANDLE hProcess, std::uint64_t baseOfDll)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProcess` | `HANDLE` | `in` | `8/4B` | A handle to the process that was originally passed to the SymInitialize function. |
| 1 | `baseOfDll` | `std::uint64_t` | `in` | `8/8B` | The base address of the module that is to be unloaded. |

- **Returns:** If the function succeeds, the return value is TRUE . If the function fails, the return value is FALSE . To retrieve extended error information, call GetLastError .
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::InvokeSymUnloadModule64(nullptr, 0ULL);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!UnDecorateSymbolName`

**Kind:** `Function` | **Ordinal:** `1347` | **RVA:** `0x15ED0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-undecoratesymbolname)

Undecorates the specified decorated C++ symbol name. In `dbghelp.dll`, it accepts 4 parameter(s) (`name`, `outputString`, `maxStringLength`, `flags`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!Replicator::Replicator`, `dbghelp!DName::DName`, `dbghelp!UnDecorator::parseDecoratedName`, `dbghelp!DName::status`, `dbghelp!UnDecorator::doNameOnly`, `dbghelp!DName::operator=`, `dbghelp!DName::getString`, `dbghelp!DName::DName<1>`, `ntdll!RtlSetLastWin32Error`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (3 across corpus):** `dbghelp!SymUnDNameInternal`, `dbghelp!UnDecorateSymbolNameW`, `imagehlp!UnDecorateSymbolName`
- **Signature:** `std::uint32_t CBNT_WINAPI UnDecorateSymbolName(const char* name, char* outputString, std::uint32_t maxStringLength, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `name` | `const char*` | `in` | `8/4B` | The decorated C++ symbol name. This name can be identified by the first character of the name, which is always a question mark (?). |
| 1 | `outputString` | `char*` | `out` | `8/4B` | A pointer to a string buffer that receives the undecorated name. |
| 2 | `maxStringLength` | `std::uint32_t` | `in` | `4/4B` | The size of the UnDecoratedName buffer, in characters. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | The options for how the decorated name is undecorated. This parameter can be zero or more of the following values. |

- **Returns:** If the function succeeds, the return value is the number of characters in the UnDecoratedName buffer, not including the NULL terminator.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
char outputStringBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeUnDecorateSymbolName("", outputStringBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!UnDecorateSymbolNameW`

**Kind:** `Function` | **Ordinal:** `1348` | **RVA:** `0x2B2E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/dbghelp/nf-dbghelp-undecoratesymbolnamew)

Undecorates the specified decorated C++ symbol name. In `dbghelp.dll`, it accepts 4 parameter(s) (`name`, `outputString`, `maxStringLength`, `flags`); transitions via `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`; returns `std::uint32_t`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!UnicodeToAnsi`, `ntdll!RtlSetLastWin32Error`, `dbghelp!pMemAlloc`, `dbghelp!UnDecorateSymbolName`, `dbghelp!ansi2wcs`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (2 across corpus):** `dbgeng!Debugger::DataModel::Host::DataModelHost::DemangleSy`, `dbghelp!wwSymUnDNameInternal`
- **Signature:** `std::uint32_t CBNT_WINAPI UnDecorateSymbolNameW(const wchar_t* name, wchar_t* outputString, std::uint32_t maxStringLength, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `name` | `const wchar_t*` | `in` | `8/4B` | The decorated C++ symbol name. This name can be identified by the first character of the name, which is always a question mark (?). |
| 1 | `outputString` | `wchar_t*` | `out` | `8/4B` | A pointer to a string buffer that receives the undecorated name. |
| 2 | `maxStringLength` | `std::uint32_t` | `in` | `4/4B` | The size of the UnDecoratedName buffer, in characters. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | The options for how the decorated name is undecorated. This parameter can be zero or more of the following values. |

- **Returns:** If the function succeeds, the return value is the number of characters in the UnDecoratedName buffer, not including the NULL terminator.
- **Possible Error / Status Codes:** `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
wchar_t outputStringBuf[64]{};
const auto res = CbNt::Layers::DbgHelp::InvokeUnDecorateSymbolNameW(L"", outputStringBuf, 0U, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `dbghelp!WinDbgExtensionDllInit`

**Kind:** `Function` | **Ordinal:** `1349` | **RVA:** `0x153C10` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes DbgHelp symbol/image diagnostics `win dbg extension dll init` operation in `dbghelp.dll`; operates directly in `dbghelp.dll` with `3` parameter(s).

- **Internal Behavior / Modes:** Straight-line execution (~24 decompiled lines, zero internal branches).
- **Signature:** `void CBNT_WINAPI WinDbgExtensionDllInit(void* extensionApis, std::uint16_t majorVersion, std::uint16_t minorVersion)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `extensionApis` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing extension apis storage. |
| 1 | `majorVersion` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying major version. |
| 2 | `minorVersion` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying minor version. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::InvokeWinDbgExtensionDllInit(nullptr, 0U, 0U); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!_EFN_DumpImage`

**Kind:** `Function` | **Ordinal:** `1130` | **RVA:** `0x14F360` | **CC:** `stdcall` | **x86 stack:** `12B`

Executes DbgHelp symbol/image diagnostics `efn dump image` operation in `dbghelp.dll`; delegates to `ucrtbase!memset`, `kernelbase!GetLastError`, `dbghelp!dhReadNtHeader`, `dbghelp!dhDumpHeaders`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `kernelbase!GetLastError`, `dbghelp!dhReadNtHeader`, `dbghelp!dhDumpHeaders`, `ucrtbase!_o_malloc`, `dbghelp!dhDumpSections`, `ucrtbase!_o_free`, `dbghelp!dhDumpExports`, `dbghelp!dhDumpImports`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `void CBNT_WINAPI _EFN_DumpImage(std::uint64_t value64, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value64` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying value64. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ENOMEM`, `EINVAL`, `ERANGE`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invoke_EFN_DumpImage(0ULL, 0U); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!block`

**Kind:** `Function` | **Ordinal:** `1350` | **RVA:** `0x153C60` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `block` operation in `dbghelp.dll`; delegates to `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetExpressionEx`, `dbghelp!SymGetOmapBlockBase`, `kernelbase!GetLastError`, `dbghelp!spew`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI block(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokeblock(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!chksym`

**Kind:** `Function` | **Ordinal:** `1351` | **RVA:** `0x153E20` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `chksym` operation in `dbghelp.dll`; delegates to `ucrtbase!memset`, `ucrtbase!strncmp`, `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ucrtbase!strncmp`, `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!chksymParseArgs`, `dbghelp!doChkSym`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI chksym(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokechksym(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!dbghelp`

**Kind:** `Function` | **Ordinal:** `1352` | **RVA:** `0x169760` | **CC:** `stdcall` | **x86 stack:** `8B`

Executes DbgHelp symbol/image diagnostics `dbghelp` operation in `dbghelp.dll`; delegates to `dbghelp!dbhfnModSymInfo`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlSetLastWin32Error`, `dbghelp!dbhfnModSymInfo`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (1 across corpus):** `dbgeng!OutputVersionInformation`
- **Signature:** `std::int32_t CBNT_WINAPI dbghelp(std::uintptr_t contextValue, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `std::int32_t`: non-zero on success; `0` on failure with `GetLastError()` populated.
- **Possible Error / Status Codes:** `ERROR_INVALID_PARAMETER`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::DbgHelp::Invokedbghelp(0ULL, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `dbghelp!dh`

**Kind:** `Function` | **Ordinal:** `1353` | **RVA:** `0x154000` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `dh` operation in `dbghelp.dll`; delegates to `dbghelp!dhdh`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Direct Callees:** `dbghelp!dhdh`
- **Signature:** `void CBNT_WINAPI dh(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokedh(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!fptr`

**Kind:** `Function` | **Ordinal:** `1354` | **RVA:** `0x154010` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `fptr` operation in `dbghelp.dll`; delegates to `ucrtbase!memset`, `dbghelp!ReadFilePtr`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!ReadFilePtr`
- **Signature:** `void CBNT_WINAPI fptr(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokefptr(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!homedir`

**Kind:** `Function` | **Ordinal:** `1355` | **RVA:** `0x1540A0` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `homedir` operation in `dbghelp.dll`; delegates to `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `dbghelp!SymSetHomeDirectory`, `kernelbase!GetLastError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!SymSetHomeDirectory`, `kernelbase!GetLastError`, `dbghelp!SymGetHomeDirectory`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI homedir(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokehomedir(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!inlinedbg`

**Kind:** `Function` | **Ordinal:** `1356` | **RVA:** `0x1541D0` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `inlinedbg` operation in `dbghelp.dll`; operates directly in `dbghelp.dll` with `5` parameter(s).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `void CBNT_WINAPI inlinedbg(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokeinlinedbg(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!itoldyouso`

**Kind:** `Function` | **Ordinal:** `1357` | **RVA:** `0x154240` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `itoldyouso` operation in `dbghelp.dll`; delegates to `ucrtbase!memset`, `ucrtbase!strncmp`, `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `ucrtbase!strncmp`, `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!chksymParseArgs`, `dbghelp!doChkSym`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI itoldyouso(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokeitoldyouso(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!lmi`

**Kind:** `Function` | **Ordinal:** `1358` | **RVA:** `0x154420` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `lmi` operation in `dbghelp.dll`; delegates to `dbghelp!_alloca_probe`, `ucrtbase!memset`, `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ucrtbase!memset`, `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `ucrtbase!_o__splitpath_s`, `dbghelp!strcat_s_ex`, `dbghelp!aFindImage`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI lmi(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `EINVAL`, `ERANGE`, `STRUNCATE`, `ENOENT`, `EACCES`, `EEXIST`, `ENOTEMPTY`, `ENOMEM`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokelmi(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!lminfo`

**Kind:** `Function` | **Ordinal:** `1359` | **RVA:** `0x154740` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `lminfo` operation in `dbghelp.dll`; delegates to `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `dbghelp!pMemAlloc`, `ucrtbase!memset`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!pMemAlloc`, `ucrtbase!memset`, `dbghelp!wcs2ansi`, `dbghelp!IsImageMachineType64`, `ucrtbase!_o_qsort`, `dbghelp!FormatAddr64`, `dbghelp!FreeIt`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI lminfo(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokelminfo(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!lmsourcesinfo`

**Kind:** `Function` | **Ordinal:** `1360` | **RVA:** `0x154960` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `lmsourcesinfo` operation in `dbghelp.dll`; delegates to `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `ucrtbase!_o__splitpath_s`, `dbghelp!strcat_s_ex`, `dbghelp!aFindImage`, `dbghelp!aFindModule`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI lmsourcesinfo(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `EINVAL`, `ERANGE`, `STRUNCATE`, `ENOENT`, `EACCES`, `EEXIST`, `ENOTEMPTY`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokelmsourcesinfo(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!omap`

**Kind:** `Function` | **Ordinal:** `1361` | **RVA:** `0x154C90` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `omap` operation in `dbghelp.dll`; delegates to `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!aFindModule`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI omap(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokeomap(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!optdbgdump`

**Kind:** `Function` | **Ordinal:** `1362` | **RVA:** `0x154E90` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `optdbgdump` operation in `dbghelp.dll`; delegates to `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `dbghelp!diaGetLocals`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!diaGetLocals`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI optdbgdump(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokeoptdbgdump(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!optdbgdumpaddr`

**Kind:** `Function` | **Ordinal:** `1363` | **RVA:** `0x154FD0` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `optdbgdumpaddr` operation in `dbghelp.dll`; delegates to `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `dbghelp!GetModuleForPC`, `dbghelp!diaGetSymFromAddr`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!GetModuleForPC`, `dbghelp!diaGetSymFromAddr`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI optdbgdumpaddr(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokeoptdbgdumpaddr(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!srcfiles`

**Kind:** `Function` | **Ordinal:** `1364` | **RVA:** `0x155120` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `srcfiles` operation in `dbghelp.dll`; delegates to `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`; propagates failure codes via `SetLastError()`.

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!strcpy_s_ex`, `ucrtbase!_o__strlwr`, `dbghelp!TruncateArgs`, `dbghelp!GetCurrentProcessHandle`, `dbghelp!FindProcessEntry`, `ntdll!RtlSetLastWin32Error`, `dbghelp!SymEnumSourceFilesEx`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Signature:** `void CBNT_WINAPI srcfiles(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `ERROR_INVALID_HANDLE`, `EINVAL`, `ERANGE`, `STRUNCATE`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokesrcfiles(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!stack_force_ebp`

**Kind:** `Function` | **Ordinal:** `1365` | **RVA:** `0x155240` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `stack force ebp` operation in `dbghelp.dll`; delegates to `dbghelp!GetExpressionEx`, `dbghelp!AddForceEbpRegion`, `dbghelp!FreeIt`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `dbghelp!GetExpressionEx`, `dbghelp!AddForceEbpRegion`, `dbghelp!FreeIt`
- **Signature:** `void CBNT_WINAPI stack_force_ebp(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokestack_force_ebp(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!stackdbg`

**Kind:** `Function` | **Ordinal:** `1366` | **RVA:** `0x155420` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `stackdbg` operation in `dbghelp.dll`; operates directly in `dbghelp.dll` with `5` parameter(s).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Signature:** `void CBNT_WINAPI stackdbg(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokestackdbg(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!sym`

**Kind:** `Function` | **Ordinal:** `1367` | **RVA:** `0x1555F0` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `sym` operation in `dbghelp.dll`; delegates to `ucrtbase!strstr`, `dbghelp!SymSetOptions`, `dbghelp!symsrvSetCallback`, `dbghelp!symsrvSetPrompts`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_symState_BD6C & 0x80000`.
- **Direct Callees:** `ucrtbase!strstr`, `dbghelp!SymSetOptions`, `dbghelp!symsrvSetCallback`, `dbghelp!symsrvSetPrompts`, `dbghelp!symsrvClose`
- **Signature:** `void CBNT_WINAPI sym(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokesym(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```

### `dbghelp!vc7fpo`

**Kind:** `Function` | **Ordinal:** `1368` | **RVA:** `0x155740` | **CC:** `stdcall` | **x86 stack:** `24B`

Executes DbgHelp symbol/image diagnostics `vc7fpo` operation in `dbghelp.dll`; operates directly in `dbghelp.dll` with `5` parameter(s).

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~15 decompiled lines.
- **Signature:** `void CBNT_WINAPI vc7fpo(HANDLE currentProcess, HANDLE currentThread, std::uint64_t currentPc, std::uint32_t processor, const char* args)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `currentProcess` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current process. |
| 1 | `currentThread` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target current thread. |
| 2 | `currentPc` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying current pc. |
| 3 | `processor` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying processor. |
| 4 | `args` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying args. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `None (void return; no error channel observed in Build 26340)`
```cpp
if (auto res = CbNt::Layers::DbgHelp::Invokevc7fpo(nullptr, nullptr, 0ULL, 0U, ""); !res.has_value()) { /* handle load error */ }
```
