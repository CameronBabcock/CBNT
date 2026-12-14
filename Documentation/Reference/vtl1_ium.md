# CBNT VTL1 IUM Trustlet & SKCI Exports Reference (`NtIum.h`)

All `91 / 91` PDB-verified exports across `iumdll.dll` (`25`), `iumbase.dll` (`37`), `iumcrypt.dll` (`10`), and `skci.dll` (`19`).

**Total Documented Entries:** `91` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `iumdll!IumAssignMemoryToSocDomain`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000000` | **Ordinal:** `1` | **RVA:** `0x1120` | **Kernel Handler:** `securekernel!IumAssignMemoryToSocDomain`

VTL1 trustlet syscall stub `iumdll!IumAssignMemoryToSocDomain` (SSN `0x08000000`): transitions into `securekernel!IumAssignMemoryToSocDomain` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000000` -> `securekernel!IumAssignMemoryToSocDomain`.
- **Internal Behavior / Modes:** Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumAssignMemoryToSocDomain
```

### `iumdll!IumAwaitSmc`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000001` | **Ordinal:** `2` | **RVA:** `0x1130` | **Kernel Handler:** `securekernel!IumAwaitSmc`

VTL1 trustlet syscall stub `iumdll!IumAwaitSmc` (SSN `0x08000001`): transitions into `securekernel!IumAwaitSmc` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000001` -> `securekernel!IumAwaitSmc`.
- **Internal Behavior / Modes:** Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumAwaitSmc
```

### `iumdll!IumCreateSecureDevice`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000002` | **Ordinal:** `3` | **RVA:** `0x1140` | **Kernel Handler:** `securekernel!IumCreateSecureDevice`

VTL1 trustlet syscall stub `iumdll!IumCreateSecureDevice` (SSN `0x08000002`): transitions into `securekernel!IumCreateSecureDevice` (`0xABBD0`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000002` -> `securekernel!IumCreateSecureDevice`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextBuffer` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context buffer storage. |
| 1 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumCreateSecureDevice` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCreateSecureDevice
```

### `iumdll!IumCreateSecureSection`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000003` | **Ordinal:** `4` | **RVA:** `0x1150` | **Kernel Handler:** `securekernel!IumCreateSecureSection`

VTL1 trustlet syscall stub `iumdll!IumCreateSecureSection` (SSN `0x08000003`): transitions into `securekernel!IumCreateSecureSection` (`0x468A4`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000003` -> `securekernel!IumCreateSecureSection`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumCreateSecureSection` with VTL1 isolated secure service output data. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumCreateSecureSection` (slot 1). |
| 2 | `optionValueSecondary` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value secondary. |
| 3 | `PageProtection` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying page protection. |
| 4 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 5 | `valueSecondary` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value secondary. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_INVALID_PARAMETER_6`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCreateSecureSection
```

### `iumdll!IumCreateSecureSectionSpecifyPages`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000004` | **Ordinal:** `5` | **RVA:** `0x1160` | **Kernel Handler:** `securekernel!IumCreateSecureSectionSpecifyPages`

VTL1 trustlet syscall stub `iumdll!IumCreateSecureSectionSpecifyPages` (SSN `0x08000004`): transitions into `securekernel!IumCreateSecureSectionSpecifyPages` (`0x46CF0`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000004` -> `securekernel!IumCreateSecureSectionSpecifyPages`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Acquires synchronization primitive(s): `RtlAcquireSRWLockShared`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumCreateSecureSectionSpecifyPages` with VTL1 isolated secure service output data. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumCreateSecureSectionSpecifyPages` (slot 1). |
| 2 | `BugCheckParameter3` | `struct _RTL_BALANCED_NODE*` | `in` | `8/4B` | Pointer (`struct _RTL_BALANCED_NODE*`) referencing bug check parameter3 storage. |
| 3 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 4 | `PageProtection` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying page protection. |
| 5 | `valueSecondary` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value secondary. |
| 6 | `valueExtra` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value extra. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_INVALID_PARAMETER_7`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCreateSecureSectionSpecifyPages
```

### `iumdll!IumCrypto`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000005` | **Ordinal:** `6` | **RVA:** `0x1170` | **Kernel Handler:** `securekernel!IumCrypto`

VTL1 trustlet syscall stub `iumdll!IumCrypto` (SSN `0x08000005`): transitions into `securekernel!IumCrypto` (`0xB9AE4`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000005` -> `securekernel!IumCrypto`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumCrypto` (slot 0). |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCrypto
```

### `iumdll!IumDmaMapMemory`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000006` | **Ordinal:** `7` | **RVA:** `0x1180` | **Kernel Handler:** `securekernel!IumDmaMapMemory`

VTL1 trustlet syscall stub `iumdll!IumDmaMapMemory` (SSN `0x08000006`): transitions into `securekernel!IumDmaMapMemory` (`0x7DE84`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000006` -> `securekernel!IumDmaMapMemory`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in, opt` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `hObject2` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object2. |
| 2 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumDmaMapMemory` (slot 2). |
| 3 | `optionValueSecondary` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value secondary. |
| 4 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 5 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumDmaMapMemory` with VTL1 isolated secure service output data. |
| 6 | `Address` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing address storage. |
| 7 | `contextBuffer` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context buffer storage. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_1`, `STATUS_UNSUCCESSFUL`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER_2`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumDmaMapMemory
```

### `iumdll!IumEmitSmc`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000007` | **Ordinal:** `8` | **RVA:** `0x1190` | **Kernel Handler:** `securekernel!IumEmitSmc`

VTL1 trustlet syscall stub `iumdll!IumEmitSmc` (SSN `0x08000007`): transitions into `securekernel!IumEmitSmc` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000007` -> `securekernel!IumEmitSmc`.
- **Internal Behavior / Modes:** Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumEmitSmc
```

### `iumdll!IumFlushSecureSectionBuffers`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000008` | **Ordinal:** `10` | **RVA:** `0x11A0` | **Kernel Handler:** `securekernel!IumFlushSecureSectionBuffers`

VTL1 trustlet syscall stub `iumdll!IumFlushSecureSectionBuffers` (SSN `0x08000008`): transitions into `securekernel!IumFlushSecureSectionBuffers` (`0x474C8`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000008` -> `securekernel!IumFlushSecureSectionBuffers`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `secureOptions` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` VTL1 isolated secure service argument supplied to `IumFlushSecureSectionBuffers` (slot 1). |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_DEVICE_STATE`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumFlushSecureSectionBuffers
```

### `iumdll!IumGetDmaEnabler`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000009` | **Ordinal:** `11` | **RVA:** `0x11B0` | **Kernel Handler:** `securekernel!IumGetDmaEnabler`

VTL1 trustlet syscall stub `iumdll!IumGetDmaEnabler` (SSN `0x08000009`): transitions into `securekernel!IumGetDmaEnabler` (`0x7E32C`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000009` -> `securekernel!IumGetDmaEnabler`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ShvlpHardwareFeatures & 0x80`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumGetDmaEnabler` (slot 1). |
| 2 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumGetDmaEnabler` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_FOUND`, `STATUS_UNSUCCESSFUL`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumGetDmaEnabler
```

### `iumdll!IumGetExposedSecureSection`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000A` | **Ordinal:** `12` | **RVA:** `0x11C0` | **Kernel Handler:** `securekernel!IumGetExposedSecureSection`

VTL1 trustlet syscall stub `iumdll!IumGetExposedSecureSection` (SSN `0x0800000A`): transitions into `securekernel!IumGetExposedSecureSection` (`0x47584`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000A` -> `securekernel!IumGetExposedSecureSection`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumGetExposedSecureSection` with VTL1 isolated secure service output data. |
| 1 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumGetExposedSecureSection
```

### `iumdll!IumGetIdk`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000B` | **Ordinal:** `13` | **RVA:** `0x11D0` | **Kernel Handler:** `securekernel!IumGetIdk`

VTL1 trustlet syscall stub `iumdll!IumGetIdk` (SSN `0x0800000B`): transitions into `securekernel!IumGetIdk` (`0xB9BC8`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000B` -> `securekernel!IumGetIdk`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 1 | `contextBuffer` | `void*` | `inout, opt` | `8/4B` | Pointer (`void*`) referencing context buffer storage. |
| 2 | `Address` | `SIZE_T*` | `out, opt` | `8/4B` | Pointer (`SIZE_T*`) to caller-supplied storage receiving address on output. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_FOUND`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumGetIdk
```

### `iumdll!IumMapSecureIo`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000C` | **Ordinal:** `14` | **RVA:** `0x11E0` | **Kernel Handler:** `securekernel!IumMapSecureIo`

VTL1 trustlet syscall stub `iumdll!IumMapSecureIo` (SSN `0x0800000C`): transitions into `securekernel!IumMapSecureIo` (`0x7A518`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000C` -> `securekernel!IumMapSecureIo`.
- **Internal Behavior / Modes:** Executes 9 conditional branch(es) and 0 loop(s) across ~73 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `secureOptions` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` VTL1 isolated secure service argument supplied to `IumMapSecureIo` (slot 1). |
| 2 | `optionValueSecondary` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value secondary. |
| 3 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 4 | `optionValueExtra` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value extra. |
| 5 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumMapSecureIo` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumMapSecureIo
```

### `iumdll!IumOpenCurrentExtension`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000D` | **Ordinal:** `15` | **RVA:** `0x11F0` | **Kernel Handler:** `securekernel!IumOpenCurrentExtension`

VTL1 trustlet syscall stub `iumdll!IumOpenCurrentExtension` (SSN `0x0800000D`): transitions into `securekernel!IumOpenCurrentExtension` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000D` -> `securekernel!IumOpenCurrentExtension`.
- **Internal Behavior / Modes:** Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumOpenCurrentExtension
```

### `iumdll!IumOpenSecureSection`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000E` | **Ordinal:** `16` | **RVA:** `0x1200` | **Kernel Handler:** `securekernel!IumOpenSecureSection`

VTL1 trustlet syscall stub `iumdll!IumOpenSecureSection` (SSN `0x0800000E`): transitions into `securekernel!IumOpenSecureSection` (`0x47678`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000E` -> `securekernel!IumOpenSecureSection`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumOpenSecureSection` with VTL1 isolated secure service output data. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumOpenSecureSection` (slot 1). |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumOpenSecureSection
```

### `iumdll!IumPostMailbox`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000F` | **Ordinal:** `17` | **RVA:** `0x1210` | **Kernel Handler:** `securekernel!IumPostMailbox`

VTL1 trustlet syscall stub `iumdll!IumPostMailbox` (SSN `0x0800000F`): transitions into `securekernel!IumPostMailbox` (`0xA8CC0`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000F` -> `securekernel!IumPostMailbox`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 1 | `Src` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying src input data. |
| 2 | `Size` | `size_t` | `in` | `4/4B` | Count or size value (`size_t`) specifying the extent of size. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_PORT_MESSAGE_TOO_LONG`, `STATUS_NO_SUCH_MEMBER`, `STATUS_NOT_SUPPORTED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_DEVICE_BUSY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumPostMailbox
```

### `iumdll!IumProtectSecureIo`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000010` | **Ordinal:** `18` | **RVA:** `0x1220` | **Kernel Handler:** `securekernel!IumProtectSecureIo`

VTL1 trustlet syscall stub `iumdll!IumProtectSecureIo` (SSN `0x08000010`): transitions into `securekernel!IumProtectSecureIo` (`0x7A6B4`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000010` -> `securekernel!IumProtectSecureIo`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureOutput64` | `ULONGLONG*` | `out` | `8/4B` | Writable `ULONGLONG*` destination populated by `IumProtectSecureIo` with VTL1 isolated secure service output data. |
| 1 | `pValue` | `const ULONGLONG*` | `in` | `8/4B` | Read-only pointer (`const ULONGLONG*`) supplying value input data. |
| 2 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER_3`, `STATUS_ACCESS_DENIED`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumProtectSecureIo
```

### `iumdll!IumQuerySecureDeviceInformation`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000011` | **Ordinal:** `19` | **RVA:** `0x1230` | **Kernel Handler:** `securekernel!IumQuerySecureDeviceInformation`

VTL1 trustlet syscall stub `iumdll!IumQuerySecureDeviceInformation` (SSN `0x08000011`): transitions into `securekernel!IumQuerySecureDeviceInformation` (`0xABD14`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000011` -> `securekernel!IumQuerySecureDeviceInformation`.
- **Internal Behavior / Modes:** Dispatches `switch (a2)` across 4 case(s) (incl. `1`, `2`, `3`, `4`); Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 2 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumQuerySecureDeviceInformation` with VTL1 isolated secure service output data. |
| 3 | `Address` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing address storage. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumQuerySecureDeviceInformation
```

### `iumdll!IumSecureStorageGet`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000012` | **Ordinal:** `20` | **RVA:** `0x1240` | **Kernel Handler:** `securekernel!IumSecureStorageGet`

VTL1 trustlet syscall stub `iumdll!IumSecureStorageGet` (SSN `0x08000012`): transitions into `securekernel!IumSecureStorageGet` (`0xB3394`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000012` -> `securekernel!IumSecureStorageGet`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 1 | `Address` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing address storage. |
| 2 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `IumSecureStorageGet` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSecureStorageGet
```

### `iumdll!IumSecureStoragePut`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000013` | **Ordinal:** `21` | **RVA:** `0x1250` | **Kernel Handler:** `securekernel!IumSecureStoragePut`

VTL1 trustlet syscall stub `iumdll!IumSecureStoragePut` (SSN `0x08000013`): transitions into `securekernel!IumSecureStoragePut` (`0xB34BC`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000013` -> `securekernel!IumSecureStoragePut`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 1 | `Src` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying src input data. |
| 2 | `secureOptions` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` VTL1 isolated secure service argument supplied to `IumSecureStoragePut` (slot 2). |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSecureStoragePut
```

### `iumdll!IumSetDmaTargetProperties`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000014` | **Ordinal:** `22` | **RVA:** `0x1260` | **Kernel Handler:** `securekernel!IumSetDmaTargetProperties`

VTL1 trustlet syscall stub `iumdll!IumSetDmaTargetProperties` (SSN `0x08000014`): transitions into `securekernel!IumSetDmaTargetProperties` (`0xAB038`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000014` -> `securekernel!IumSetDmaTargetProperties`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `IumSetDmaTargetProperties` (slot 1). |
| 2 | `value` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying value. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSetDmaTargetProperties
```

### `iumdll!IumSetPolicyExtension`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000015` | **Ordinal:** `23` | **RVA:** `0x1270` | **Kernel Handler:** `securekernel!IumSetPolicyExtension`

VTL1 trustlet syscall stub `iumdll!IumSetPolicyExtension` (SSN `0x08000015`): transitions into `securekernel!IumSetPolicyExtension` (`0xA8E5C`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000015` -> `securekernel!IumSetPolicyExtension`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `pPcr & 0x1600`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` VTL1 isolated secure service argument supplied to `IumSetPolicyExtension` (slot 0). |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_SUPPORTED`, `STATUS_ALREADY_COMPLETE`, `STATUS_NOT_FOUND`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSetPolicyExtension
```

### `iumdll!IumUnmapSecureIo`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000016` | **Ordinal:** `24` | **RVA:** `0x1280` | **Kernel Handler:** `securekernel!IumUnmapSecureIo`

VTL1 trustlet syscall stub `iumdll!IumUnmapSecureIo` (SSN `0x08000016`): transitions into `securekernel!IumUnmapSecureIo` (`0x7AA94`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000016` -> `securekernel!IumUnmapSecureIo`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` VTL1 isolated secure service argument supplied to `IumUnmapSecureIo` (slot 0). |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumUnmapSecureIo
```

### `iumdll!IumUpdateSecureDeviceState`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000017` | **Ordinal:** `25` | **RVA:** `0x1290` | **Kernel Handler:** `securekernel!IumUpdateSecureDeviceState`

VTL1 trustlet syscall stub `iumdll!IumUpdateSecureDeviceState` (SSN `0x08000017`): transitions into `securekernel!IumUpdateSecureDeviceState` (`0xABB48`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000017` -> `securekernel!IumUpdateSecureDeviceState`.
- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~37 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `HANDLE` | `in` | `8/4B` | Handle (`HANDLE`) identifying the target object. |
| 1 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_DEVICE_STATE`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumUpdateSecureDeviceState
```

### `iumdll!IumEnclaveUsesAttestedKeys`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000018` | **Ordinal:** `9` | **RVA:** `0x12A0` | **Kernel Handler:** `securekernel!IumEnclaveUsesAttestedKeys`

VTL1 trustlet syscall stub `iumdll!IumEnclaveUsesAttestedKeys` (SSN `0x08000018`): transitions into `securekernel!IumEnclaveUsesAttestedKeys` (`0xAC758`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000018` -> `securekernel!IumEnclaveUsesAttestedKeys`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumEnclaveUsesAttestedKeys
```

### `iumbase!AssignMemoryToSocDomain`

**Kind:** `Vtl1Export` | **Ordinal:** `1` | **RVA:** `0x12C0`

VTL1 trustlet base runtime export `iumbase!AssignMemoryToSocDomain` (PDB-verified, arity `7`), delegates to `iumdll!IumAssignMemoryToSocDomain`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumAssignMemoryToSocDomain`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `AssignMemoryToSocDomain` directly into `IumAssignMemoryToSocDomain` (slot 1) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `AssignMemoryToSocDomain` directly into `IumAssignMemoryToSocDomain` (slot 2) during VTL1 isolated user mode processing. |
| 2 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 3 | `valueSecondary` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value secondary. |
| 4 | `valueExtra` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value extra. |
| 5 | `valueAlt` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value alt. |
| 6 | `valueAux` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value aux. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: AssignMemoryToSocDomain
```

### `iumbase!AwaitSmc`

**Kind:** `Vtl1Export` | **Ordinal:** `2` | **RVA:** `0x1340`

VTL1 trustlet base runtime export `iumbase!AwaitSmc` (PDB-verified, arity `0`), delegates to `iumdll!IumAwaitSmc`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumAwaitSmc`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: AwaitSmc
```

### `iumbase!CreateSecureDevice`

**Kind:** `Vtl1Export` | **Ordinal:** `3` | **RVA:** `0x1380`

VTL1 trustlet base runtime export `iumbase!CreateSecureDevice` (PDB-verified, arity `1`), delegates to `iumdll!IumCreateSecureDevice`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCreateSecureDevice`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `CreateSecureDevice` directly into `IumCreateSecureDevice` (slot 0) during VTL1 isolated user mode processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: CreateSecureDevice
```

### `iumbase!CreateSecureSection`

**Kind:** `Vtl1Export` | **Ordinal:** `4` | **RVA:** `0x13D0`

VTL1 trustlet base runtime export `iumbase!CreateSecureSection` (PDB-verified, arity `5`), delegates to `iumdll!IumCreateSecureSection`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCreateSecureSection`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `CreateSecureSection` directly into `IumCreateSecureSection` (slot 1) during VTL1 isolated user mode processing. |
| 1 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 2 | `valueSecondary` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value secondary. |
| 3 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `CreateSecureSection` directly into `IumCreateSecureSection` (slot 2) during VTL1 isolated user mode processing. |
| 4 | `valueExtra` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value extra. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_INVALID_PARAMETER_6`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: CreateSecureSection
```

### `iumbase!CreateSecureSectionSpecifyPages`

**Kind:** `Vtl1Export` | **Ordinal:** `5` | **RVA:** `0x1430`

VTL1 trustlet base runtime export `iumbase!CreateSecureSectionSpecifyPages` (PDB-verified, arity `6`), delegates to `iumdll!IumCreateSecureSectionSpecifyPages`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCreateSecureSectionSpecifyPages`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Acquires synchronization primitive(s): `RtlAcquireSRWLockShared`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `CreateSecureSectionSpecifyPages` directly into `IumCreateSecureSectionSpecifyPages` (slot 1) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `CreateSecureSectionSpecifyPages` directly into `IumCreateSecureSectionSpecifyPages` (slot 2) during VTL1 isolated user mode processing. |
| 2 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 3 | `valueSecondary` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value secondary. |
| 4 | `valueExtra` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value extra. |
| 5 | `valueAlt` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value alt. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_INVALID_PARAMETER_7`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: CreateSecureSectionSpecifyPages
```

### `iumbase!DecryptData`

**Kind:** `Vtl1Export` | **Ordinal:** `6` | **RVA:** `0x14A0`

VTL1 trustlet base runtime export `iumbase!DecryptData` (PDB-verified, arity `6`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `DecryptData` in security descriptor, token, or audit; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `DecryptData` in security descriptor, token, or audit; callers should pass zero for calling-convention compatibility. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |
| 4 | `securityOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `DecryptData` with security descriptor, token, or audit output data. |
| 5 | `securityValueOut` | `UINT32*` | `out` | `8/4B` | Writable `UINT32*` destination populated by `DecryptData` with security descriptor, token, or audit output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: DecryptData
```

### `iumbase!DecryptISKBoundData`

**Kind:** `Vtl1Export` | **Ordinal:** `7` | **RVA:** `0x1570`

VTL1 trustlet base runtime export `iumbase!DecryptISKBoundData` (PDB-verified, arity `5`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `DecryptISKBoundData` in security descriptor, token, or audit; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `DecryptISKBoundData` in security descriptor, token, or audit; callers should pass zero for calling-convention compatibility. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |
| 4 | `securityOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `DecryptISKBoundData` with security descriptor, token, or audit output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: DecryptISKBoundData
```

### `iumbase!DmaMapMemory`

**Kind:** `Vtl1Export` | **Ordinal:** `8` | **RVA:** `0x1620`

VTL1 trustlet base runtime export `iumbase!DmaMapMemory` (PDB-verified, arity `7`), delegates to `iumdll!IumDmaMapMemory`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumDmaMapMemory`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution; Validates writable user-mode buffer via `ProbeForWrite`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `DmaMapMemory` directly into `IumDmaMapMemory` (slot 0) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `DmaMapMemory` directly into `IumDmaMapMemory` (slot 1) during VTL1 isolated user mode processing. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |
| 4 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 5 | `optionValueAlt` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value alt. |
| 6 | `optionValueAux` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value aux. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER_1`, `STATUS_UNSUCCESSFUL`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER_2`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: DmaMapMemory
```

### `iumbase!EmitSmc`

**Kind:** `Vtl1Export` | **Ordinal:** `9` | **RVA:** `0x16D0`

VTL1 trustlet base runtime export `iumbase!EmitSmc` (PDB-verified, arity `0`), delegates to `iumdll!IumEmitSmc`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumEmitSmc`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: EmitSmc
```

### `iumbase!EncryptData`

**Kind:** `Vtl1Export` | **Ordinal:** `10` | **RVA:** `0x1710`

VTL1 trustlet base runtime export `iumbase!EncryptData` (PDB-verified, arity `8`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `EncryptData` in security descriptor, token, or audit; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `EncryptData` in security descriptor, token, or audit; callers should pass zero for calling-convention compatibility. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |
| 4 | `optionValueAlt` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value alt. |
| 5 | `optionValueAux` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value aux. |
| 6 | `securityOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `EncryptData` with security descriptor, token, or audit output data. |
| 7 | `value` | `USHORT` | `in` | `2/2B` | Value parameter (`USHORT`) specifying value. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: EncryptData
```

### `iumbase!FlushSecureSectionBuffers`

**Kind:** `Vtl1Export` | **Ordinal:** `11` | **RVA:** `0x17E0`

VTL1 trustlet base runtime export `iumbase!FlushSecureSectionBuffers` (PDB-verified, arity `0`), delegates to `iumdll!IumFlushSecureSectionBuffers`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumFlushSecureSectionBuffers`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_DEVICE_STATE`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: FlushSecureSectionBuffers
```

### `iumbase!GetDmaEnabler`

**Kind:** `Vtl1Export` | **Ordinal:** `12` | **RVA:** `0x1820`

VTL1 trustlet base runtime export `iumbase!GetDmaEnabler` (PDB-verified, arity `2`), delegates to `iumdll!IumGetDmaEnabler`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumGetDmaEnabler`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution; Checks flag/bitmask branch(es): `ShvlpHardwareFeatures & 0x80`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `GetDmaEnabler` directly into `IumGetDmaEnabler` (slot 0) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `GetDmaEnabler` directly into `IumGetDmaEnabler` (slot 1) during VTL1 isolated user mode processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_FOUND`, `STATUS_UNSUCCESSFUL`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetDmaEnabler
```

### `iumbase!GetExposedSecureSection`

**Kind:** `Vtl1Export` | **Ordinal:** `13` | **RVA:** `0x1890`

VTL1 trustlet base runtime export `iumbase!GetExposedSecureSection` (PDB-verified, arity `1`), delegates to `iumdll!IumGetExposedSecureSection`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumGetExposedSecureSection`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `GetExposedSecureSection` directly into `IumGetExposedSecureSection` (slot 1) during VTL1 isolated user mode processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetExposedSecureSection
```

### `iumbase!GetFipsModeFromIumKernelState`

**Kind:** `Vtl1Export` | **Ordinal:** `14` | **RVA:** `0x18E0`

VTL1 trustlet base runtime export `iumbase!GetFipsModeFromIumKernelState` (PDB-verified, arity `1`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated user mode argument supplied to `GetFipsModeFromIumKernelState` (slot 0). |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetFipsModeFromIumKernelState
```

### `iumbase!GetSecureIdentityKey`

**Kind:** `Vtl1Export` | **Ordinal:** `15` | **RVA:** `0x1980`

VTL1 trustlet base runtime export `iumbase!GetSecureIdentityKey` (PDB-verified, arity `2`), delegates to `iumdll!IumGetIdk`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumGetIdk`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `GetSecureIdentityKey` directly into `IumGetIdk` (slot 1) during VTL1 isolated user mode processing. |
| 1 | `secureIdentityKey` | `INT64*` | `out` | `8/4B` | Writable `INT64*` destination populated by `GetSecureIdentityKey` with VTL1 isolated user mode output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_FOUND`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSecureIdentityKey
```

### `iumbase!GetSecureIdentitySigningKey`

**Kind:** `Vtl1Export` | **Ordinal:** `16` | **RVA:** `0x1A00`

VTL1 trustlet base runtime export `iumbase!GetSecureIdentitySigningKey` (PDB-verified, arity `2`), delegates to `iumdll!IumGetIdk`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumGetIdk`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `GetSecureIdentitySigningKey` directly into `IumGetIdk` (slot 1) during VTL1 isolated user mode processing. |
| 1 | `secureIdentitySigningKey` | `INT64*` | `out` | `8/4B` | Writable `INT64*` destination populated by `GetSecureIdentitySigningKey` with VTL1 isolated user mode output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_FOUND`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSecureIdentitySigningKey
```

### `iumbase!GetSeedFromIumKernelState`

**Kind:** `Vtl1Export` | **Ordinal:** `17` | **RVA:** `0x1A80`

VTL1 trustlet base runtime export `iumbase!GetSeedFromIumKernelState` (PDB-verified, arity `3`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `GetSeedFromIumKernelState` in VTL1 isolated user mode; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `GetSeedFromIumKernelState` in VTL1 isolated user mode; callers should pass zero for calling-convention compatibility. |
| 2 | `seed` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `GetSeedFromIumKernelState` with VTL1 isolated user mode output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSeedFromIumKernelState
```

### `iumbase!GetSignedReport`

**Kind:** `Vtl1Export` | **Ordinal:** `18` | **RVA:** `0x1B50`

VTL1 trustlet base runtime export `iumbase!GetSignedReport` (PDB-verified, arity `9`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 1 | `valueSecondary` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value secondary. |
| 2 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `GetSignedReport` in VTL1 isolated user mode; callers should pass zero for calling-convention compatibility. |
| 3 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 4 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |
| 5 | `optionValueAlt` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value alt. |
| 6 | `optionValueAux` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value aux. |
| 7 | `signedReport` | `INT64*` | `out` | `8/4B` | Writable `INT64*` destination populated by `GetSignedReport` with VTL1 isolated user mode output data. |
| 8 | `valueExtra` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value extra. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSignedReport
```

### `iumbase!GetTaggedData`

**Kind:** `Vtl1Export` | **Ordinal:** `19` | **RVA:** `0x1C50`

VTL1 trustlet base runtime export `iumbase!GetTaggedData` (PDB-verified, arity `1`).

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `GetTaggedData` to read VTL1 isolated user mode fields. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetTaggedData
```

### `iumbase!GetTaggedDataSize`

**Kind:** `Vtl1Export` | **Ordinal:** `20` | **RVA:** `0x1C60`

VTL1 trustlet base runtime export `iumbase!GetTaggedDataSize` (PDB-verified, arity `1`).

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `GetTaggedDataSize` to read VTL1 isolated user mode fields. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetTaggedDataSize
```

### `iumbase!GetTpmBindingInfo`

**Kind:** `Vtl1Export` | **Ordinal:** `21` | **RVA:** `0x1C70`

VTL1 trustlet base runtime export `iumbase!GetTpmBindingInfo` (PDB-verified, arity `2`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `GetTpmBindingInfo` in VTL1 isolated user mode; callers should pass zero for calling-convention compatibility. |
| 1 | `tpmBindingInfo` | `INT64*` | `out` | `8/4B` | Writable `INT64*` destination populated by `GetTpmBindingInfo` with VTL1 isolated user mode output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetTpmBindingInfo
```

### `iumbase!IsSecureProcess`

**Kind:** `Vtl1Export` | **Ordinal:** `22` | **RVA:** `0x1D20`

VTL1 trustlet base runtime export `iumbase!IsSecureProcess` (PDB-verified, arity `0`).

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`).

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: IsSecureProcess
```

### `iumbase!MapSecureIo`

**Kind:** `Vtl1Export` | **Ordinal:** `23` | **RVA:** `0x1D40`

VTL1 trustlet base runtime export `iumbase!MapSecureIo` (PDB-verified, arity `5`), delegates to `iumdll!IumMapSecureIo`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumMapSecureIo`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Executes 9 conditional branch(es) and 0 loop(s) across ~73 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `MapSecureIo` directly into `IumMapSecureIo` (slot 0) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `MapSecureIo` directly into `IumMapSecureIo` (slot 1) during VTL1 isolated user mode processing. |
| 2 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 3 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 4 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: MapSecureIo
```

### `iumbase!OpenCurrentExtension`

**Kind:** `Vtl1Export` | **Ordinal:** `24` | **RVA:** `0x1DA0`

VTL1 trustlet base runtime export `iumbase!OpenCurrentExtension` (PDB-verified, arity `0`), delegates to `iumdll!IumOpenCurrentExtension`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumOpenCurrentExtension`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Trivial constant-return stub returning `STATUS_NOT_IMPLEMENTED`.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_IMPLEMENTED`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: OpenCurrentExtension
```

### `iumbase!OpenSecureSection`

**Kind:** `Vtl1Export` | **Ordinal:** `25` | **RVA:** `0x1DF0`

VTL1 trustlet base runtime export `iumbase!OpenSecureSection` (PDB-verified, arity `1`), delegates to `iumdll!IumOpenSecureSection`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumOpenSecureSection`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `OpenSecureSection` directly into `IumOpenSecureSection` (slot 1) during VTL1 isolated user mode processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: OpenSecureSection
```

### `iumbase!PostMailbox`

**Kind:** `Vtl1Export` | **Ordinal:** `26` | **RVA:** `0x1E40`

VTL1 trustlet base runtime export `iumbase!PostMailbox` (PDB-verified, arity `0`), delegates to `iumdll!IumPostMailbox`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumPostMailbox`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_PORT_MESSAGE_TOO_LONG`, `STATUS_NO_SUCH_MEMBER`, `STATUS_NOT_SUPPORTED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_DEVICE_BUSY`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: PostMailbox
```

### `iumbase!ProtectSecureIo`

**Kind:** `Vtl1Export` | **Ordinal:** `27` | **RVA:** `0x1E90`

VTL1 trustlet base runtime export `iumbase!ProtectSecureIo` (PDB-verified, arity `2`), delegates to `iumdll!IumProtectSecureIo`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumProtectSecureIo`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated user mode argument supplied to `ProtectSecureIo` (slot 0). |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated user mode argument supplied to `ProtectSecureIo` (slot 1). |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER_3`, `STATUS_ACCESS_DENIED`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: ProtectSecureIo
```

### `iumbase!QuerySecureDeviceInformation`

**Kind:** `Vtl1Export` | **Ordinal:** `28` | **RVA:** `0x1EE0`

VTL1 trustlet base runtime export `iumbase!QuerySecureDeviceInformation` (PDB-verified, arity `3`), delegates to `iumdll!IumQuerySecureDeviceInformation`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumQuerySecureDeviceInformation`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution; Dispatches `switch (a2)` across 4 case(s) (incl. `1`, `2`, `3`, `4`).

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `QuerySecureDeviceInformation` directly into `IumQuerySecureDeviceInformation` (slot 0) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `QuerySecureDeviceInformation` directly into `IumQuerySecureDeviceInformation` (slot 1) during VTL1 isolated user mode processing. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: QuerySecureDeviceInformation
```

### `iumbase!SecureProcessUsesAttestedKeys`

**Kind:** `Vtl1Export` | **Ordinal:** `29` | **RVA:** `0x1F40`

VTL1 trustlet base runtime export `iumbase!SecureProcessUsesAttestedKeys` (PDB-verified, arity `0`), delegates to `iumdll!IumEnclaveUsesAttestedKeys`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumEnclaveUsesAttestedKeys`; Straight-line execution (~7 decompiled lines, zero internal branches); Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SecureProcessUsesAttestedKeys
```

### `iumbase!SecureStorageGet`

**Kind:** `Vtl1Export` | **Ordinal:** `30` | **RVA:** `0x1F60`

VTL1 trustlet base runtime export `iumbase!SecureStorageGet` (PDB-verified, arity `0`), delegates to `iumdll!IumSecureStorageGet`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumSecureStorageGet`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SecureStorageGet
```

### `iumbase!SecureStoragePut`

**Kind:** `Vtl1Export` | **Ordinal:** `31` | **RVA:** `0x1FB0`

VTL1 trustlet base runtime export `iumbase!SecureStoragePut` (PDB-verified, arity `0`), delegates to `iumdll!IumSecureStoragePut`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumSecureStoragePut`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SecureStoragePut
```

### `iumbase!SetDmaTargetProperties`

**Kind:** `Vtl1Export` | **Ordinal:** `32` | **RVA:** `0x2000`

VTL1 trustlet base runtime export `iumbase!SetDmaTargetProperties` (PDB-verified, arity `2`), delegates to `iumdll!IumSetDmaTargetProperties`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumSetDmaTargetProperties`; Maps `NTSTATUS` to Win32 error code via `RtlNtStatusToDosError`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SetDmaTargetProperties` directly into `IumSetDmaTargetProperties` (slot 0) during VTL1 isolated user mode processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated user mode argument supplied to `SetDmaTargetProperties` (slot 1). |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SetDmaTargetProperties
```

### `iumbase!SetPolicyExtension`

**Kind:** `Vtl1Export` | **Ordinal:** `33` | **RVA:** `0x2060`

VTL1 trustlet base runtime export `iumbase!SetPolicyExtension` (PDB-verified, arity `0`), delegates to `iumdll!IumSetPolicyExtension`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumSetPolicyExtension`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Checks flag/bitmask branch(es): `pPcr & 0x1600`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_SUPPORTED`, `STATUS_ALREADY_COMPLETE`, `STATUS_NOT_FOUND`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SetPolicyExtension
```

### `iumbase!UnmapSecureIo`

**Kind:** `Vtl1Export` | **Ordinal:** `34` | **RVA:** `0x20A0`

VTL1 trustlet base runtime export `iumbase!UnmapSecureIo` (PDB-verified, arity `0`), delegates to `iumdll!IumUnmapSecureIo`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumUnmapSecureIo`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: UnmapSecureIo
```

### `iumbase!UpdateSecureDeviceState`

**Kind:** `Vtl1Export` | **Ordinal:** `35` | **RVA:** `0x20E0`

VTL1 trustlet base runtime export `iumbase!UpdateSecureDeviceState` (PDB-verified, arity `0`), delegates to `iumdll!IumUpdateSecureDeviceState`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumUpdateSecureDeviceState`; Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Executes 3 conditional branch(es) and 0 loop(s) across ~37 decompiled lines.

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_DEVICE_STATE`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: UpdateSecureDeviceState
```

### `iumbase!VbsVmSysCall`

**Kind:** `Vtl1Export` | **Ordinal:** `36` | **RVA:** `0x2120`

VTL1 trustlet base runtime export `iumbase!VbsVmSysCall` (PDB-verified, arity `5`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `VbsVmSysCall` in VTL1 isolated user mode; callers should pass zero for calling-convention compatibility. |
| 1 | `reservedAbiFieldPrimary` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `VbsVmSysCall` in VTL1 isolated user mode; callers should pass zero for calling-convention compatibility. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `optionValueExtra` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value extra. |
| 4 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `VbsVmSysCall` with VTL1 isolated user mode output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: VbsVmSysCall
```

### `iumbase!VerifyEnclaveAttestationReport`

**Kind:** `Vtl1Export` | **Ordinal:** `37` | **RVA:** `0x21C0`

VTL1 trustlet base runtime export `iumbase!VerifyEnclaveAttestationReport` (PDB-verified, arity `3`), delegates to `iumdll!IumCrypto`.

- **Internal Behavior / Modes:** Delegates to VTL1 trustlet syscall `iumdll!IumCrypto`; Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated user mode argument supplied to `VerifyEnclaveAttestationReport` (slot 1). |
| 2 | `valueSecondary` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `E_INVALIDARG`, `STATUS_SUCCESS`, `STATUS_INVALID_SYSTEM_SERVICE`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: VerifyEnclaveAttestationReport
```

### `iumcrypt!iumCryptEncodeObject`

**Kind:** `Vtl1Export` | **Ordinal:** `1` | **RVA:** `0x84B0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptencodeobject)

The CryptEncodeObject function encodes a structure of the type indicated by the value of the lpszStructType parameter. The use of CryptEncodeObjectEx is recommended as an API that performs the same function with significant performance improvements. (VTL1 trustlet equivalent of `crypt32!CryptEncodeObject`.)

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Type of encoding used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined encoding... |
| 1 | `structType` | `const char*` | `in` | `8/4B` | A pointer to an OID defining the structure type. If the high-order word of the lpszStructType parameter is zero, the low-order word specifies the integer identifier for the type of the specified structure. |
| 2 | `pvStructInfo` | `const void*` | `in` | `8/4B` | A pointer to the structure to be encoded. The structure must be of a type specified by lpszStructType . |
| 3 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the encoded structure. When the buffer that is specified is not large enough to receive the decoded structure, the function sets the ERROR_MORE_DATA code and stores the required buffer size, in bytes, in the variable pointed... |
| 4 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD variable that contains the size, in bytes, of the buffer pointed to by the pbEncoded parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptEncodeObject
```

### `iumcrypt!iumCryptEncodeObjectEx`

**Kind:** `Vtl1Export` | **Ordinal:** `2` | **RVA:** `0x84E0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptencodeobjectex)

The CryptEncodeObjectEx function encodes a structure of the type indicated by the value of the lpszStructType parameter. This function offers a significant performance improvement over CryptEncodeObject by supporting memory allocation with the CRYPT_ENCODE_ALLOC_FLAG value. (VTL1 trustlet equivalent of `crypt32!CryptEncodeObjectEx`.)

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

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
- **Possible Error / Status Codes:** `CRYPT_E_BAD_ENCODE`, `ERROR_FILE_NOT_FOUND`, `ERROR_MORE_DATA`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptEncodeObjectEx
```

### `iumcrypt!iumCryptExportPublicKeyInfoFromBCryptKeyHandle`

**Kind:** `Vtl1Export` | **Ordinal:** `3` | **RVA:** `0x9920` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptexportpublickeyinfofrombcryptkeyhandle)

The CryptExportPublicKeyInfoFromBCryptKeyHandle function exports the public key information associated with a provider's corresponding private key . (VTL1 trustlet equivalent of `crypt32!CryptExportPublicKeyInfoFromBCryptKeyHandle`.)

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hBCryptKey` | `void*` | `in` | `8/4B` | The handle of the key from which to export the public key information. |
| 1 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type to be matched. This value can be a bitwise combination of the currently defined encoding types: X509_ASN_ENCODING PKCS_7_ASN_ENCODING |
| 2 | `pszPublicKeyObjId` | `char*` | `in, opt` | `8/4B` | A pointer to the object identifier (OID) that identifies the installable function to use to export the key. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A DWORD value that indicates how the public key information is exported. |
| 4 | `pvAuxInfo` | `void*` | `in, opt` | `8/4B` | This parameter is reserved for future use and must be set to NULL . |
| 5 | `pInfo` | `void*` | `out, opt` | `8/4B` | A pointer to a CERT_PUBLIC_KEY_INFO structure to receive the public key information to be exported. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 6 | `pcbInfo` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pInfo parameter. When the function returns, the DWORD contains the number of bytes stored in the buffer. |

- **Returns:** The function returns TRUE if it succeeds; otherwise, it returns FALSE .
- **Possible Error / Status Codes:** `E_INVALIDARG`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptExportPublicKeyInfoFromBCryptKeyHandle
```

### `iumcrypt!iumCryptFindOIDInfo`

**Kind:** `Vtl1Export` | **Ordinal:** `4` | **RVA:** `0x8CD0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptfindoidinfo)

The CryptFindOIDInfo function retrieves the first predefined or registered CRYPT_OID_INFO structure that matches a specified key type and key. (VTL1 trustlet equivalent of `crypt32!CryptFindOIDInfo`.)

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwKeyType` | `std::uint32_t` | `in` | `4/4B` | Specifies the key type to use when finding OID information. This parameter can be one of the following key types. |
| 1 | `pvKey` | `void*` | `in` | `8/4B` | The address of a buffer that contains additional search information. This parameter depends on the value of the dwKeyType parameter. For more information, see the table under dwKeyType . |
| 2 | `dwGroupId` | `std::uint32_t` | `in` | `4/4B` | The group identifier to use when finding OID information. Setting this parameter to zero searches all groups according to the dwKeyType parameter. |

- **Returns:** Returns a pointer to a constant structure of type CRYPT_OID_INFO . The returned pointer must not be freed. When the specified key and group is not found, NULL is returned.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_EXISTS`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptFindOIDInfo
```

### `iumcrypt!iumCryptMsgClose`

**Kind:** `Vtl1Export` | **Ordinal:** `5` | **RVA:** `0x6B40` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgclose)

The CryptMsgClose function closes a cryptographic message handle. At each call to this function, the reference count on the message is reduced by one. When the reference count reaches zero, the message is fully released. (VTL1 trustlet equivalent of `crypt32!CryptMsgClose`.)

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of the cryptographic message to be closed. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Status and boundary behavior** Reports Win32 error via SetLastError() on failure.
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgClose
```

### `iumcrypt!iumCryptMsgDuplicate`

**Kind:** `Vtl1Export` | **Ordinal:** `6` | **RVA:** `0x6EF0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgduplicate)

The CryptMsgDuplicate function duplicates a cryptographic message handle by incrementing its reference count . (VTL1 trustlet equivalent of `crypt32!CryptMsgDuplicate`.)

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of the cryptographic message to be duplicated. Duplication is done by incrementing the reference count of the message. A copy of the message is not made. |

- **Returns:** The returned handle is the same as the handle input. A copy of the message is not created. When you have finished using the duplicated message handle, decrease the reference count by calling the CryptMsgClose function.
- **Status and boundary behavior** Reports Win32 error via SetLastError() on failure.
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgDuplicate
```

### `iumcrypt!iumCryptMsgGetParam`

**Kind:** `Vtl1Export` | **Ordinal:** `7` | **RVA:** `0x6F10` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsggetparam)

The CryptMsgGetParam function acquires a message parameter after a cryptographic message has been encoded or decoded. This function is called after the final CryptMsgUpdate call. (VTL1 trustlet equivalent of `crypt32!CryptMsgGetParam`.)

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of a cryptographic message. |
| 1 | `dwParamType` | `std::uint32_t` | `in` | `4/4B` | Indicates the parameter types of data to be retrieved. The type of data to be retrieved determines the type of structure to use for pvData . |
| 2 | `dwIndex` | `std::uint32_t` | `in` | `4/4B` | Index for the parameter being retrieved, where applicable. When a parameter is not being retrieved, this parameter is ignored and is set to zero. |
| 3 | `pvData` | `void*` | `out` | `8/4B` | A pointer to a buffer that receives the data retrieved. The form of this data will vary depending on the value of the dwParamType parameter. |
| 4 | `pcbData` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a variable that specifies the size, in bytes, of the buffer pointed to by the pvData parameter. When the function returns, the variable pointed to by the pcbData parameter contains the number of bytes stored in the buffer. |

- **Returns:** If the function succeeds, the return value is nonzero (TRUE). If the function fails, the return value is zero (FALSE).
- **Possible Error / Status Codes:** `CRYPT_E_ATTRIBUTES_MISSING`, `CRYPT_E_INVALID_INDEX`, `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_NOT_DECRYPTED`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `E_INVALIDARG`, `ERROR_MORE_DATA`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgGetParam
```

### `iumcrypt!iumCryptMsgOpenToEncode`

**Kind:** `Vtl1Export` | **Ordinal:** `8` | **RVA:** `0x7310` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgopentoencode)

The CryptMsgOpenToEncode function opens a cryptographic message for encoding and returns a handle of the opened message. The message remains open until CryptMsgClose is called. (VTL1 trustlet equivalent of `crypt32!CryptMsgOpenToEncode`.)

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwMsgEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. It is always acceptable to specify both the certificate and message encoding types by combining them with a bitwise- OR operation as shown in the following example: X509_ASN_ENCODING \| PKCS_7_ASN_ENCODING Currently defined... |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Currently defined dwFlags are shown in the following table. |
| 2 | `dwMsgType` | `std::uint32_t` | `in` | `4/4B` | Indicates the message type. This must be one of the following values. |
| 3 | `pvMsgEncodeInfo` | `const void*` | `in` | `8/4B` | The address of a structure that contains the encoding information. The type of data depends on the value of the dwMsgType parameter. For details, see dwMsgType . |
| 4 | `pszInnerContentObjID` | `char*` | `in, opt` | `8/4B` | If CryptMsgCalculateEncodedLength is called and the data for CryptMsgUpdate has already been message encoded, the appropriate object identifier (OID) is passed in pszInnerContentObjID . |
| 5 | `pStreamInfo` | `const void*` | `in` | `8/4B` | When streaming is being used, this parameter is the address of a CMSG_STREAM_INFO structure. |

- **Returns:** If the function succeeds, it returns a handle to the opened message. This handle must be closed when it is no longer needed by passing it to the CryptMsgClose function.
- **Possible Error / Status Codes:** `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgOpenToEncode
```

### `iumcrypt!iumCryptMsgUpdate`

**Kind:** `Vtl1Export` | **Ordinal:** `9` | **RVA:** `0x73B0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgupdate)

The CryptMsgUpdate function adds contents to a cryptographic message. The use of this function allows messages to be constructed piece by piece through repetitive calls of CryptMsgUpdate . The added message content is either encoded or decoded depending on whether the message was opened with CryptMsgOpenToEncode or CryptMsgOpenToDecode . (VTL1 trustlet equivalent of `crypt32!CryptMsgUpdate`.)

- **Internal Behavior / Modes:** Reports failure details via thread-local `SetLastError` / `RtlSetLastWin32Error`; Acquires synchronization primitive(s): `EnterCriticalSection`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Cryptographic message handle of the message to be updated. |
| 1 | `pbData` | `const std::uint8_t*` | `in` | `8/4B` | A pointer to the buffer holding the data to be encoded or decoded. |
| 2 | `cbData` | `std::uint32_t` | `in` | `4/4B` | Number of bytes of data in the pbData buffer. |
| 3 | `fFinal` | `std::int32_t` | `in` | `4/4B` | Indicates that the last block of data for encoding or decoding is being processed. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `CRYPT_E_INVALID_MSG_TYPE`, `CRYPT_E_MSG_ERROR`, `CRYPT_E_OID_FORMAT`, `CRYPT_E_UNEXPECTED_ENCODING`, `CRYPT_E_UNKNOWN_ALGO`, `E_INVALIDARG`, `E_OUTOFMEMORY`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgUpdate
```

### `iumcrypt!iumCryptSignAndEncodeCertificate`

**Kind:** `Vtl1Export` | **Ordinal:** `10` | **RVA:** `0x9AB0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptsignandencodecertificate)

The CryptSignAndEncodeCertificate function encodes and signs a certificate, certificate revocation list (CRL), certificate trust list (CTL), or certificate request . (VTL1 trustlet equivalent of `crypt32!CryptSignAndEncodeCertificate`.)

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptProvOrNCryptKey` | `void*` | `in` | `8/4B` | A handle of the cryptographic service provider (CSP) to do the signature. This handle is an HCRYPTPROV handle that has been created by using the CryptAcquireContext function or an NCRYPT_KEY_HANDLE handle that has been created by using the NCryptOpenKey... |
| 1 | `dwKeySpec` | `std::uint32_t` | `in` | `4/4B` | Identifies the private key to use from the provider's container. This must be one of the following values. This parameter is ignored if a CNG key is passed in the hCryptProvOrNCryptKey parameter. |
| 2 | `dwCertEncodingType` | `std::uint32_t` | `in` | `4/4B` | Specifies the encoding type used. This can be the following value. |
| 3 | `structType` | `const char*` | `in` | `8/4B` | A pointer to a null-terminated ANSI string that contains the type of data to be encoded and signed. The following predefined lpszStructType constants are used with encode operations. |
| 4 | `pvStructInfo` | `const void*` | `in` | `8/4B` | The address of a structure that contains the data to be signed and encoded. The format of this structure is determined by the lpszStructType parameter. |
| 5 | `pSignatureAlgorithm` | `const void*` | `in` | `8/4B` | A pointer to a CRYPT_ALGORITHM_IDENTIFIER structure that contains the object identifier (OID) of the signature algorithm and any additional parameters needed. |
| 6 | `pvHashAuxInfo` | `const void*` | `in` | `8/4B` | Reserved. Must be NULL . |
| 7 | `pbEncoded` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer to receive the signed and encoded output. This parameter can be NULL to set the size of this information for memory allocation purposes. For more information, see Retrieving Data of Unknown Length . |
| 8 | `pcbEncoded` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD that contains the size, in bytes, of the buffer pointed to by the pbEncoded parameter. |

- **Returns:** If the function succeeds, the return value is nonzero ( TRUE ). If the function fails, the return value is zero ( FALSE ).
- **Possible Error / Status Codes:** `ERROR_MORE_DATA`, `ERROR_FILE_NOT_FOUND`, `NTE_BAD_ALGID`, `CRYPT_E_BAD_ENCODE`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptSignAndEncodeCertificate
```

### `skci!SkciBuildAttestationReport`

**Kind:** `Vtl1Export` | **Ordinal:** `1` | **RVA:** `0xDF90`

VTL1 Secure Kernel Code Integrity export `skci!SkciBuildAttestationReport` (PDB symbol `SkciBuildAttestationReport`, arity `4`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciBuildAttestationReport` directly into `SkeEnterCriticalRegion` (slot 0) during VTL1 isolated secure service processing. |
| 1 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 2 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciBuildAttestationReport` to read VTL1 isolated secure service fields. |
| 3 | `secureValueOut` | `unsigned int*` | `out` | `8/4B` | Writable `unsigned int*` destination populated by `SkciBuildAttestationReport` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_1`, `STATUS_INTEGER_OVERFLOW`, `STATUS_BUFFER_TOO_SMALL`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciBuildAttestationReport
```

### `skci!SkciCompareSigningLevels`

**Kind:** `Vtl1Export` | **Ordinal:** `2` | **RVA:** `0x43750`

VTL1 Secure Kernel Code Integrity export `skci!SkciCompareSigningLevels` (PDB symbol `CiCompareSigningLevels`, arity `2`).

- **Internal Behavior / Modes:** Straight-line execution (~12 decompiled lines, zero internal branches).

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying value. |
| 1 | `valueSecondary` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciCompareSigningLevels
```

### `skci!SkciCreateCodeCatalog`

**Kind:** `Vtl1Export` | **Ordinal:** `3` | **RVA:** `0xE140`

VTL1 Secure Kernel Code Integrity export `skci!SkciCreateCodeCatalog` (PDB symbol `SkciCreateCodeCatalog`, arity `4`).

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_CiDeveloperMode & 0x8000`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `UINT8*` | `out` | `8/4B` | Pointer (`UINT8*`) to caller-supplied storage receiving output data on output. |
| 1 | `secureLength` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` argument forwarded by `SkciCreateCodeCatalog` directly into `CiVerifyAndAddCatalogToLoadedListWithID` (slot 2) during VTL1 isolated secure service processing. |
| 2 | `largeInteger` | `LARGE_INTEGER` | `in` | `8/8B` | Value parameter (`LARGE_INTEGER`) specifying large integer. |
| 3 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_2`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciCreateCodeCatalog
```

### `skci!SkciCreateSecureImage`

**Kind:** `Vtl1Export` | **Ordinal:** `4` | **RVA:** `0xEBE0`

VTL1 Secure Kernel Code Integrity export `skci!SkciCreateSecureImage` (PDB symbol `SkciCreateSecureImage`, arity `6`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `Src` | `const UCHAR*` | `in` | `8/4B` | Read-only pointer (`const UCHAR*`) supplying src input data. |
| 1 | `flags` | `DWORD` | `in` | `4/4B` | Bitmask or mode selector (`DWORD`) controlling flags behavior. |
| 2 | `value` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying value. |
| 3 | `valueSecondary` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value secondary. |
| 4 | `valueExtra` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value extra. |
| 5 | `secureOutput64` | `INT64*` | `out` | `8/4B` | Writable `INT64*` destination populated by `SkciCreateSecureImage` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_2`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NO_MEMORY`, `STATUS_INVALID_IMAGE_HASH`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciCreateSecureImage
```

### `skci!SkciFinalizeSecureImageHash`

**Kind:** `Vtl1Export` | **Ordinal:** `5` | **RVA:** `0xF290`

VTL1 Secure Kernel Code Integrity export `skci!SkciFinalizeSecureImageHash` (PDB symbol `SkciFinalizeSecureImageHash`, arity `2`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `m128i` | `__m128i*` | `in` | `8/4B` | Pointer (`__m128i*`) referencing m128i storage. |
| 1 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciFinalizeSecureImageHash` to read VTL1 isolated secure service fields. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciFinalizeSecureImageHash
```

### `skci!SkciFinishImageValidation`

**Kind:** `Vtl1Export` | **Ordinal:** `6` | **RVA:** `0xF380`

VTL1 Secure Kernel Code Integrity export `skci!SkciFinishImageValidation` (PDB symbol `SkciFinishImageValidation`, arity `10`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureLength` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciFinishImageValidation` directly into `SkciCleanupImageContextAfterImageValidation` (slot 0) during VTL1 isolated secure service processing. |
| 1 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciFinishImageValidation` directly into `MinCryptGetHashAlgorithmFromWinCertificate` (slot 0) during VTL1 isolated secure service processing. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 4 | `valueSecondary` | `char` | `in` | `1/1B` | Value parameter (`char`) specifying value secondary. |
| 5 | `outputData` | `UINT8*` | `out` | `8/4B` | Pointer (`UINT8*`) to caller-supplied storage receiving output data on output. |
| 6 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | `UINT64*` argument forwarded by `SkciFinishImageValidation` directly into `SkciReturnPolicyInfo` (slot 1) during VTL1 isolated secure service processing. |
| 7 | `outValue64Secondary` | `UINT64*` | `out` | `8/4B` | Pointer (`UINT64*`) to caller-supplied storage receiving out value64 secondary on output. |
| 8 | `secureValueOut` | `unsigned int*` | `out` | `8/4B` | Writable `unsigned int*` destination populated by `SkciFinishImageValidation` with VTL1 isolated secure service output data. |
| 9 | `outValueSecondary` | `UINT32*` | `out` | `8/4B` | Pointer (`UINT32*`) to caller-supplied storage receiving out value secondary on output. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SYSTEM_INTEGRITY_POLICY_VIOLATION`, `STATUS_RETRY`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_IMAGE_HASH`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciFinishImageValidation
```

### `skci!SkciFreeImageContext`

**Kind:** `Vtl1Export` | **Ordinal:** `7` | **RVA:** `0xF9B0`

VTL1 Secure Kernel Code Integrity export `skci!SkciFreeImageContext` (PDB symbol `SkciFreeImageContext`, arity `1`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciFreeImageContext` directly into `SkciCleanupImageContextAfterImageValidation` (slot 0) during VTL1 isolated secure service processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciFreeImageContext
```

### `skci!SkciInitialize`

**Kind:** `Vtl1Export` | **Ordinal:** `8` | **RVA:** `0xDD50`

VTL1 Secure Kernel Code Integrity export `skci!SkciInitialize` (PDB symbol `SkciInitialize`, arity `3`).

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_CiDeveloperMode & 0x800`, `g_CiDeveloperMode & 0x20`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureSubject` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `SkciInitialize` (slot 0). |
| 1 | `secureValueOut` | `int*` | `out` | `8/4B` | `int*` argument forwarded by `SkciInitialize` directly into `CiInitializePolicyFromPolicies` (slot 2) during VTL1 isolated secure service processing. |
| 2 | `outputData` | `UINT8*` | `out` | `8/4B` | Pointer (`UINT8*`) to caller-supplied storage receiving output data on output. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_2`, `STATUS_SECUREBOOT_NOT_ENABLED`, `STATUS_REVISION_MISMATCH`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciInitialize
```

### `skci!SkciMatchHotPatch`

**Kind:** `Vtl1Export` | **Ordinal:** `9` | **RVA:** `0xFB00`

VTL1 Secure Kernel Code Integrity export `skci!SkciMatchHotPatch` (PDB symbol `SkciMatchHotPatch`, arity `4`).

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 1 | `byteCount` | `size_t` | `in` | `4/4B` | Count or size value (`size_t`) specifying the extent of byte count. |
| 2 | `Buf1` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying buf1 input data. |
| 3 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` VTL1 isolated secure service argument supplied to `SkciMatchHotPatch` (slot 3). |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciMatchHotPatch
```

### `skci!SkciQueryImageAttestationData`

**Kind:** `Vtl1Export` | **Ordinal:** `10` | **RVA:** `0xFB50`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryImageAttestationData` (PDB symbol `SkciQueryImageAttestationData`, arity `5`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciQueryImageAttestationData` to read VTL1 isolated secure service fields. |
| 1 | `secureStatePrimary` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciQueryImageAttestationData` to read VTL1 isolated secure service fields. |
| 2 | `pUnicodeString` | `UNICODE_STRING*` | `out, opt` | `8/4B` | Pointer to `UNICODE_STRING` describing the unicode string. |
| 3 | `pUnicodeString2` | `UNICODE_STRING*` | `out, opt` | `8/4B` | Pointer to `UNICODE_STRING` describing the unicode string2. |
| 4 | `secureOutput64` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `SkciQueryImageAttestationData` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_NOT_FOUND`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryImageAttestationData
```

### `skci!SkciQueryImageAuthorID`

**Kind:** `Vtl1Export` | **Ordinal:** `11` | **RVA:** `0xFCD0`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryImageAuthorID` (PDB symbol `SkciQueryImageAuthorID`, arity `2`).

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~11 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciQueryImageAuthorID` to read VTL1 isolated secure service fields. |
| 1 | `AuthorId` | `GUID*` | `out` | `8/4B` | Caller-allocated 16-byte `GUID` receiving the code-integrity image author identifier queried by `SkciQueryImageAuthorID`. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryImageAuthorID
```

### `skci!SkciQueryImageUniqueID`

**Kind:** `Vtl1Export` | **Ordinal:** `12` | **RVA:** `0xFD00`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryImageUniqueID` (PDB symbol `SkciQueryImageUniqueID`, arity `2`).

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~11 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciQueryImageUniqueID` to read VTL1 isolated secure service fields. |
| 1 | `UniqueId` | `GUID*` | `out` | `8/4B` | Caller-allocated 16-byte `GUID` receiving the unique code-integrity image identifier queried by `SkciQueryImageUniqueID`. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryImageUniqueID
```

### `skci!SkciQueryInformation`

**Kind:** `Vtl1Export` | **Ordinal:** `13` | **RVA:** `0x47B60`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryInformation` (PDB symbol `SkciQueryInformation`, arity `4`).

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_CiDeveloperMode & 0x40`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureTarget` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciQueryInformation` directly into `SkeEnterCriticalRegion` (slot 0) during VTL1 isolated secure service processing. |
| 1 | `secureOutput64` | `size_t*` | `out` | `8/4B` | `size_t*` argument forwarded by `SkciQueryInformation` directly into `SIPolicyGetSerializedPolicies` (slot 3) during VTL1 isolated secure service processing. |
| 2 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 3 | `secureValueOut` | `unsigned int*` | `out` | `8/4B` | Writable `unsigned int*` destination populated by `SkciQueryInformation` with VTL1 isolated secure service output data. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_INFO_CLASS`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryInformation
```

### `skci!SkciSetCodeIntegrityPolicy`

**Kind:** `Vtl1Export` | **Ordinal:** `14` | **RVA:** `0x48000`

VTL1 Secure Kernel Code Integrity export `skci!SkciSetCodeIntegrityPolicy` (PDB symbol `SkciSetCodeIntegrityPolicy`, arity `3`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 1 | `secureValueOut` | `unsigned int*` | `out` | `8/4B` | `unsigned int*` argument forwarded by `SkciSetCodeIntegrityPolicy` directly into `CiDeserializePolicyFileData` (slot 0) during VTL1 isolated secure service processing. |
| 2 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciSetCodeIntegrityPolicy` directly into `CiValidateAndSetRevocationList` (slot 1) during VTL1 isolated secure service processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciSetCodeIntegrityPolicy
```

### `skci!SkciTransferVersionResource`

**Kind:** `Vtl1Export` | **Ordinal:** `15` | **RVA:** `0xFE30`

VTL1 Secure Kernel Code Integrity export `skci!SkciTransferVersionResource` (PDB symbol `SkciTransferVersionResource`, arity `7`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciTransferVersionResource` to read VTL1 isolated secure service fields. |
| 1 | `value` | `int` | `in` | `4/4B` | Value parameter (`int`) specifying value. |
| 2 | `inputBytes` | `const UCHAR*` | `in` | `8/4B` | Read-only pointer (`const UCHAR*`) supplying input bytes input data. |
| 3 | `byteCount` | `size_t` | `in` | `4/4B` | Count or size value (`size_t`) specifying the extent of byte count. |
| 4 | `secureOptions` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` VTL1 isolated secure service argument supplied to `SkciTransferVersionResource` (slot 4). |
| 5 | `valueSecondary` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value secondary. |
| 6 | `optionValueSecondary` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_DEVICE_STATE`, `STATUS_INVALID_PARAMETER_5`, `STATUS_INVALID_PARAMETER_2`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER_7`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`, `STATUS_SYSTEM_INTEGRITY_POLICY_VIOLATION`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciTransferVersionResource
```

### `skci!SkciValidateAmeCertChain`

**Kind:** `Vtl1Export` | **Ordinal:** `16` | **RVA:** `0xE2D0`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateAmeCertChain` (PDB symbol `SkciValidateAmeCertChain`, arity `4`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `UINT8*` | `out` | `8/4B` | Pointer (`UINT8*`) to caller-supplied storage receiving output data on output. |
| 1 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 2 | `rsaBlob` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `SkciValidateAmeCertChain` with VTL1 isolated secure service output data. |
| 3 | `secureOptions` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciValidateAmeCertChain` directly into `SkcipBuildCertificateChain` (slot 3) during VTL1 isolated secure service processing. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_IMAGE_HASH`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateAmeCertChain
```

### `skci!SkciValidateCertChain`

**Kind:** `Vtl1Export` | **Ordinal:** `17` | **RVA:** `0xE450`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateCertChain` (PDB symbol `SkciValidateCertChain`, arity `6`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outputData` | `UINT8*` | `out` | `8/4B` | Pointer (`UINT8*`) to caller-supplied storage receiving output data on output. |
| 1 | `value` | `unsigned int` | `in` | `4/4B` | Value parameter (`unsigned int`) specifying value. |
| 2 | `String1` | `const UNICODE_STRING*` | `in, opt` | `8/4B` | Read-only pointer (`const UNICODE_STRING*`) supplying string1 input data. |
| 3 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` argument forwarded by `SkciValidateCertChain` directly into `SkcipBuildCertificateChain` (slot 3) during VTL1 isolated secure service processing. |
| 4 | `rsaBlob` | `UINT64*` | `out` | `8/4B` | Writable `UINT64*` destination populated by `SkciValidateCertChain` with VTL1 isolated secure service output data. |
| 5 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER_5`, `STATUS_INVALID_PARAMETER_6`, `STATUS_INVALID_IMAGE_HASH`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateCertChain
```

### `skci!SkciValidateDynamicCodePages`

**Kind:** `Vtl1Export` | **Ordinal:** `18` | **RVA:** `0x10260`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateDynamicCodePages` (PDB symbol `SkciValidateDynamicCodePages`, arity `4`).

- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~14 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `m128i` | `__m128i*` | `in` | `8/4B` | Pointer (`__m128i*`) referencing m128i storage. |
| 1 | `__int64` | `ULONGLONG` | `in, opt` | `8/8B` | `ULONGLONG` argument forwarded by `SkciValidateDynamicCodePages` directly into `CiValidateFullImagePages` (slot 1) during VTL1 isolated secure service processing. |
| 2 | `optionValueSecondary` | `INT64` | `in, opt` | `8/8B` | Value parameter (`INT64`) specifying option value secondary. |
| 3 | `optionValueExtra` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value extra. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_VALID_IMAGE_HASH`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateDynamicCodePages
```

### `skci!SkciValidateImageData`

**Kind:** `Vtl1Export` | **Ordinal:** `19` | **RVA:** `0x102B0`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateImageData` (PDB symbol `SkciValidateImageData`, arity `5`).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `secureState` | `INT64` | `in, opt` | `8/8B` | `INT64` structure address dereferenced by `SkciValidateImageData` to read VTL1 isolated secure service fields. |
| 1 | `inputBytes` | `const UCHAR*` | `in` | `8/4B` | Read-only pointer (`const UCHAR*`) supplying input bytes input data. |
| 2 | `byteCount` | `size_t` | `in` | `4/4B` | Count or size value (`size_t`) specifying the extent of byte count. |
| 3 | `reservedAbiField` | `INT64` | `in, opt` | `8/8B` | Reserved `INT64` ABI slot not read by `SkciValidateImageData` in VTL1 isolated secure service; callers should pass zero for calling-convention compatibility. |
| 4 | `optionValueSecondary` | `ULONGLONG` | `in, opt` | `8/8B` | Value parameter (`ULONGLONG`) specifying option value secondary. |

- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_3`, `STATUS_INVALID_PARAMETER_5`, `STATUS_NOT_SUPPORTED`, `STATUS_SECTION_NOT_EXTENDED`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateImageData
```
