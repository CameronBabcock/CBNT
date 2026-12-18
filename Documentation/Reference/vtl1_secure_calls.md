# CBNT VTL1 Secure Calls & Syscalls Reference (`NtSecureCalls.h`)

VSM/VTL1 `securekernel.exe` cross-VTL secure calls (`164`) and `IumpCompactServiceTable` trustlet syscalls (`62`).

**Total Documented Entries:** `226` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `securekernel!SecureCallInitSystem`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0001` | **RVA:** `0xAF6F4` | **Kernel Handler:** `securekernel!securekernel!SkInitSystem`

VTL0-to-VTL1 secure call `SecureCallInitSystem` (service `0x0001`) transitions across `HvCallVtlCall` to initialize system via `securekernel!SkInitSystem`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0001`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkInitSystem`, `securekernel!SkCheckHibernationSupport`, `securekernel!SkWritePerfTraceEntry`; Dispatches `switch (a1)` across 3 case(s) (incl. `0`, `3`, `4`); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpIumPhase4Initialize`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0001` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_UNSUCCESSFUL`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0001U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0001U;
```

### `securekernel!SecureCallStartSecureProcessor`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0002` | **RVA:** `0x871F8` | **Kernel Handler:** `securekernel!securekernel!SkeStartProcessor`

VTL0-to-VTL1 secure call `SecureCallStartSecureProcessor` (service `0x0002`) transitions across `HvCallVtlCall` to start secure processor via `securekernel!SkeStartProcessor`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0002`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkeStartProcessor`, `securekernel!RtlpHpFreeHeap`; Checks flag/bitmask branch(es): `SkmiFlags & 0x80000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslStartSecureProcessor`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0002` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_WAIT_1`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0002U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0002U;
```

### `securekernel!SecureCallFinishStartSecureProcessor`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0003` | **RVA:** `0x8A8D4` | **Kernel Handler:** `securekernel!securekernel!SkiProtectProcessorStructure`

VTL0-to-VTL1 secure call `SecureCallFinishStartSecureProcessor` (service `0x0003`) transitions across `HvCallVtlCall` to complete start secure processor via `securekernel!SkiProtectProcessorStructure`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0003`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkiProtectProcessorStructure`, `securekernel!SkpgVerifyPage`, `securekernel!ShvlpInitializeVpContext`, `securekernel!ShvlpInitiateVariableHypercall`; Straight-line execution (~23 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFinishStartSecureProcessor`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0003` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0003U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0003U;
```

### `securekernel!SecureCallPatchGuardConnect`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0004` | **RVA:** `0x9AFA4` | **Kernel Handler:** `securekernel!securekernel!SkpgRegisterTraceLog`

VTL0-to-VTL1 secure call `SecureCallPatchGuardConnect` (service `0x0004`) transitions across `HvCallVtlCall` to implement patch guard connect via `securekernel!SkpgRegisterTraceLog`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0004`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!wcscpy_s`, `securekernel!SkpgRegisterTraceLog`, `securekernel!SkpgConnect`, `securekernel!SkeBugCheckEx`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!PspInitPhase3`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0004` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_TOO_LATE`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0004U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0004U;
```

### `securekernel!SecureCallRegisterSecureSystemProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0005` | **RVA:** `0x96D10` | **Kernel Handler:** `securekernel!securekernel!SkobCreateHandle`

VTL0-to-VTL1 secure call `SecureCallRegisterSecureSystemProcess` (service `0x0005`) transitions across `HvCallVtlCall` to register secure system process via `securekernel!SkobCreateHandle`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0005`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRegisterSecureSystemProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0005` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0005U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0005U;
```

### `securekernel!SecureCallCreateSecureProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0006` | **RVA:** `0x45C3C` | **Kernel Handler:** `securekernel!securekernel!SkmmCreateProcessAddressSpace`

VTL0-to-VTL1 secure call `SecureCallCreateSecureProcess` (service `0x0006`) transitions across `HvCallVtlCall` to create secure process via `securekernel!SkmmCreateProcessAddressSpace`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0006`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmCreateProcessAddressSpace`, `securekernel!SkobCreateHandle`; Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCreateSecureProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0006` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0006U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0006U;
```

### `securekernel!SecureCallInitializeSecureProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0007` | **RVA:** `0x1E05C` | **Kernel Handler:** `securekernel!securekernel!SkmmUnmapMdl`

VTL0-to-VTL1 secure call `SecureCallInitializeSecureProcess` (service `0x0007`) transitions across `HvCallVtlCall` to initialize secure process via `securekernel!SkmmUnmapMdl`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0007`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmUnmapMdl`, `securekernel!RtlpHpFreeHeap`, `securekernel!SkpsInitializeProcess`, `securekernel!SkeBugCheckEx`; Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`, `g_Skmi_96EC & 0x10000000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslInitializeSecureProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0007` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0007U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0007U;
```

### `securekernel!SecureCallCreateSecureThread`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0008` | **RVA:** `0xA4228` | **Kernel Handler:** `securekernel!securekernel!SkpsCreateThread`

VTL0-to-VTL1 secure call `SecureCallCreateSecureThread` (service `0x0008`) transitions across `HvCallVtlCall` to create secure thread via `securekernel!SkpsCreateThread`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0008`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCreateSecureThread`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0008` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0008U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0008U;
```

### `securekernel!SecureCallRequestSecureThreadExit`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0009` | **RVA:** `0x8F224` | **Kernel Handler:** `securekernel!securekernel!SkiTerminateAllThreads`

VTL0-to-VTL1 secure call `SecureCallRequestSecureThreadExit` (service `0x0009`) transitions across `HvCallVtlCall` to implement request secure thread exit via `securekernel!SkiTerminateAllThreads`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0009`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkiTerminateAllThreads`, `securekernel!SkeAlertThreadByThreadId`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRequestSecureThreadExit`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0009` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0009U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0009U;
```

### `securekernel!SecureCallTerminateSecureThread`

**Kind:** `Vtl1SecureCall` | **Code:** `0x000A` | **RVA:** `0xA5288` | **Kernel Handler:** `securekernel!securekernel!SkpsTerminateThread`

VTL0-to-VTL1 secure call `SecureCallTerminateSecureThread` (service `0x000A`) transitions across `HvCallVtlCall` to terminate secure thread via `securekernel!SkpsTerminateThread`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x000A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Straight-line execution (~35 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslTerminateSecureThread`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x000A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x000AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x000AU;
```

### `securekernel!SecureCallRundownSecureProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x000B` | **RVA:** `0xA4EC0` | **Kernel Handler:** `securekernel!securekernel!SkpsRundownProcess`

VTL0-to-VTL1 secure call `SecureCallRundownSecureProcess` (service `0x000B`) transitions across `HvCallVtlCall` to implement rundown secure process via `securekernel!SkpsRundownProcess`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x000B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRundownSecureProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x000B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x000BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x000BU;
```

### `securekernel!SecureCallDebugActiveProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x000C` | **RVA:** `0x8D5D0` | **Kernel Handler:** `securekernel!securekernel!SkeAlertThreadByThreadId`

VTL0-to-VTL1 secure call `SecureCallDebugActiveProcess` (service `0x000C`) transitions across `HvCallVtlCall` to implement debug active process via `securekernel!SkeAlertThreadByThreadId`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x000C`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkeAlertThreadByThreadId`, `securekernel!SkpspFindPolicy`, `securekernel!SkIsSecureBootEnabled`, `securekernel!SkpsEnableDebugging`; Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Callers (3 across corpus):** `ntoskrnl!ntoskrnl!DbgkCopyProcessDebugPort`, `ntoskrnl!ntoskrnl!NtRemoveProcessDebug`, `ntoskrnl!ntoskrnl!NtDebugActiveProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x000C` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x000CU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x000CU;
```

### `securekernel!SecureCallQueryInformationThread`

**Kind:** `Vtl1SecureCall` | **Code:** `0x000D` | **RVA:** `0x8D5D0` | **Kernel Handler:** `securekernel!securekernel!SkeAlertThreadByThreadId`

VTL0-to-VTL1 secure call `SecureCallQueryInformationThread` (service `0x000D`) transitions across `HvCallVtlCall` to querie information thread via `securekernel!SkeAlertThreadByThreadId`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x000D`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!NtQueryInformationThread`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x000D` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x000DU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x000DU;
```

### `securekernel!SecureCallGetSecureContext`

**Kind:** `Vtl1SecureCall` | **Code:** `0x000E` | **RVA:** `0xAA060` | **Kernel Handler:** `securekernel!securekernel!SkpsGetSetContext`

VTL0-to-VTL1 secure call `SecureCallGetSecureContext` (service `0x000E`) transitions across `HvCallVtlCall` to retrieve secure context via `securekernel!SkpsGetSetContext`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x000E`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpsGetSetContext`, `securekernel!SkpsValidateExtendedContext`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x000E` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_DEVICE_STATE`, `STATUS_UNSUCCESSFUL`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x000EU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x000EU;
```

### `securekernel!SecureCallValidateExtendedContext`

**Kind:** `Vtl1SecureCall` | **Code:** `0x000F` | **RVA:** `0xA5340` | **Kernel Handler:** `securekernel!securekernel!SkpsValidateExtendedContext`

VTL0-to-VTL1 secure call `SecureCallValidateExtendedContext` (service `0x000F`) transitions across `HvCallVtlCall` to validate extended context via `securekernel!SkpsValidateExtendedContext`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x000F`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpsValidateExtendedContext`, `securekernel!SkpsGetSetContext`, `securekernel!RtlpHpFreeHeap`, `securekernel!SkmmUnmapMdl`; Checks flag/bitmask branch(es): `contextFlags & 0xFFEFFFA0`, `contextFlags & 0x400020`, `contextFlags & 0x100040`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x000F` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x000FU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x000FU;
```

### `securekernel!SecureCallSendDebugAttachNotifications`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0010` | **RVA:** `0x8D5D0` | **Kernel Handler:** `securekernel!securekernel!SkeAlertThreadByThreadId`

VTL0-to-VTL1 secure call `SecureCallSendDebugAttachNotifications` (service `0x0010`) transitions across `HvCallVtlCall` to send debug attach notifications via `securekernel!SkeAlertThreadByThreadId`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0010`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkeAlertThreadByThreadId`, `securekernel!SkpsSendDebugAttachNotifications`; Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSendDebugAttachNotifications`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0010` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0010U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0010U;
```

### `securekernel!SecureCallGetEtwDebugId`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0011` | **RVA:** `0x4B7E4` | **Kernel Handler:** `securekernel!securekernel!SkmiObtainLockedImageVad`

VTL0-to-VTL1 secure call `SecureCallGetEtwDebugId` (service `0x0011`) transitions across `HvCallVtlCall` to retrieve ETW debug id via `securekernel!SkmiObtainLockedImageVad`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0011`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiObtainLockedImageVad`, `securekernel!SkGetEtwDebugId`, `securekernel!SkmiUnlockVad`, `securekernel!SkmiDereferenceVad`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslGetEtwDebugId`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0011` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_MAPPED_VIEW`, `STATUS_SECTION_NOT_IMAGE`, `STATUS_MEMORY_NOT_ALLOCATED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0011U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0011U;
```

### `securekernel!SecureCallGetOnDemandDebugChallenge`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0012` | **RVA:** `0xA90A0` | **Kernel Handler:** `securekernel!securekernel!SkpsGetTrustletCrashdumpKey`

VTL0-to-VTL1 secure call `SecureCallGetOnDemandDebugChallenge` (service `0x0012`) transitions across `HvCallVtlCall` to retrieve on demand debug challenge via `securekernel!SkpsGetTrustletCrashdumpKey`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0012`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpsGetTrustletCrashdumpKey`, `securekernel!RtlpHpFreeHeap`, `securekernel!SkeAlertThreadByThreadId`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslGetOnDemandDebugChallenge`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0012` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_NOT_FOUND`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_UNSUCCESSFUL`, `STATUS_NO_MEMORY`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0012U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0012U;
```

### `securekernel!SecureCallEnableOnDemandDebugWithResponse`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0013` | **RVA:** `0xA4E24` | **Kernel Handler:** `securekernel!securekernel!SkpsReferenceProcessByHandle`

VTL0-to-VTL1 secure call `SecureCallEnableOnDemandDebugWithResponse` (service `0x0013`) transitions across `HvCallVtlCall` to enable on demand debug with response via `securekernel!SkpsReferenceProcessByHandle`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0013`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpsReferenceProcessByHandle`, `securekernel!SkReleaseRundownProtection`; Executes 5 conditional branch(es) and 0 loop(s) across ~44 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslEnableOnDemandDebugWithResponse`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0013` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0013U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0013U;
```

### `securekernel!SecureCallRetrieveMailbox`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0014` | **RVA:** `0xA92C8` | **Kernel Handler:** `securekernel!securekernel!SkpsQueryProcessAttribute`

VTL0-to-VTL1 secure call `SecureCallRetrieveMailbox` (service `0x0014`) transitions across `HvCallVtlCall` to implement retrieve mailbox via `securekernel!SkpsQueryProcessAttribute`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0014`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpsQueryProcessAttribute`, `securekernel!SkeLowerIrql`, `securekernel!SkpspLockProcessExclusive`, `securekernel!SkpspUnlockProcessExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRetrieveMailbox`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0014` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_FOUND`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0014U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0014U;
```

### `securekernel!SecureCallIsTrustletRunning`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0015` | **RVA:** `0xEE8F0` | **Kernel Handler:** `securekernel!securekernel!SkeLowerIrql`

VTL0-to-VTL1 secure call `SecureCallIsTrustletRunning` (service `0x0015`) transitions across `HvCallVtlCall` to tests whether trustlet running via `securekernel!SkeLowerIrql`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0015`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslIsTrustletRunning`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0015` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0015U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0015U;
```

### `securekernel!SecureCallCreateSecureAllocation`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0016` | **RVA:** `0x37E30` | **Kernel Handler:** `securekernel!securekernel!SkmmCreateSecureAllocation`

VTL0-to-VTL1 secure call `SecureCallCreateSecureAllocation` (service `0x0016`) transitions across `HvCallVtlCall` to create secure allocation via `securekernel!SkmmCreateSecureAllocation`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0016`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCreateSecureAllocation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0016` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0016U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0016U;
```

### `securekernel!SecureCallFillSecureAllocation`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0017` | **RVA:** `0x8B374` | **Kernel Handler:** `securekernel!securekernel!SkiCheckForKernelApcDelivery`

VTL0-to-VTL1 secure call `SecureCallFillSecureAllocation` (service `0x0017`) transitions across `HvCallVtlCall` to fill secure allocation via `securekernel!SkiCheckForKernelApcDelivery`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0017`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFillSecureAllocation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0017` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0017U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0017U;
```

### `securekernel!SecureCallMakeCodeCatalog`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0018` | **RVA:** `0x96B18` | **Kernel Handler:** `securekernel!securekernel!SkobCloseHandleEx`

VTL0-to-VTL1 secure call `SecureCallMakeCodeCatalog` (service `0x0018`) transitions across `HvCallVtlCall` to implement make code catalog via `securekernel!SkobCloseHandleEx`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0018`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkobCloseHandleEx`, `securekernel!SkiCheckForKernelApcDelivery`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslMakeCodeCatalog`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0018` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0018U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0018U;
```

### `securekernel!SecureCallCreateSecureImageSection`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0019` | **RVA:** `0x4D3A4` | **Kernel Handler:** `securekernel!securekernel!SkmmCreateSecureImageSection`

VTL0-to-VTL1 secure call `SecureCallCreateSecureImageSection` (service `0x0019`) transitions across `HvCallVtlCall` to create secure image section via `securekernel!SkmmCreateSecureImageSection`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0019`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCreateSecureImageSection`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0019` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0019U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0019U;
```

### `securekernel!SecureCallFinalizeSecureImageHash`

**Kind:** `Vtl1SecureCall` | **Code:** `0x001A` | **RVA:** `0x3837C` | **Kernel Handler:** `securekernel!securekernel!SkmmInitializeShortMdl`

VTL0-to-VTL1 secure call `SecureCallFinalizeSecureImageHash` (service `0x001A`) transitions across `HvCallVtlCall` to implement finalize secure image hash via `securekernel!SkmmInitializeShortMdl`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x001A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmInitializeShortMdl`, `securekernel!SkmmMapMdl`, `securekernel!SkciFinalizeSecureImageHash`, `securekernel!SkmmUnmapMdl`; Executes 1 conditional branch(es) and 1 loop(s) across ~34 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFinalizeSecureImageHash`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x001A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x001AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x001AU;
```

### `securekernel!SecureCallFinishSecureImageValidation`

**Kind:** `Vtl1SecureCall` | **Code:** `0x001B` | **RVA:** `0x4DB8C` | **Kernel Handler:** `securekernel!securekernel!SkmmFinishSecureImageValidation`

VTL0-to-VTL1 secure call `SecureCallFinishSecureImageValidation` (service `0x001B`) transitions across `HvCallVtlCall` to complete secure image validation via `securekernel!SkmmFinishSecureImageValidation`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x001B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFinishSecureImageValidation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x001B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ALREADY_COMMITTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x001BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x001BU;
```

### `securekernel!SecureCallCaptureImageHotPatchMetadata`

**Kind:** `Vtl1SecureCall` | **Code:** `0x001C` | **RVA:** `0x1ECD0` | **Kernel Handler:** `securekernel!securekernel!SKMI_IMAGE_SECURITY`

VTL0-to-VTL1 secure call `SecureCallCaptureImageHotPatchMetadata` (service `0x001C`) transitions across `HvCallVtlCall` to capture image hot patch metadata via `securekernel!SKMI_IMAGE_SECURITY`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x001C`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SKMI_IMAGE_SECURITY`, `securekernel!SkmiLockImageExclusive`, `securekernel!SkmiCaptureAndValidateImageData`, `securekernel!SkmmFreeIndependentPages`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCaptureImageHotPatchMetadata`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x001C` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x001CU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x001CU;
```

### `securekernel!SecureCallPrepareSecureImageRelocations`

**Kind:** `Vtl1SecureCall` | **Code:** `0x001D` | **RVA:** `0x4E7E4` | **Kernel Handler:** `securekernel!securekernel!SkmmPrepareImageRelocations`

VTL0-to-VTL1 secure call `SecureCallPrepareSecureImageRelocations` (service `0x001D`) transitions across `HvCallVtlCall` to prepare secure image relocations via `securekernel!SkmmPrepareImageRelocations`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x001D`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x4000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslPrepareSecureImageRelocations`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x001D` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `STATUS_NOT_FOUND`, `STATUS_OBJECT_NAME_EXISTS`, `STATUS_LOG_FILE_FULL`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x001DU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x001DU;
```

### `securekernel!SecureCallRelocateImage`

**Kind:** `Vtl1SecureCall` | **Code:** `0x001E` | **RVA:** `0x4EA30` | **Kernel Handler:** `securekernel!securekernel!SkmmRelocateImage`

VTL0-to-VTL1 secure call `SecureCallRelocateImage` (service `0x001E`) transitions across `HvCallVtlCall` to implement relocate image via `securekernel!SkmmRelocateImage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x001E`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x4000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRelocateImage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x001E` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_SHARING_VIOLATION`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x001EU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x001EU;
```

### `securekernel!SecureCallCloseSecureHandle`

**Kind:** `Vtl1SecureCall` | **Code:** `0x001F` | **RVA:** `0x96AF4` | **Kernel Handler:** `securekernel!securekernel!SkobCloseHandle`

VTL0-to-VTL1 secure call `SecureCallCloseSecureHandle` (service `0x001F`) transitions across `HvCallVtlCall` to close secure handle via `securekernel!SkobCloseHandle`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x001F`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCloseSecureHandle`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x001F` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x001FU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x001FU;
```

### `securekernel!SecureCallValidateDynamicCodePages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0020` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallValidateDynamicCodePages` (service `0x0020`) transitions across `HvCallVtlCall` to validate dynamic code pages via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0020`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslValidateDynamicCodePages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0020` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0020U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0020U;
```

### `securekernel!SecureCallTransferSecureImageVersionResource`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0021` | **RVA:** `0xE4F0` | **Kernel Handler:** `securekernel!securekernel!SkobReferenceObjectByHandle`

VTL0-to-VTL1 secure call `SecureCallTransferSecureImageVersionResource` (service `0x0021`) transitions across `HvCallVtlCall` to implement transfer secure image version resource via `securekernel!SkobReferenceObjectByHandle`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0021`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkobReferenceObjectByHandle`, `securekernel!SkmmMapDataTransfer`, `securekernel!SkmmUnmapDataTransfer`; Handles standard pseudo-handle(s): `NtCurrentThread`; Checks flag/bitmask branch(es): `hObject & 0xF0000000`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslTransferSecureImageVersionResource`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0021` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0021U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0021U;
```

### `securekernel!SecureCallSetCodeIntegrityPolicy`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0022` | **RVA:** `0x8B374` | **Kernel Handler:** `securekernel!securekernel!SkiCheckForKernelApcDelivery`

VTL0-to-VTL1 secure call `SecureCallSetCodeIntegrityPolicy` (service `0x0022`) transitions across `HvCallVtlCall` to configure code integrity policy via `securekernel!SkiCheckForKernelApcDelivery`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0022`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSetCodeIntegrityPolicy`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0022` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0022U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0022U;
```

### `securekernel!SecureCallExchangeEntropy`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0023` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallExchangeEntropy` (service `0x0023`) transitions across `HvCallVtlCall` to implement exchange entropy in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0023`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0023`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslExchangeEntropy`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0023` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0023U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0023U;
```

### `securekernel!SecureCallIsEncryptionKeyAvailable`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0024` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallIsEncryptionKeyAvailable` (service `0x0024`) transitions across `HvCallVtlCall` to tests whether encryption key available in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0024`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0024`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslIsEncryptionKeyAvailable`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0024` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0024U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0024U;
```

### `securekernel!SecureCallAllocateSecureHibernateResources`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0025` | **RVA:** `0xAFDF0` | **Kernel Handler:** `securekernel!securekernel!SkCheckHibernationSupport`

VTL0-to-VTL1 secure call `SecureCallAllocateSecureHibernateResources` (service `0x0025`) transitions across `HvCallVtlCall` to allocate secure hibernate resources via `securekernel!SkCheckHibernationSupport`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0025`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkCheckHibernationSupport`, `securekernel!SkpSetHiberCrashState`, `securekernel!SkmmReserveMappingAddress`, `securekernel!SkPreparePageEncryption`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslAllocateSecureHibernateResources`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0025` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0025U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0025U;
```

### `securekernel!SecureCallFreeSecureHibernateResources`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0026` | **RVA:** `0xB20D8` | **Kernel Handler:** `securekernel!securekernel!SkpSetHiberCrashState`

VTL0-to-VTL1 secure call `SecureCallFreeSecureHibernateResources` (service `0x0026`) transitions across `HvCallVtlCall` to free secure hibernate resources via `securekernel!SkpSetHiberCrashState`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0026`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpSetHiberCrashState`, `securekernel!SkpgSynchronizeWithExtentChecks`, `securekernel!SkFinalizePageEncryption`, `securekernel!SkmmCleanReservationAfterHibernate`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFreeSecureHibernateResources`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0026` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0026U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0026U;
```

### `securekernel!SecureCallConfigureDynamicMemory`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0027` | **RVA:** `0x333E4` | **Kernel Handler:** `securekernel!securekernel!SkmmConfigureDynamicMemory`

VTL0-to-VTL1 secure call `SecureCallConfigureDynamicMemory` (service `0x0027`) transitions across `HvCallVtlCall` to implement configure dynamic memory via `securekernel!SkmmConfigureDynamicMemory`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0027`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslConfigureDynamicMemory`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0027` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ALREADY_COMPLETE`, `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0027U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0027U;
```

### `securekernel!SecureCallDebugProtectSecureProcessMemory`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0028` | **RVA:** `0x54E1C` | **Kernel Handler:** `securekernel!securekernel!SkmmProtectVirtualMemory`

VTL0-to-VTL1 secure call `SecureCallDebugProtectSecureProcessMemory` (service `0x0028`) transitions across `HvCallVtlCall` to implement debug protect secure process memory via `securekernel!SkmmProtectVirtualMemory`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0028`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `NewProtection & 0x1FFFFFFF`, `g_Skmi_96EC & 0x10000000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `ntoskrnl!ntoskrnl!NtProtectVirtualMemory`, `ntoskrnl!ntoskrnl!VslDebugProtectSecureProcessMemory`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0028` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER_3`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_NOT_COMMITTED`, `STATUS_DYNAMIC_CODE_BLOCKED`, `STATUS_INVALID_PAGE_PROTECTION`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0028U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0028U;
```

### `securekernel!SecureCallDebugReadWriteSecureProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0029` | **RVA:** `0x547FC` | **Kernel Handler:** `securekernel!securekernel!SkmmDebugReadWriteMemory`

VTL0-to-VTL1 secure call `SecureCallDebugReadWriteSecureProcess` (service `0x0029`) transitions across `HvCallVtlCall` to implement debug read write secure process via `securekernel!SkmmDebugReadWriteMemory`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0029`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslDebugReadWriteSecureProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0029` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`, `STATUS_PARTIAL_COPY`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0029U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0029U;
```

### `securekernel!SecureCallQueryVirtualMemory`

**Kind:** `Vtl1SecureCall` | **Code:** `0x002A` | **RVA:** `0x5559C` | **Kernel Handler:** `securekernel!securekernel!SkmmQueryVirtualMemory`

VTL0-to-VTL1 secure call `SecureCallQueryVirtualMemory` (service `0x002A`) transitions across `HvCallVtlCall` to querie virtual memory via `securekernel!SkmmQueryVirtualMemory`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x002A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQueryVirtualMemory`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x002A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_INFO_CLASS`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_ADDRESS`, `STATUS_NOT_MAPPED_VIEW`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x002AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x002AU;
```

### `securekernel!SecureCallCaptureSecureImageIat`

**Kind:** `Vtl1SecureCall` | **Code:** `0x002B` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallCaptureSecureImageIat` (service `0x002B`) transitions across `HvCallVtlCall` to capture secure image iat via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x002B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCaptureSecureImageIat`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x002B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x002BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x002BU;
```

### `securekernel!SecureCallFreeSecureImageIat`

**Kind:** `Vtl1SecureCall` | **Code:** `0x002C` | **RVA:** `0x49C0C` | **Kernel Handler:** `securekernel!securekernel!SkmiChangeCapturedIat`

VTL0-to-VTL1 secure call `SecureCallFreeSecureImageIat` (service `0x002C`) transitions across `HvCallVtlCall` to free secure image iat via `securekernel!SkmiChangeCapturedIat`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x002C`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Handles asynchronous pending completion (`STATUS_PENDING`); Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFreeSecureImageIat`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x002C` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_PENDING`, `STATUS_SHARING_VIOLATION`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x002CU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x002CU;
```

### `securekernel!SecureCallApplySecureImageFixups`

**Kind:** `Vtl1SecureCall` | **Code:** `0x002D` | **RVA:** `0xCEE0` | **Kernel Handler:** `securekernel!securekernel!SkmmApplySecureFixups`

VTL0-to-VTL1 secure call `SecureCallApplySecureImageFixups` (service `0x002D`) transitions across `HvCallVtlCall` to implement apply secure image fixups via `securekernel!SkmmApplySecureFixups`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x002D`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslApplySecureImageFixups`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x002D` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_SHARING_VIOLATION`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x002DU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x002DU;
```

### `securekernel!SecureCallProtectDriverSection`

**Kind:** `Vtl1SecureCall` | **Code:** `0x002E` | **RVA:** `0xCE90` | **Kernel Handler:** `securekernel!securekernel!SkmiLocateNar`

VTL0-to-VTL1 secure call `SecureCallProtectDriverSection` (service `0x002E`) transitions across `HvCallVtlCall` to updates protection on driver section via `securekernel!SkmiLocateNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x002E`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 1 loop(s) across ~25 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MmProtectDriverSection`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x002E` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x002EU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x002EU;
```

### `securekernel!SecureCallCreateEnclave`

**Kind:** `Vtl1SecureCall` | **Code:** `0x002F` | **RVA:** `0x59CC4` | **Kernel Handler:** `securekernel!securekernel!SkmmCreateEnclave`

VTL0-to-VTL1 secure call `SecureCallCreateEnclave` (service `0x002F`) transitions across `HvCallVtlCall` to create enclave via `securekernel!SkmmCreateEnclave`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x002F`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCreateEnclave`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x002F` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x002FU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x002FU;
```

### `securekernel!SecureCallLoadEnclaveData`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0030` | **RVA:** `0x5A430` | **Kernel Handler:** `securekernel!securekernel!SkmmLoadEnclaveData`

VTL0-to-VTL1 secure call `SecureCallLoadEnclaveData` (service `0x0030`) transitions across `HvCallVtlCall` to load enclave data via `securekernel!SkmmLoadEnclaveData`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0030`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches `switch (a3)` across 3 case(s) (incl. `3`, `4`, `5`); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslLoadEnclaveData`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0030` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_TRUST_FAILURE`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0030U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0030U;
```

### `securekernel!SecureCallLoadEnclaveModule`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0031` | **RVA:** `0x5A830` | **Kernel Handler:** `securekernel!securekernel!SkmmLoadEnclaveModule`

VTL0-to-VTL1 secure call `SecureCallLoadEnclaveModule` (service `0x0031`) transitions across `HvCallVtlCall` to load enclave module via `securekernel!SkmmLoadEnclaveModule`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0031`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Acquires synchronization primitive(s): `RtlAcquireSRWLockShared`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslLoadEnclaveModule`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0031` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_ALREADY_COMMITTED`, `STATUS_IMAGE_ALREADY_LOADED_AS_DLL`, `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_NO_MEMORY`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0031U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0031U;
```

### `securekernel!SecureCallInitializeEnclave`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0032` | **RVA:** `0xF3D0` | **Kernel Handler:** `securekernel!securekernel!SkiAttachProcess`

VTL0-to-VTL1 secure call `SecureCallInitializeEnclave` (service `0x0032`) transitions across `HvCallVtlCall` to initialize enclave via `securekernel!SkiAttachProcess`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0032`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkiAttachProcess`, `securekernel!SkpCngDeleteHashContext`, `securekernel!SkpsDeleteEnclaveThread`, `securekernel!SkmiVerifyBasicEnclaveSignature`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslInitializeEnclave`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0032` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0032U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0032U;
```

### `securekernel!SecureCallPsTerminateVsmEnclave`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0033` | **RVA:** `0x5BE7C` | **Kernel Handler:** `securekernel!securekernel!SkmmTerminateEnclaveByPointer`

VTL0-to-VTL1 secure call `SecureCallPsTerminateVsmEnclave` (service `0x0033`) transitions across `HvCallVtlCall` to implement ps terminate VSM enclave via `securekernel!SkmmTerminateEnclaveByPointer`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0033`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!PsTerminateVsmEnclave`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0033` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0033U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0033U;
```

### `securekernel!SecureCallPsRundownVsmEnclave`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0034` | **RVA:** `0x599AC` | **Kernel Handler:** `securekernel!securekernel!SkmiWaitForEnclaveDeletion`

VTL0-to-VTL1 secure call `SecureCallPsRundownVsmEnclave` (service `0x0034`) transitions across `HvCallVtlCall` to implement ps rundown VSM enclave via `securekernel!SkmiWaitForEnclaveDeletion`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0034`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiWaitForEnclaveDeletion`, `securekernel!SkmiUnlockVad`, `securekernel!SkeTerminateEnclave`, `securekernel!SkmiCleanEnclaveAddressSpace`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!PsRundownVsmEnclave`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0034` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0034U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0034U;
```

### `securekernel!SecureCallQueryTrustedAppRuntimeInformation`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0035` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallQueryTrustedAppRuntimeInformation` (service `0x0035`) transitions across `HvCallVtlCall` to querie trusted app runtime information in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0035`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0035`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQueryTrustedAppRuntimeInformation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0035` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0035U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0035U;
```

### `securekernel!SecureCallCase_0x0036`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0036` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

Retired VTL1 secure call slot `0x0036` (`SecureCallCase_0x0036`): 2-instruction stub in `securekernel!IumInvokeSecureService` that unconditionally returns `STATUS_NOT_SUPPORTED` (`0xC00000BB`).

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0036`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Unimplemented 2-instruction switch case returning `0xC00000BB` (`STATUS_NOT_SUPPORTED`)..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0036` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0036U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0036U;
```

### `securekernel!SecureCallConnectSwInterrupt`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0037` | **RVA:** `0x27ABC` | **Kernel Handler:** `securekernel!securekernel!IumpConnectSwInterrupt`

VTL0-to-VTL1 secure call `SecureCallConnectSwInterrupt` (service `0x0037`) transitions across `HvCallVtlCall` to connect sw interrupt via `securekernel!IumpConnectSwInterrupt`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0037`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslConnectSwInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0037` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0037U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0037U;
```

### `securekernel!SecureCallRelaxQuotas`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0038` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallRelaxQuotas` (service `0x0038`) transitions across `HvCallVtlCall` to implement relax quotas in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0038`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0038`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRelaxQuotas`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0038` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0038U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0038U;
```

### `securekernel!SecureCallRegisterBootDrivers`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0039` | **RVA:** `0x8B374` | **Kernel Handler:** `securekernel!securekernel!SkiCheckForKernelApcDelivery`

VTL0-to-VTL1 secure call `SecureCallRegisterBootDrivers` (service `0x0039`) transitions across `HvCallVtlCall` to register boot drivers via `securekernel!SkiCheckForKernelApcDelivery`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0039`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!RtlpHpFreeHeap`, `securekernel!SkiCheckForKernelApcDelivery`; Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRegisterBootDrivers`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0039` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0039U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0039U;
```

### `securekernel!SecureCallLiveDumpQuerySecondaryDataSize`

**Kind:** `Vtl1SecureCall` | **Code:** `0x003A` | **RVA:** `0x40650` | **Kernel Handler:** `securekernel!securekernel!SkmmEstimateSecurePageCount`

VTL0-to-VTL1 secure call `SecureCallLiveDumpQuerySecondaryDataSize` (service `0x003A`) transitions across `HvCallVtlCall` to implement live dump query secondary data size via `securekernel!SkmmEstimateSecurePageCount`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x003A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 18 conditional branch(es) and 1 loop(s) across ~104 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslLiveDumpQuerySecondaryDataSize`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x003A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x003AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x003AU;
```

### `securekernel!SecureCallLiveDumpStart`

**Kind:** `Vtl1SecureCall` | **Code:** `0x003B` | **RVA:** `0xB47CC` | **Kernel Handler:** `securekernel!securekernel!SkLiveDumpStart`

VTL0-to-VTL1 secure call `SecureCallLiveDumpStart` (service `0x003B`) transitions across `HvCallVtlCall` to implement live dump start via `securekernel!SkLiveDumpStart`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x003B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpLiveDumpStart`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x003B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_DEVICE_BUSY`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x003BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x003BU;
```

### `securekernel!SecureCallAddLiveDumpBufferChunk`

**Kind:** `Vtl1SecureCall` | **Code:** `0x003C` | **RVA:** `0xB4964` | **Kernel Handler:** `securekernel!securekernel!SkpAcquireLiveDumpLock`

VTL0-to-VTL1 secure call `SecureCallAddLiveDumpBufferChunk` (service `0x003C`) transitions across `HvCallVtlCall` to add live dump buffer chunk via `securekernel!SkpAcquireLiveDumpLock`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x003C`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpAcquireLiveDumpLock`, `securekernel!SkpReleaseLiveDumpLock`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpAddLiveDumpBufferChunk`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x003C` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x003CU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x003CU;
```

### `securekernel!SecureCallSetupLiveDumpBuffer`

**Kind:** `Vtl1SecureCall` | **Code:** `0x003D` | **RVA:** `0xB4550` | **Kernel Handler:** `securekernel!securekernel!SkLiveDumpSetupBuffer`

VTL0-to-VTL1 secure call `SecureCallSetupLiveDumpBuffer` (service `0x003D`) transitions across `HvCallVtlCall` to implement setup live dump buffer via `securekernel!SkLiveDumpSetupBuffer`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x003D`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpSetupLiveDumpBuffer`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x003D` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x003DU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x003DU;
```

### `securekernel!SecureCallFinalizeLiveDumpInSk`

**Kind:** `Vtl1SecureCall` | **Code:** `0x003E` | **RVA:** `0xB4018` | **Kernel Handler:** `securekernel!securekernel!SkLiveDumpFinalize`

VTL0-to-VTL1 secure call `SecureCallFinalizeLiveDumpInSk` (service `0x003E`) transitions across `HvCallVtlCall` to implement finalize live dump in sk via `securekernel!SkLiveDumpFinalize`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x003E`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFinalizeLiveDumpInSk`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x003E` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x003EU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x003EU;
```

### `securekernel!SecureCallAbortLiveDump`

**Kind:** `Vtl1SecureCall` | **Code:** `0x003F` | **RVA:** `0xB4964` | **Kernel Handler:** `securekernel!securekernel!SkpAcquireLiveDumpLock`

VTL0-to-VTL1 secure call `SecureCallAbortLiveDump` (service `0x003F`) transitions across `HvCallVtlCall` to abort live dump via `securekernel!SkpAcquireLiveDumpLock`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x003F`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpAcquireLiveDumpLock`, `securekernel!SkpReleaseLiveDumpLock`, `securekernel!SkpLiveDumpFreeContext`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslAbortLiveDump`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x003F` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x003FU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x003FU;
```

### `securekernel!SecureCallLiveDumpCaptureProcess`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0040` | **RVA:** `0x11740` | **Kernel Handler:** `securekernel!securekernel!SkeAttachProcess`

VTL0-to-VTL1 secure call `SecureCallLiveDumpCaptureProcess` (service `0x0040`) transitions across `HvCallVtlCall` to implement live dump capture process via `securekernel!SkeAttachProcess`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0040`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkeAttachProcess`, `securekernel!SkMinidumpWriteDump`, `securekernel!SkeDetachProcess`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslLiveDumpCaptureProcess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0040` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0040U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0040U;
```

### `securekernel!SecureCallConnectedStandbyPoCallback`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0041` | **RVA:** `0x90800` | **Kernel Handler:** `securekernel!securekernel!SkiUpdateSyntheticTimer`

VTL0-to-VTL1 secure call `SecureCallConnectedStandbyPoCallback` (service `0x0041`) transitions across `HvCallVtlCall` to implement connected standby po callback via `securekernel!SkiUpdateSyntheticTimer`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0041`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkiUpdateSyntheticTimer`, `securekernel!SkeLowerIrql`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `ntoskrnl!ntoskrnl!VslpConnectedStandbyWnfCallback`, `ntoskrnl!ntoskrnl!VslpConnectedStandbyPoCallback`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0041` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0041U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0041U;
```

### `securekernel!SecureCallQuerySecureKernelProfileInformation`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0042` | **RVA:** `0x28014` | **Kernel Handler:** `securekernel!securekernel!IumpQueryProfileInformation`

VTL0-to-VTL1 secure call `SecureCallQuerySecureKernelProfileInformation` (service `0x0042`) transitions across `HvCallVtlCall` to querie secure kernel profile information via `securekernel!IumpQueryProfileInformation`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0042`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQuerySecureKernelProfileInformation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0042` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NO_SUCH_DEVICE`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PATCH_DEFERRED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0042U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0042U;
```

### `securekernel!SecureCallUpdateFreezeTimeBias`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0043` | **RVA:** `0x8D5D0` | **Kernel Handler:** `securekernel!securekernel!SkeAlertThreadByThreadId`

VTL0-to-VTL1 secure call `SecureCallUpdateFreezeTimeBias` (service `0x0043`) transitions across `HvCallVtlCall` to update freeze time bias via `securekernel!SkeAlertThreadByThreadId`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0043`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkeAlertThreadByThreadId`, `securekernel!SkpsUpdateFreezeTimeBias`; Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslUpdateFreezeTimeBias`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0043` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0043U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0043U;
```

### `securekernel!SecureCallCreateSecureSection`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0044` | **RVA:** `0x484FC` | **Kernel Handler:** `securekernel!securekernel!SkmmCreateExposedSecureSection`

VTL0-to-VTL1 secure call `SecureCallCreateSecureSection` (service `0x0044`) transitions across `HvCallVtlCall` to create secure section via `securekernel!SkmmCreateExposedSecureSection`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0044`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `ShvlpHardwareFeatures & 0x80`, `ParentValue_high & 0xFFF`, `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCreateSecureSection`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0044` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`, `STATUS_VSM_DMA_PROTECTION_NOT_IN_USE`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0044U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0044U;
```

### `securekernel!SecureCallDeleteSecureSection`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0045` | **RVA:** `0x96B18` | **Kernel Handler:** `securekernel!securekernel!SkobCloseHandleEx`

VTL0-to-VTL1 secure call `SecureCallDeleteSecureSection` (service `0x0045`) transitions across `HvCallVtlCall` to delete secure section via `securekernel!SkobCloseHandleEx`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0045`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslDeleteSecureSection`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0045` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0045U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0045U;
```

### `securekernel!SecureCallQuerySecureDevice`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0046` | **RVA:** `0xAC230` | **Kernel Handler:** `securekernel!securekernel!SkpnppFindDeviceByLocation`

VTL0-to-VTL1 secure call `SecureCallQuerySecureDevice` (service `0x0046`) transitions across `HvCallVtlCall` to querie secure device via `securekernel!SkpnppFindDeviceByLocation`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0046`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpnppFindDeviceByLocation`, `securekernel!SkeLowerIrql`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQuerySecureDevice`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0046` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0046U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0046U;
```

### `securekernel!SecureCallPipUnprotectDevice`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0047` | **RVA:** `0xAC2A4` | **Kernel Handler:** `securekernel!securekernel!SkpnppFindDeviceByToken`

VTL0-to-VTL1 secure call `SecureCallPipUnprotectDevice` (service `0x0047`) transitions across `HvCallVtlCall` to implement pip unprotect device via `securekernel!SkpnppFindDeviceByToken`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0047`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkpnppFindDeviceByToken`, `securekernel!SkeLowerIrql`, `securekernel!SkeBugCheckEx`; Executes 1 conditional branch(es) and 1 loop(s) across ~20 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!PipUnprotectDevice`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0047` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0047U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0047U;
```

### `securekernel!SecureCallRegisterSecurePatch`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0048` | **RVA:** `0xC6D0` | **Kernel Handler:** `securekernel!securekernel!RtlAvlRemoveNode`

VTL0-to-VTL1 secure call `SecureCallRegisterSecurePatch` (service `0x0048`) transitions across `HvCallVtlCall` to register secure patch via `securekernel!RtlAvlRemoveNode`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0048`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!RtlAvlRemoveNode`, `securekernel!SkmiInsertPreviouslyRegisteredHotPatchRecord`, `securekernel!RtlAvlInsertNodeEx`, `securekernel!RtlpHpFreeHeap`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRegisterSecurePatch`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0048` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0048U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0048U;
```

### `securekernel!SecureCallQueryActiveSecurePatches`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0049` | **RVA:** `0x2F9B4` | **Kernel Handler:** `securekernel!securekernel!SkmmQueryActiveSecurePatch`

VTL0-to-VTL1 secure call `SecureCallQueryActiveSecurePatches` (service `0x0049`) transitions across `HvCallVtlCall` to querie active secure patches via `securekernel!SkmmQueryActiveSecurePatch`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0049`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockShared`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQueryActiveSecurePatches`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0049` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0049U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0049U;
```

### `securekernel!SecureCallDetermineHotPatchType`

**Kind:** `Vtl1SecureCall` | **Code:** `0x004A` | **RVA:** `0x2F420` | **Kernel Handler:** `securekernel!securekernel!SkmmDetermineHotPatchType`

VTL0-to-VTL1 secure call `SecureCallDetermineHotPatchType` (service `0x004A`) transitions across `HvCallVtlCall` to implement determine hot patch type via `securekernel!SkmmDetermineHotPatchType`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x004A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiPatchFlags & 0x10`; Acquires synchronization primitive(s): `RtlAcquireSRWLockShared`, `RtlAcquireSRWLockExclusive`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslDetermineHotPatchType`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x004A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x004AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x004AU;
```

### `securekernel!SecureCallMiApplyDriverHotPatch`

**Kind:** `Vtl1SecureCall` | **Code:** `0x004B` | **RVA:** `0xCE90` | **Kernel Handler:** `securekernel!securekernel!SkmiLocateNar`

VTL0-to-VTL1 secure call `SecureCallMiApplyDriverHotPatch` (service `0x004B`) transitions across `HvCallVtlCall` to implement mi apply driver hot patch via `securekernel!SkmiLocateNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x004B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 1 loop(s) across ~25 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiApplyDriverHotPatch`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x004B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x004BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x004BU;
```

### `securekernel!SecureCallObtainHotPatchUndoTable`

**Kind:** `Vtl1SecureCall` | **Code:** `0x004C` | **RVA:** `0x2F644` | **Kernel Handler:** `securekernel!securekernel!SkmmObtainHotPatchUndoTable`

VTL0-to-VTL1 secure call `SecureCallObtainHotPatchUndoTable` (service `0x004C`) transitions across `HvCallVtlCall` to implement obtain hot patch undo table via `securekernel!SkmmObtainHotPatchUndoTable`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x004C`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslObtainHotPatchUndoTable`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x004C` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x004CU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x004CU;
```

### `securekernel!SecureCallApplyHotPatch`

**Kind:** `Vtl1SecureCall` | **Code:** `0x004D` | **RVA:** `0x2E59C` | **Kernel Handler:** `securekernel!securekernel!SkmmApplyHotPatch`

VTL0-to-VTL1 secure call `SecureCallApplyHotPatch` (service `0x004D`) transitions across `HvCallVtlCall` to implement apply hot patch via `securekernel!SkmmApplyHotPatch`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x004D`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x10`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslApplyHotPatch`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x004D` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_IMAGE_HASH`, `STATUS_ACCESS_DENIED`, `STATUS_DLL_NOT_FOUND`, `STATUS_ALREADY_COMPLETE`, `STATUS_REQUEST_OUT_OF_SEQUENCE`, `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x004DU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x004DU;
```

### `securekernel!SecureCallPrepareDriverForPatch`

**Kind:** `Vtl1SecureCall` | **Code:** `0x004E` | **RVA:** `0xCE90` | **Kernel Handler:** `securekernel!securekernel!SkmiLocateNar`

VTL0-to-VTL1 secure call `SecureCallPrepareDriverForPatch` (service `0x004E`) transitions across `HvCallVtlCall` to prepare driver for patch via `securekernel!SkmiLocateNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x004E`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiLocateNar`, `securekernel!SkmiExpandLargeReservedNteRange`, `securekernel!SkiCheckForKernelApcDelivery`; Executes 2 conditional branch(es) and 1 loop(s) across ~25 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslPrepareDriverForPatch`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x004E` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x004EU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x004EU;
```

### `securekernel!SecureCallProvisionDumpEncryption`

**Kind:** `Vtl1SecureCall` | **Code:** `0x004F` | **RVA:** `0xB6B4C` | **Kernel Handler:** `securekernel!securekernel!SkProvisionDumpKeys`

VTL0-to-VTL1 secure call `SecureCallProvisionDumpEncryption` (service `0x004F`) transitions across `HvCallVtlCall` to implement provision dump encryption via `securekernel!SkProvisionDumpKeys`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x004F`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslProvisionDumpEncryption`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x004F` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_NOT_FOUND`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x004FU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x004FU;
```

### `securekernel!SecureCallCapturePgoData`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0050` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallCapturePgoData` (service `0x0050`) transitions across `HvCallVtlCall` to capture pgo data in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0050`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0050`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCapturePgoData`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0050` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0050U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0050U;
```

### `securekernel!SecureCallCase_0x0051`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0051` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

Retired VTL1 secure call slot `0x0051` (`SecureCallCase_0x0051`): 2-instruction stub in `securekernel!IumInvokeSecureService` that unconditionally returns `STATUS_NOT_IMPLEMENTED` (`0xC0000002`).

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0051`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Unimplemented 2-instruction switch case returning `0xC0000002` (`STATUS_NOT_IMPLEMENTED`)..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0051` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_IMPLEMENTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0051U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0051U;
```

### `securekernel!SecureCallCase_0x0052`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0052` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

Retired VTL1 secure call slot `0x0052` (`SecureCallCase_0x0052`): 2-instruction stub in `securekernel!IumInvokeSecureService` that unconditionally returns `STATUS_NOT_IMPLEMENTED` (`0xC0000002`).

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0052`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Unimplemented 2-instruction switch case returning `0xC0000002` (`STATUS_NOT_IMPLEMENTED`)..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0052` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_IMPLEMENTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0052U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0052U;
```

### `securekernel!SecureCallCreateSecurePool`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0053` | **RVA:** `0x27340` | **Kernel Handler:** `securekernel!securekernel!SkSpCreateSecurePool`

VTL0-to-VTL1 secure call `SecureCallCreateSecurePool` (service `0x0053`) transitions across `HvCallVtlCall` to create secure pool via `securekernel!SkSpCreateSecurePool`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0053`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0053` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0053U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0053U;
```

### `securekernel!SecureCallCloseHandleEx`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0054` | **RVA:** `0x96B18` | **Kernel Handler:** `securekernel!securekernel!SkobCloseHandleEx`

VTL0-to-VTL1 secure call `SecureCallCloseHandleEx` (service `0x0054`) transitions across `HvCallVtlCall` to close handle extended via `securekernel!SkobCloseHandleEx`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0054`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0054` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0054U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0054U;
```

### `securekernel!SecureCallSecurePoolAllocate`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0055` | **RVA:** `0xDA790` | **Kernel Handler:** `securekernel!securekernel!SecurePoolAllocate`

VTL0-to-VTL1 secure call `SecureCallSecurePoolAllocate` (service `0x0055`) transitions across `HvCallVtlCall` to implement secure pool allocate via `securekernel!SecurePoolAllocate`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0055`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0055` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0055U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0055U;
```

### `securekernel!SecureCallSecurePoolFree`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0056` | **RVA:** `0xDA870` | **Kernel Handler:** `securekernel!securekernel!SecurePoolFree`

VTL0-to-VTL1 secure call `SecureCallSecurePoolFree` (service `0x0056`) transitions across `HvCallVtlCall` to implement secure pool free via `securekernel!SecurePoolFree`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0056`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~19 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0056` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0056U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0056U;
```

### `securekernel!SecureCallSecurePoolEnvFatalFailure`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0057` | **RVA:** `0x272DC` | **Kernel Handler:** `securekernel!securekernel!SecurePoolEnvFatalFailure`

VTL0-to-VTL1 secure call `SecureCallSecurePoolEnvFatalFailure` (service `0x0057`) transitions across `HvCallVtlCall` to implement secure pool env fatal failure via `securekernel!SecurePoolEnvFatalFailure`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0057`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SecurePoolEnvFatalFailure`, `securekernel!RtlCSparseBitmapBitCheck`, `securekernel!SecurePoolValidate`, `securekernel!RtlpHpSizeHeap`; Straight-line execution (~12 decompiled lines, zero internal branches).

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0057` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_VALID_CATALOG_HASH`, `STATUS_ABANDONED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0057U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0057U;
```

### `securekernel!SecureCallWriteSystemImageTracepoint`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0058` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallWriteSystemImageTracepoint` (service `0x0058`) transitions across `HvCallVtlCall` to write system image tracepoint via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0058`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MmWriteSystemImageTracepoint`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0058` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0058U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0058U;
```

### `securekernel!SecureCallTransformDumpKey`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0059` | **RVA:** `0xB7AE0` | **Kernel Handler:** `securekernel!securekernel!SkTransformDumpKey`

VTL0-to-VTL1 secure call `SecureCallTransformDumpKey` (service `0x0059`) transitions across `HvCallVtlCall` to transform dump key via `securekernel!SkTransformDumpKey`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0059`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslTransformDumpKey`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0059` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_INTERNAL_ERROR`, `STATUS_DECRYPTION_FAILED`, `STATUS_NOT_FOUND`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0059U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0059U;
```

### `securekernel!SecureCallPsRegisterSyscallProvider`

**Kind:** `Vtl1SecureCall` | **Code:** `0x005A` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallPsRegisterSyscallProvider` (service `0x005A`) transitions across `HvCallVtlCall` to implement ps register syscall provider via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x005A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!PsRegisterSyscallProvider`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x005A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x005AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x005AU;
```

### `securekernel!SecureCallRevokeSyscallProviderServiceTables`

**Kind:** `Vtl1SecureCall` | **Code:** `0x005B` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallRevokeSyscallProviderServiceTables` (service `0x005B`) transitions across `HvCallVtlCall` to revoke syscall provider service tables via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x005B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRevokeSyscallProviderServiceTables`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x005B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x005BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x005BU;
```

### `securekernel!SecureCallGetSecurePebAddress`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00C0` | **RVA:** `0x8D5D0` | **Kernel Handler:** `securekernel!securekernel!SkeAlertThreadByThreadId`

VTL0-to-VTL1 secure call `SecureCallGetSecurePebAddress` (service `0x00C0`) transitions across `HvCallVtlCall` to retrieve secure peb address via `securekernel!SkeAlertThreadByThreadId`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00C0`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslGetSecurePebAddress`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00C0` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00C0U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00C0U;
```

### `securekernel!SecureCallValidateSecureImagePages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00C1` | **RVA:** `0x4EE00` | **Kernel Handler:** `securekernel!securekernel!SkmmValidateSecureImagePages`

VTL0-to-VTL1 secure call `SecureCallValidateSecureImagePages` (service `0x00C1`) transitions across `HvCallVtlCall` to validate secure image pages via `securekernel!SkmmValidateSecureImagePages`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00C1`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`, `SkmiFlags & 0x10`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslValidateSecureImagePages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00C1` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_VIOLATION`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_SHARING_VIOLATION`, `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00C1U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00C1U;
```

### `securekernel!SecureCallIumPhase0Initialize`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D0` | **RVA:** `0x447F4` | **Kernel Handler:** `securekernel!securekernel!SkmmInitSystem`

VTL0-to-VTL1 secure call `SecureCallIumPhase0Initialize` (service `0x00D0`) transitions across `HvCallVtlCall` to implement ium phase 0 initialize via `securekernel!SkmmInitSystem`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D0`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmInitSystem`, `securekernel!SkCallNormalMode`, `securekernel!SkmmProtectInvertedFunctionTable`, `securekernel!RtlpFunctionAddressTableEntry`; Dispatches `switch (a1)` across 5 case(s) (incl. `0`, `1`, `2`, `3`, `4`); Checks flag/bitmask branch(es): `SkmiFlags & 0x10`, `SkmiFlags & 0x1000`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpIumPhase0Initialize`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D0` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_UNSUCCESSFUL`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_ACCESS_DENIED`, `STATUS_NOT_SUPPORTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D0U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D0U;
```

### `securekernel!SecureCallSecureKernelPeriodicTick`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D1` | **RVA:** `0xEE8F0` | **Kernel Handler:** `securekernel!securekernel!SkeLowerIrql`

VTL0-to-VTL1 secure call `SecureCallSecureKernelPeriodicTick` (service `0x00D1`) transitions across `HvCallVtlCall` to implement secure kernel periodic tick via `securekernel!SkeLowerIrql`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D1`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkeLowerIrql`, `securekernel!SkCallNormalMode`, `securekernel!SkmiSchedulePagesToFree`, `securekernel!SkQueueWorkItem`; Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpSecureKernelPeriodicTick`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D1` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D1U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D1U;
```

### `securekernel!SecureCallExecuteWorkItems`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D2` | **RVA:** `0xEE8F0` | **Kernel Handler:** `securekernel!securekernel!SkeLowerIrql`

VTL0-to-VTL1 secure call `SecureCallExecuteWorkItems` (service `0x00D2`) transitions across `HvCallVtlCall` to run work items via `securekernel!SkeLowerIrql`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D2`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslExecuteWorkItems`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D2` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D2U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D2U;
```

### `securekernel!SecureCallReserveProtectedPages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D3` | **RVA:** `0xF460` | **Kernel Handler:** `securekernel!securekernel!SkmmReserveProtectedPages`

VTL0-to-VTL1 secure call `SecureCallReserveProtectedPages` (service `0x00D3`) transitions across `HvCallVtlCall` to implement reserve protected pages via `securekernel!SkmmReserveProtectedPages`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D3`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslReserveProtectedPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D3` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D3U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D3U;
```

### `securekernel!SecureCallApplyDynamicRelocations`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D4` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallApplyDynamicRelocations` (service `0x00D4`) transitions across `HvCallVtlCall` to implement apply dynamic relocations via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D4`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslApplyDynamicRelocations`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D4` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D4U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D4U;
```

### `securekernel!SecureCallIumEtwEnableCallback`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D5` | **RVA:** `0x2C30` | **Kernel Handler:** `securekernel!securekernel!SkAcquireSpinLockSharedAtDpcLevel`

VTL0-to-VTL1 secure call `SecureCallIumEtwEnableCallback` (service `0x00D5`) transitions across `HvCallVtlCall` to implement ium ETW enable callback via `securekernel!SkAcquireSpinLockSharedAtDpcLevel`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D5`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkAcquireSpinLockSharedAtDpcLevel`, `securekernel!SkeLowerIrql`, `securekernel!SkiCheckForKernelApcDelivery`; Checks flag/bitmask branch(es): `ShvlFlags & 0x10`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslIumEtwEnableCallback`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D5` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D5U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D5U;
```

### `securekernel!SecureCallInitializeSecurePool`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D6` | **RVA:** `0x9B80` | **Kernel Handler:** `securekernel!securekernel!SkmiReserveNar`

VTL0-to-VTL1 secure call `SecureCallInitializeSecurePool` (service `0x00D6`) transitions across `HvCallVtlCall` to initialize secure pool via `securekernel!SkmiReserveNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D6`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiReserveNar`, `securekernel!SkmiFillSparseMappingGaps`, `securekernel!SkmiInitializePoolDescriptor`, `securekernel!RtlHpHeapManagerInitialize`; Checks flag/bitmask branch(es): `SkmiFlags & 0x1000000`, `SkmiFlags & 0x400000`, `g_Skmi_96EC & 0x10000000`, `SkmiFlags & 0x10`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslInitializeSecurePool`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D6` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`, `STATUS_SHARING_VIOLATION`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D6U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D6U;
```

### `securekernel!SecureCallInitializeSecureKernelCfg`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D7` | **RVA:** `0x61760` | **Kernel Handler:** `securekernel!securekernel!SkmmInitializeNtKernelCfg`

VTL0-to-VTL1 secure call `SecureCallInitializeSecureKernelCfg` (service `0x00D7`) transitions across `HvCallVtlCall` to initialize secure kernel configuration via `securekernel!SkmmInitializeNtKernelCfg`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D7`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x1000`, `dest & 0xFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslInitializeSecureKernelCfg`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D7` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D7U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D7U;
```

### `securekernel!SecureCallMiInitializeLoadedModuleList`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D8` | **RVA:** `0x61504` | **Kernel Handler:** `securekernel!securekernel!SkmmInitializeKscpFunctions`

VTL0-to-VTL1 secure call `SecureCallMiInitializeLoadedModuleList` (service `0x00D8`) transitions across `HvCallVtlCall` to implement mi initialize loaded module list via `securekernel!SkmmInitializeKscpFunctions`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D8`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`, `SkmiFlags & 0x4000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiInitializeLoadedModuleList`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D8` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D8U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D8U;
```

### `securekernel!SecureCallCompleteSecureDriverLoad`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00D9` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallCompleteSecureDriverLoad` (service `0x00D9`) transitions across `HvCallVtlCall` to implement complete secure driver load via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00D9`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCompleteSecureDriverLoad`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00D9` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00D9U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00D9U;
```

### `securekernel!SecureCallUnloadSecureDriver`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00DA` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallUnloadSecureDriver` (service `0x00DA`) transitions across `HvCallVtlCall` to unload secure driver via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00DA`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslUnloadSecureDriver`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00DA` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00DAU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00DAU;
```

### `securekernel!SecureCallMapKernelScpPages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00DB` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallMapKernelScpPages` (service `0x00DB`) transitions across `HvCallVtlCall` to map kernel scp pages via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00DB`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslMapKernelScpPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00DB` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00DBU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00DBU;
```

### `securekernel!SecureCallEnableKernelCfgTarget`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00DC` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallEnableKernelCfgTarget` (service `0x00DC`) transitions across `HvCallVtlCall` to enable kernel configuration target via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00DC`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslEnableKernelCfgTarget`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00DC` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00DCU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00DCU;
```

### `securekernel!SecureCallMiCreateSlabAllocationsFromLoaderBlock`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00DD` | **RVA:** `0xEA290` | **Kernel Handler:** `securekernel!securekernel!SkCallNormalMode`

VTL0-to-VTL1 secure call `SecureCallMiCreateSlabAllocationsFromLoaderBlock` (service `0x00DD`) transitions across `HvCallVtlCall` to implement mi create slab allocations from loader block via `securekernel!SkCallNormalMode`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00DD`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkCallNormalMode`, `securekernel!RtlpHpFreeHeap`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiCreateSlabAllocationsFromLoaderBlock`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00DD` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_FILE_CORRUPT_ERROR`, `STATUS_VARIABLE_NOT_FOUND`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00DDU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00DDU;
```

### `securekernel!SecureCallReapplyBootIndirectPatches`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00DE` | **RVA:** `0x30024` | **Kernel Handler:** `securekernel!securekernel!SkmmReapplyBootDriverHotPatch`

VTL0-to-VTL1 secure call `SecureCallReapplyBootIndirectPatches` (service `0x00DE`) transitions across `HvCallVtlCall` to implement reapply boot indirect patches via `securekernel!SkmmReapplyBootDriverHotPatch`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00DE`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslReapplyBootIndirectPatches`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00DE` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_IMAGE_FORMAT`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00DEU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00DEU;
```

### `securekernel!SecureCallMiApplyDynamicFixupsToKernelAndHal`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00DF` | **RVA:** `0x71910` | **Kernel Handler:** `securekernel!securekernel!SkmmInitializeNtDynamicFixups`

VTL0-to-VTL1 secure call `SecureCallMiApplyDynamicFixupsToKernelAndHal` (service `0x00DF`) transitions across `HvCallVtlCall` to implement mi apply dynamic fixups to kernel and hal via `securekernel!SkmmInitializeNtDynamicFixups`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00DF`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x4000`, `SkmiFlags & 0x8000`, `SkmiFlags & 0x2000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiApplyDynamicFixupsToKernelAndHal`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00DF` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00DFU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00DFU;
```

### `securekernel!SecureCallMiApplyRetpolineToBootDriver`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E0` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallMiApplyRetpolineToBootDriver` (service `0x00E0`) transitions across `HvCallVtlCall` to implement mi apply retpoline to boot driver via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E0`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiApplyRetpolineToBootDriver`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E0` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E0U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E0U;
```

### `securekernel!SecureCallMiApplyImportOptimizationToBootDriver`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E1` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallMiApplyImportOptimizationToBootDriver` (service `0x00E1`) transitions across `HvCallVtlCall` to implement mi apply import optimization to boot driver via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E1`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiApplyImportOptimizationToBootDriver`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E1` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E1U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E1U;
```

### `securekernel!SecureCallReapplyImportOptimizationForDriverVerifier`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E2` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallReapplyImportOptimizationForDriverVerifier` (service `0x00E2`) transitions across `HvCallVtlCall` to implement reapply import optimization for driver verifier via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E2`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslReapplyImportOptimizationForDriverVerifier`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E2` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E2U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E2U;
```

### `securekernel!SecureCallInitFunctionOverrideCapabilities`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E3` | **RVA:** `0x38408` | **Kernel Handler:** `securekernel!securekernel!SkmmMapDataTransfer`

VTL0-to-VTL1 secure call `SecureCallInitFunctionOverrideCapabilities` (service `0x00E3`) transitions across `HvCallVtlCall` to initialize function override capabilities via `securekernel!SkmmMapDataTransfer`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E3`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmMapDataTransfer`, `securekernel!SkmmUnmapDataTransfer`; Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`, `ParentValue_high & 0xFFF`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslInitFunctionOverrideCapabilities`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E3` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_VIOLATION`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E3U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E3U;
```

### `securekernel!SecureCallMiApplyFunctionOverrideToBootDriver`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E4` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallMiApplyFunctionOverrideToBootDriver` (service `0x00E4`) transitions across `HvCallVtlCall` to implement mi apply function override to boot driver via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E4`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiApplyFunctionOverrideToBootDriver`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E4` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E4U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E4U;
```

### `securekernel!SecureCallSynchronizeXSave`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E5` | **RVA:** `0xC03D0` | **Kernel Handler:** `securekernel!securekernel!RtlUpdateXSaveSizeAndVolatileFeatures`

VTL0-to-VTL1 secure call `SecureCallSynchronizeXSave` (service `0x00E5`) transitions across `HvCallVtlCall` to implement synchronize x save via `securekernel!RtlUpdateXSaveSizeAndVolatileFeatures`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E5`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!RtlUpdateXSaveSizeAndVolatileFeatures`, `securekernel!SkmmInitFunctionOverridesCapabilities`; Executes 12 conditional branch(es) and 3 loop(s) across ~87 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSynchronizeXSave`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E5` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E5U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E5U;
```

### `securekernel!SecureCallAllocateKernelShadowStack`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E6` | **RVA:** `0x11DE0` | **Kernel Handler:** `securekernel!securekernel!SkmmTranslateKernelShadowStackType`

VTL0-to-VTL1 secure call `SecureCallAllocateKernelShadowStack` (service `0x00E6`) transitions across `HvCallVtlCall` to allocate kernel shadow stack via `securekernel!SkmmTranslateKernelShadowStackType`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E6`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmTranslateKernelShadowStackType`, `securekernel!SkmmCreateNtKernelShadowStack`; Dispatches `switch (a1)` across 5 case(s) (incl. `0`, `1`, `2`, `3`, `4`).
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslAllocateKernelShadowStack`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E6` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E6U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E6U;
```

### `securekernel!SecureCallFreeKernelShadowStack`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E7` | **RVA:** `0xA740` | **Kernel Handler:** `securekernel!securekernel!SkmiOperateOnLockedNar`

VTL0-to-VTL1 secure call `SecureCallFreeKernelShadowStack` (service `0x00E7`) transitions across `HvCallVtlCall` to free kernel shadow stack via `securekernel!SkmiOperateOnLockedNar`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E7`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiOperateOnLockedNar`, `securekernel!SKMI_SECURITY`, `securekernel!SkmiReserveNar`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFreeKernelShadowStack`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E7` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E7U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E7U;
```

### `securekernel!SecureCallResetKernelShadowStack`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E8` | **RVA:** `0x11DE0` | **Kernel Handler:** `securekernel!securekernel!SkmmTranslateKernelShadowStackType`

VTL0-to-VTL1 secure call `SecureCallResetKernelShadowStack` (service `0x00E8`) transitions across `HvCallVtlCall` to reset kernel shadow stack via `securekernel!SkmmTranslateKernelShadowStackType`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E8`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmmTranslateKernelShadowStackType`, `securekernel!SkmmResetNtKernelShadowStack`; Dispatches `switch (a1)` across 5 case(s) (incl. `0`, `1`, `2`, `3`, `4`).
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslResetKernelShadowStack`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E8` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E8U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E8U;
```

### `securekernel!SecureCallRegisterSyscallProviderServiceTableMetadata`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00E9` | **RVA:** `0xDBA84` | **Kernel Handler:** `securekernel!securekernel!RtlpHpFreeHeap`

VTL0-to-VTL1 secure call `SecureCallRegisterSyscallProviderServiceTableMetadata` (service `0x00E9`) transitions across `HvCallVtlCall` to register syscall provider service table metadata via `securekernel!RtlpHpFreeHeap`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00E9`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRegisterSyscallProviderServiceTableMetadata`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00E9` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00E9U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00E9U;
```

### `securekernel!SecureCallInitializeSyscallProviders`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00EA` | **RVA:** `0x27340` | **Kernel Handler:** `securekernel!securekernel!SkSpCreateSecurePool`

VTL0-to-VTL1 secure call `SecureCallInitializeSyscallProviders` (service `0x00EA`) transitions across `HvCallVtlCall` to initialize syscall providers via `securekernel!SkSpCreateSecurePool`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00EA`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslInitializeSyscallProviders`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00EA` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00EAU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00EAU;
```

### `securekernel!SecureCallFlushSecureAddressSpace`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F0` | **RVA:** `0x6228C` | **Kernel Handler:** `securekernel!securekernel!SkmmFlushAddressSpace`

VTL0-to-VTL1 secure call `SecureCallFlushSecureAddressSpace` (service `0x00F0`) transitions across `HvCallVtlCall` to flushe secure address space via `securekernel!SkmmFlushAddressSpace`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F0`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFlushSecureAddressSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F0` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F0U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F0U;
```

### `securekernel!SecureCallFastFlushSecureRangeList`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F1` | **RVA:** `0x41D0` | **Kernel Handler:** `securekernel!securekernel!SkmiFlushRangeList`

VTL0-to-VTL1 secure call `SecureCallFastFlushSecureRangeList` (service `0x00F1`) transitions across `HvCallVtlCall` to implement fast flush secure range list via `securekernel!SkmiFlushRangeList`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F1`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiFlushRangeList`, `securekernel!SkeLowerIrql`; Straight-line execution (~1 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslFastFlushSecureRangeList`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F1` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F1U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F1U;
```

### `securekernel!SecureCallSlowFlushSecureRangeList`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F2` | **RVA:** `0x62648` | **Kernel Handler:** `securekernel!securekernel!SkmmSlowFlushRangeList`

VTL0-to-VTL1 secure call `SecureCallSlowFlushSecureRangeList` (service `0x00F2`) transitions across `HvCallVtlCall` to implement slow flush secure range list via `securekernel!SkmmSlowFlushRangeList`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F2`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSlowFlushSecureRangeList`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F2` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F2U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F2U;
```

### `securekernel!SecureCallRemoveProtectedPage`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F3` | **RVA:** `0x1BFA8` | **Kernel Handler:** `securekernel!securekernel!SkmmRemoveProtectedPage`

VTL0-to-VTL1 secure call `SecureCallRemoveProtectedPage` (service `0x00F3`) transitions across `HvCallVtlCall` to remove protected page via `securekernel!SkmmRemoveProtectedPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F3`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x100`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRemoveProtectedPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F3` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_VIOLATION`, `STATUS_SHARING_VIOLATION`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F3U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F3U;
```

### `securekernel!SecureCallCopyProtectedPage`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F4` | **RVA:** `0x65FC4` | **Kernel Handler:** `securekernel!securekernel!SkmmCopyProtectedPage`

VTL0-to-VTL1 secure call `SecureCallCopyProtectedPage` (service `0x00F4`) transitions across `HvCallVtlCall` to copie protected page via `securekernel!SkmmCopyProtectedPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F4`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslCopyProtectedPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F4` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F4U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F4U;
```

### `securekernel!SecureCallWriteProtectedPage`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F5` | **RVA:** `0x66ADC` | **Kernel Handler:** `securekernel!securekernel!SkmmWriteProtectedPage`

VTL0-to-VTL1 secure call `SecureCallWriteProtectedPage` (service `0x00F5`) transitions across `HvCallVtlCall` to write protected page via `securekernel!SkmmWriteProtectedPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F5`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslWriteProtectedPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F5` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_VIOLATION`, `STATUS_OPERATION_IN_PROGRESS`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F5U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F5U;
```

### `securekernel!SecureCallRegisterProtectedPage`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F6` | **RVA:** `0x66488` | **Kernel Handler:** `securekernel!securekernel!SkmmRegisterProtectedPage`

VTL0-to-VTL1 secure call `SecureCallRegisterProtectedPage` (service `0x00F6`) transitions across `HvCallVtlCall` to register protected page via `securekernel!SkmmRegisterProtectedPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F6`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRegisterProtectedPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F6` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F6U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F6U;
```

### `securekernel!SecureCallSetPrivilegedPte`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F7` | **RVA:** `0x6662C` | **Kernel Handler:** `securekernel!securekernel!SkmmSetProtectedPte`

VTL0-to-VTL1 secure call `SecureCallSetPrivilegedPte` (service `0x00F7`) transitions across `HvCallVtlCall` to configure privileged pte via `securekernel!SkmmSetProtectedPte`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F7`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x800000`, `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSetPrivilegedPte`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F7` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_PTE_CHANGE_NOT_COMPLETED`, `STATUS_ACCESS_VIOLATION`, `STATUS_SHARING_VIOLATION`, `STATUS_ACCESS_DENIED`, `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F7U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F7U;
```

### `securekernel!SecureCallQueryPrivilegedAccessedState`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F8` | **RVA:** `0x6245C` | **Kernel Handler:** `securekernel!securekernel!SkmmQueryPrivilegedAccessState`

VTL0-to-VTL1 secure call `SecureCallQueryPrivilegedAccessedState` (service `0x00F8`) transitions across `HvCallVtlCall` to querie privileged accessed state via `securekernel!SkmmQueryPrivilegedAccessState`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F8`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `prevValue & 0x800`, `prevValue & 0x801`, `prevValue & 0x100`, `prevValue & 0x20`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQueryPrivilegedAccessedState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F8` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F8U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F8U;
```

### `securekernel!SecureCallValidateProtectedPageTables`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00F9` | **RVA:** `0x6A034` | **Kernel Handler:** `securekernel!securekernel!SkmmValidateProtectedPageTables`

VTL0-to-VTL1 secure call `SecureCallValidateProtectedPageTables` (service `0x00F9`) transitions across `HvCallVtlCall` to validate protected page tables via `securekernel!SkmmValidateProtectedPageTables`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00F9`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00F9` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00F9U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00F9U;
```

### `securekernel!SecureCallMakeProtectedPageExecutable`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00FA` | **RVA:** `0x64794` | **Kernel Handler:** `securekernel!securekernel!SkmiDemandFillNormalKernelPage`

VTL0-to-VTL1 secure call `SecureCallMakeProtectedPageExecutable` (service `0x00FA`) transitions across `HvCallVtlCall` to implement make protected page executable via `securekernel!SkmiDemandFillNormalKernelPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00FA`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslMakeProtectedPageExecutable`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00FA` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_VIOLATION`, `STATUS_SHARING_VIOLATION`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00FAU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00FAU;
```

### `securekernel!SecureCallGetNestedPageProtectionFlags`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00FB` | **RVA:** `0x45360` | **Kernel Handler:** `securekernel!securekernel!SkmmQueryStrongCodeFeatures`

VTL0-to-VTL1 secure call `SecureCallGetNestedPageProtectionFlags` (service `0x00FB`) transitions across `HvCallVtlCall` to retrieve nested page protection flags via `securekernel!SkmmQueryStrongCodeFeatures`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00FB`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x10`, `SkmiFlags & 0x1000`, `SkmiFlags & 0x20`, `SkmiFlags & 0x40`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslGetNestedPageProtectionFlags`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00FB` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00FBU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00FBU;
```

### `securekernel!SecureCallIumEfiRuntimeService`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00FC` | **RVA:** `0x7CCA8` | **Kernel Handler:** `securekernel!securekernel!SkhalEfiInvokeRuntimeService`

VTL0-to-VTL1 secure call `SecureCallIumEfiRuntimeService` (service `0x00FC`) transitions across `HvCallVtlCall` to implement ium EFI runtime service via `securekernel!SkhalEfiInvokeRuntimeService`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00FC`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslIumEfiRuntimeService`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00FC` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_IMPLEMENTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00FCU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00FCU;
```

### `securekernel!SecureCallCollectLivedump`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00FD` | **RVA:** `0xB3E58` | **Kernel Handler:** `securekernel!securekernel!SkLiveDumpCollect`

VTL0-to-VTL1 secure call `SecureCallCollectLivedump` (service `0x00FD`) transitions across `HvCallVtlCall` to implement collect livedump via `securekernel!SkLiveDumpCollect`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00FD`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!HvlCollectLivedump`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00FD` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00FDU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00FDU;
```

### `securekernel!SecureCallRegisterLogPages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00FE` | **RVA:** `0x63330` | **Kernel Handler:** `securekernel!securekernel!SkmmRegisterFailureLog`

VTL0-to-VTL1 secure call `SecureCallRegisterLogPages` (service `0x00FE`) transitions across `HvCallVtlCall` to register log pages via `securekernel!SkmmRegisterFailureLog`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00FE`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRegisterLogPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00FE` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_CONFLICTING_ADDRESSES`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00FEU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00FEU;
```

### `securekernel!SecureCallReclaimPartitionPages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x00FF` | **RVA:** `0x62D90` | **Kernel Handler:** `securekernel!securekernel!SkmiObtainPartition`

VTL0-to-VTL1 secure call `SecureCallReclaimPartitionPages` (service `0x00FF`) transitions across `HvCallVtlCall` to implement reclaim partition pages via `securekernel!SkmiObtainPartition`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x00FF`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkmiObtainPartition`, `securekernel!SkmiReclaimPartitionPages`, `securekernel!SkmiDereferencePartition`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslReclaimPartitionPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x00FF` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_FOUND`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x00FFU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x00FFU;
```

### `securekernel!SecureCallBindNtIum`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0100` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallBindNtIum` (service `0x0100`) transitions across `HvCallVtlCall` to bind NT ium in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0100`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0100`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslBindNtIum`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0100` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0100U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0100U;
```

### `securekernel!SecureCallSetPlaceholderPages`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0101` | **RVA:** `0x1EC90` | **Kernel Handler:** `securekernel!securekernel!SKMI_SECURITY`

VTL0-to-VTL1 secure call `SecureCallSetPlaceholderPages` (service `0x0101`) transitions across `HvCallVtlCall` to configure placeholder pages via `securekernel!SKMI_SECURITY`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0101`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SKMI_SECURITY`, `securekernel!SkmiPlaceholderPfnClass`, `securekernel!SkmiInterlockedFillPfnEntries`, `securekernel!SkmiProtectPlaceholderPages`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSetPlaceholderPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0101` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0101U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0101U;
```

### `securekernel!SecureCallQuerySecureSpeculationInformation`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0102` | **RVA:** `0x8F834` | **Kernel Handler:** `securekernel!securekernel!SkeQuerySpeculationFeaturesInformation`

VTL0-to-VTL1 secure call `SecureCallQuerySecureSpeculationInformation` (service `0x0102`) transitions across `HvCallVtlCall` to querie secure speculation information via `securekernel!SkeQuerySpeculationFeaturesInformation`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0102`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkiSpeculationFeatures & 0x10000`, `SkiSpeculationFeatures & 0x20000`, `SkiSpeculationFeatures & 0x10`, `SkiSpeculationFeatures & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!KeQuerySecureSpeculationInformation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0102` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0102U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0102U;
```

### `securekernel!SecureCallMiProtectDriverSectionPte`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0103` | **RVA:** `0x66180` | **Kernel Handler:** `securekernel!securekernel!SkmmProtectKernelDataPage`

VTL0-to-VTL1 secure call `SecureCallMiProtectDriverSectionPte` (service `0x0103`) transitions across `HvCallVtlCall` to implement mi protect driver section pte via `securekernel!SkmmProtectKernelDataPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0103`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `prevValue & 0x800`, `prevValue & 0x100`, `prevValue & 0x400`, `SkmiFlags & 0x400000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!MiProtectDriverSectionPte`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0103` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_CONFLICTING_ADDRESSES`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0103U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0103U;
```

### `securekernel!SecureCallExemptSecurePteRange`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0104` | **RVA:** `0xEE8F0` | **Kernel Handler:** `securekernel!securekernel!SkeLowerIrql`

VTL0-to-VTL1 secure call `SecureCallExemptSecurePteRange` (service `0x0104`) transitions across `HvCallVtlCall` to implement exempt secure pte range via `securekernel!SkeLowerIrql`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0104`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~17 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslExemptSecurePteRange`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0104` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0104U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0104U;
```

### `securekernel!SecureCallVerifyPage`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0105` | **RVA:** `0x9DAE4` | **Kernel Handler:** `securekernel!securekernel!SkpgVerifyPage`

VTL0-to-VTL1 secure call `SecureCallVerifyPage` (service `0x0105`) transitions across `HvCallVtlCall` to verifie page via `securekernel!SkpgVerifyPage`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0105`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslVerifyPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0105` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_INFO_CLASS`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_RETRY`, `STATUS_WAIT_2`, `STATUS_ACCESS_VIOLATION`, `STATUS_NOT_FOUND`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0105U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0105U;
```

### `securekernel!SecureCallPrepareForSecureHibernate`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0106` | **RVA:** `0xB0DB8` | **Kernel Handler:** `securekernel!securekernel!SkPrepareForHibernate`

VTL0-to-VTL1 secure call `SecureCallPrepareForSecureHibernate` (service `0x0106`) transitions across `HvCallVtlCall` to prepare for secure hibernate via `securekernel!SkPrepareForHibernate`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0106`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_Sk_3404 & 0x10`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!HvlPrepareForSecureHibernate`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0106` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0106U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0106U;
```

### `securekernel!SecureCallPrepareForRootCrashdump`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0107` | **RVA:** `0xB0C54` | **Kernel Handler:** `securekernel!securekernel!SkPrepareForCrashDump`

VTL0-to-VTL1 secure call `SecureCallPrepareForRootCrashdump` (service `0x0107`) transitions across `HvCallVtlCall` to prepare for root crashdump via `securekernel!SkPrepareForCrashDump`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0107`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!HvlPrepareForRootCrashdump`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0107` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0107U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0107U;
```

### `securekernel!SecureCallReportBugCheckProgress`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0108` | **RVA:** `0x7CF38` | **Kernel Handler:** `securekernel!securekernel!SkhalReportBugCheckProgress`

VTL0-to-VTL1 secure call `SecureCallReportBugCheckProgress` (service `0x0108`) transitions across `HvCallVtlCall` to report bug check progress via `securekernel!SkhalReportBugCheckProgress`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0108`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~16 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslReportBugCheckProgress`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0108` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_IMPLEMENTED`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0108U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0108U;
```

### `securekernel!SecureCallSwapHiberShadowStacks`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0109` | **RVA:** `0x909A0` | **Kernel Handler:** `securekernel!securekernel!SkeSwapHiberShadowStacks`

VTL0-to-VTL1 secure call `SecureCallSwapHiberShadowStacks` (service `0x0109`) transitions across `HvCallVtlCall` to swap hiber shadow stacks via `securekernel!SkeSwapHiberShadowStacks`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0109`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `SkmiFlags & 0x80000`, `NtSsp & 0xFFFFF000`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSwapHiberShadowStacks`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0109` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_WAIT_2`, `STATUS_WAIT_3`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0109U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0109U;
```

### `securekernel!SecureCallQueryTscAdjustment`

**Kind:** `Vtl1SecureCall` | **Code:** `0x010A` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallQueryTscAdjustment` (service `0x010A`) transitions across `HvCallVtlCall` to querie tsc adjustment in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x010A`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x010A`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQueryTscAdjustment`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x010A` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x010AU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x010AU;
```

### `securekernel!SecureCallNotifyShutdown`

**Kind:** `Vtl1SecureCall` | **Code:** `0x010B` | **RVA:** `0x1A740` | **Kernel Handler:** `securekernel!securekernel!RtlpAcquireSRWLockSharedContended`

VTL0-to-VTL1 secure call `SecureCallNotifyShutdown` (service `0x010B`) transitions across `HvCallVtlCall` to dispatches notification for shutdown via `securekernel!RtlpAcquireSRWLockSharedContended`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x010B`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Executes 9 conditional branch(es) and 4 loop(s) across ~106 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslNotifyShutdown`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x010B` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x010BU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x010BU;
```

### `securekernel!SecureCallGetSecurePciEnabled`

**Kind:** `Vtl1SecureCall` | **Code:** `0x010C` | **RVA:** `0x7DB74` | **Kernel Handler:** `securekernel!securekernel!SkhalPciEnabled`

VTL0-to-VTL1 secure call `SecureCallGetSecurePciEnabled` (service `0x010C`) transitions across `HvCallVtlCall` to retrieve secure pci enabled via `securekernel!SkhalPciEnabled`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x010C`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkhalPciEnabled`, `securekernel!SkhalpPciFindFunctionInTree`, `securekernel!SkhalpPciReleaseSegmentFunctionTreeLock`, `securekernel!SkpnpGetDmaTargetsExposedToVtl0`; Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (2 across corpus):** `ntoskrnl!ntoskrnl!VslGetSecurePciDeviceAlternateFunctionNumberForVtl0Dma`, `ntoskrnl!ntoskrnl!VslGetSecurePciEnabled`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x010C` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x010CU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x010CU;
```

### `securekernel!SecureCallAccessPciDevice`

**Kind:** `Vtl1SecureCall` | **Code:** `0x010D` | **RVA:** `0x7D924` | **Kernel Handler:** `securekernel!securekernel!SkhalAccessPciDevice`

VTL0-to-VTL1 secure call `SecureCallAccessPciDevice` (service `0x010D`) transitions across `HvCallVtlCall` to implement access pci device via `securekernel!SkhalAccessPciDevice`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x010D`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `ntoskrnl!ntoskrnl!VslAccessPciDevice`, `ntoskrnl!ntoskrnl!HalpPCIConfig`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x010D` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_IMPLEMENTED`, `STATUS_NO_SUCH_DEVICE`, `STATUS_INVALID_DEVICE_REQUEST`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x010DU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x010DU;
```

### `securekernel!SecureCallGetSecurePciDeviceBootConfiguration`

**Kind:** `Vtl1SecureCall` | **Code:** `0x010E` | **RVA:** `0x7F9B4` | **Kernel Handler:** `securekernel!securekernel!SkhalpPciAcquireSegmentFunctionTreeLock`

VTL0-to-VTL1 secure call `SecureCallGetSecurePciDeviceBootConfiguration` (service `0x010E`) transitions across `HvCallVtlCall` to retrieve secure pci device boot configuration via `securekernel!SkhalpPciAcquireSegmentFunctionTreeLock`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x010E`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!SkhalpPciAcquireSegmentFunctionTreeLock`, `securekernel!SkhalpPciFindFunctionInTree`, `securekernel!SkhalpPciReleaseSegmentFunctionTreeLock`; Executes 1 conditional branch(es) and 1 loop(s) across ~22 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslGetSecurePciDeviceBootConfiguration`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x010E` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x010EU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x010EU;
```

### `securekernel!SecureCallNotifyDebugDeviceAvailable`

**Kind:** `Vtl1SecureCall` | **Code:** `0x010F` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallNotifyDebugDeviceAvailable` (service `0x010F`) transitions across `HvCallVtlCall` to dispatches notification for debug device available in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x010F`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x010F`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!HvlNotifyDebugDeviceAvailable`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x010F` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x010FU);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x010FU;
```

### `securekernel!SecureCallKsrEnterIumSecureMode`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0110` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallKsrEnterIumSecureMode` (service `0x0110`) transitions across `HvCallVtlCall` to implement ksr enter ium secure mode in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0110`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0110`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslpKsrEnterIumSecureMode`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0110` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0110U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0110U;
```

### `securekernel!SecureCallSvcEnterIumSecureMode`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0111` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallSvcEnterIumSecureMode` (service `0x0111`) transitions across `HvCallVtlCall` to implement svc enter ium secure mode in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0111`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0111`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslSvcEnterIumSecureMode`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0111` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0111U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0111U;
```

### `securekernel!SecureCallKernelShadowStackAssist`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0113` | **RVA:** `0x61934` | **Kernel Handler:** `securekernel!securekernel!SkmmNtKernelShadowStackAssist`

VTL0-to-VTL1 secure call `SecureCallKernelShadowStackAssist` (service `0x0113`) transitions across `HvCallVtlCall` to implement kernel shadow stack assist via `securekernel!SkmmNtKernelShadowStackAssist`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0113`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Dispatches `switch (a1)` across 6 case(s) (incl. `0`, `1`, `2`, `3`, `4`, `5`); Checks flag/bitmask branch(es): `SkmiFlags & 0x80000`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslKernelShadowStackAssist`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0113` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0113U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0113U;
```

### `securekernel!SecureCallRequestSecureKernelDebuggerBreakIn`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0114` | **RVA:** `0x27D84` | **Kernel Handler:** `securekernel!securekernel!SkpnppSwdValidateTrustlet`

VTL0-to-VTL1 secure call `SecureCallRequestSecureKernelDebuggerBreakIn` (service `0x0114`) transitions across `HvCallVtlCall` to implement request secure kernel debugger break in via `securekernel!SkpnppSwdValidateTrustlet`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0114`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Trivial constant-return stub returning `0`.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslRequestSecureKernelDebuggerBreakIn`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0114` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0114U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0114U;
```

### `securekernel!SecureCallConfigureSecureAtsDevice`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0115` | **RVA:** `0x7D9E8` | **Kernel Handler:** `securekernel!securekernel!SkhalConfigureSecureAtsDevice`

VTL0-to-VTL1 secure call `SecureCallConfigureSecureAtsDevice` (service `0x0115`) transitions across `HvCallVtlCall` to implement configure secure ats device via `securekernel!SkhalConfigureSecureAtsDevice`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0115`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslConfigureSecureAtsDevice`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0115` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_NO_SUCH_DEVICE`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_DEVICE_STATE`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0115U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0115U;
```

### `securekernel!SecureCallTerminateSecureServices`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0116` | **RVA:** `0xB3168` | **Kernel Handler:** `securekernel!securekernel!SkTerminate`

VTL0-to-VTL1 secure call `SecureCallTerminateSecureServices` (service `0x0116`) transitions across `HvCallVtlCall` to terminate secure services via `securekernel!SkTerminate`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0116`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslTerminateSecureServices`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0116` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0116U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0116U;
```

### `securekernel!SecureCallQueryRuntimeAttestationReport`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0117` | **RVA:** `0xAD054` | **Kernel Handler:** `securekernel!securekernel!SkProduceRuntimeSignedReport`

VTL0-to-VTL1 secure call `SecureCallQueryRuntimeAttestationReport` (service `0x0117`) transitions across `HvCallVtlCall` to querie runtime attestation report via `securekernel!SkProduceRuntimeSignedReport`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0117`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslQueryRuntimeAttestationReport`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0117` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INTERNAL_ERROR`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INTEGER_OVERFLOW`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0117U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0117U;
```

### `securekernel!SecureCallTestRoutine`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0700` | **RVA:** `0x0` | **Kernel Handler:** `securekernel!IumInvokeSecureService`

VTL0-to-VTL1 secure call `SecureCallTestRoutine` (service `0x0700`) transitions across `HvCallVtlCall` to implement test routine in `securekernel.exe`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0700`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x137F0`).
- **Internal Behavior / Modes:** Direct VTL0->VTL1 secure call dispatch into `securekernel!IumInvokeSecureService` (`0x0700`)..
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslTestRoutine`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0700` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0700U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0700U;
```

### `securekernel!SecureCallStartSecurePageIteration`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0800` | **RVA:** `0xB10F4` | **Kernel Handler:** `securekernel!securekernel!SkStartSecurePageIteration`

VTL0-to-VTL1 secure call `SecureCallStartSecurePageIteration` (service `0x0800`) transitions across `HvCallVtlCall` to start secure page iteration via `securekernel!SkStartSecurePageIteration`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0800`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x27D90`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslStartSecurePageIteration`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0800` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0800U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0800U;
```

### `securekernel!SecureCallEndSecurePageListIteration`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0801` | **RVA:** `0xAFE50` | **Kernel Handler:** `securekernel!securekernel!SkEndSecurePageIteration`

VTL0-to-VTL1 secure call `SecureCallEndSecurePageListIteration` (service `0x0801`) transitions across `HvCallVtlCall` to complete secure page list iteration via `securekernel!SkEndSecurePageIteration`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0801`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x27D90`).
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!HvlpEndSecurePageListIteration`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0801` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0801U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0801U;
```

### `securekernel!SecureCallGetSecurePageList`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0802` | **RVA:** `0xB023C` | **Kernel Handler:** `securekernel!securekernel!SkGetSecurePageList`

VTL0-to-VTL1 secure call `SecureCallGetSecurePageList` (service `0x0802`) transitions across `HvCallVtlCall` to retrieve secure page list via `securekernel!SkGetSecurePageList`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0802`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x27D90`).
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `g_Sk_3404 & 0x20`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!VslGetSecurePageList`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0802` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MORE_ENTRIES`, `STATUS_INVALID_DEVICE_STATE`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0802U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0802U;
```

### `securekernel!SecureCallResumeFromRootCrashdump`

**Kind:** `Vtl1SecureCall` | **Code:** `0x0803` | **RVA:** `0x92C18` | **Kernel Handler:** `securekernel!securekernel!ShvlExitMinimalDispatchLoop`

VTL0-to-VTL1 secure call `SecureCallResumeFromRootCrashdump` (service `0x0803`) transitions across `HvCallVtlCall` to resume from root crashdump via `securekernel!ShvlExitMinimalDispatchLoop`, returning `NTSTATUS` via `HvCallVtlReturn`.

- **Boundary Transition:** VTL0 `ntoskrnl!Vsl*` populates a `0x68`-byte `VslSecureCallPacket` (`callId = 0x0803`) and executes `HvCallVtlCall` (`0x0011`, `vmcall`/`vmmcall`) into VTL1 `securekernel!IumInvokeSecureService` (`0x27D90`).
- **Internal Behavior / Modes:** Dispatches through handler chain: `securekernel!ShvlExitMinimalDispatchLoop`, `securekernel!SkeResumeTimers`, `securekernel!SkpSetHiberCrashState`; Executes 1 conditional branch(es) and 0 loop(s) across ~12 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!ntoskrnl!HvlResumeFromRootCrashdump`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `packet` | `VslSecureCallPacket*` | `inout` | `8/4B` | 104-byte (`0x68` B) VTL0->VTL1 call packet carrying secure call ID `0x0803` and up to 12 `uint64_t` payload slots. |

- **Returns:** `NTSTATUS` written back via VTL return (`HvCallVtlReturn` `0x0012`).
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* sc = CbNt::Native::Builds::Win11_26340_10032::FindSecureCallById(0x0803U);
CbNt::Native::VslSecureCallPacket pkt{};
pkt.callId = 0x0803U;
```

### `vtl1_syscall!NtWorkerFactoryWorkerReady`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0001` | **RVA:** `0xA349C` | **Kernel Handler:** `securekernel!NtWorkerFactoryWorkerReady`

VTL1 trustlet syscall `NtWorkerFactoryWorkerReady` (`0x0001`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtWorkerFactoryWorkerReady` (`0xA349C`) for `worker factory worker ready`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0001`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtWorkerFactoryWorkerReady`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~30 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtWorkerFactoryWorkerReady");
```

### `vtl1_syscall!NtWaitForSingleObject`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0004` | **RVA:** `0x8D290` | **Kernel Handler:** `securekernel!NtWaitForSingleObject`

VTL1 trustlet syscall `NtWaitForSingleObject` (`0x0004`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtWaitForSingleObject` (`0x8D290`) for `wait for single object`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0004`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtWaitForSingleObject`.
- **Internal Behavior / Modes:** Acquires synchronization primitive(s): `NtWaitForSingleObject`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtWaitForSingleObject");
```

### `vtl1_syscall!NtReleaseSemaphore`

**Kind:** `Vtl1Syscall` | **SSN:** `0x000A` | **RVA:** `0x8D07C` | **Kernel Handler:** `securekernel!NtReleaseSemaphore`

VTL1 trustlet syscall `NtReleaseSemaphore` (`0x000A`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtReleaseSemaphore` (`0x8D07C`) for `release semaphore`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x000A`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtReleaseSemaphore`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_SEMAPHORE_LIMIT_EXCEEDED`, `STATUS_INVALID_HANDLE`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtReleaseSemaphore");
```

### `vtl1_syscall!NtSetInformationThread`

**Kind:** `Vtl1Syscall` | **SSN:** `0x000D` | **RVA:** `0xA4190` | **Kernel Handler:** `securekernel!NtSetInformationThread`

VTL1 trustlet syscall `NtSetInformationThread` (`0x000D`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtSetInformationThread` (`0xA4190`) for `set information thread`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x000D`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtSetInformationThread`.
- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `NtCurrentThread`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtSetInformationThread");
```

### `vtl1_syscall!NtSetEvent`

**Kind:** `Vtl1Syscall` | **SSN:** `0x000E` | **RVA:** `0x8D134` | **Kernel Handler:** `securekernel!NtSetEvent`

VTL1 trustlet syscall `NtSetEvent` (`0x000E`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtSetEvent` (`0x8D134`) for `set event`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x000E`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtSetEvent`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtSetEvent");
```

### `vtl1_syscall!NtClose`

**Kind:** `Vtl1Syscall` | **SSN:** `0x000F` | **RVA:** `0x96830` | **Kernel Handler:** `securekernel!NtClose`

VTL1 trustlet syscall `NtClose` (`0x000F`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtClose` (`0x96830`) for `close`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x000F`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtClose`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtClose");
```

### `vtl1_syscall!NtOpenKey`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0012` | **RVA:** `0x2640C` | **Kernel Handler:** `securekernel!NtOpenKey`

VTL1 trustlet syscall `NtOpenKey` (`0x0012`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtOpenKey` (`0x2640C`) for `open key`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0012`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtOpenKey`.
- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_NOT_FOUND`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtOpenKey");
```

### `vtl1_syscall!NtAllocateVirtualMemory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0018` | **RVA:** `0x50014` | **Kernel Handler:** `securekernel!NtAllocateVirtualMemory`

VTL1 trustlet syscall `NtAllocateVirtualMemory` (`0x0018`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAllocateVirtualMemory` (`0x50014`) for `allocate virtual memory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0018`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAllocateVirtualMemory`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_3`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAllocateVirtualMemory");
```

### `vtl1_syscall!NtQueryInformationProcess`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0019` | **RVA:** `0xA3C08` | **Kernel Handler:** `securekernel!NtQueryInformationProcess`

VTL1 trustlet syscall `NtQueryInformationProcess` (`0x0019`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryInformationProcess` (`0xA3C08`) for `query information process`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0019`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryInformationProcess`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Checks flag/bitmask branch(es): `StackBase & 0x200`.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryInformationProcess");
```

### `vtl1_syscall!NtSetInformationProcess`

**Kind:** `Vtl1Syscall` | **SSN:** `0x001C` | **RVA:** `0xA3FE8` | **Kernel Handler:** `securekernel!NtSetInformationProcess`

VTL1 trustlet syscall `NtSetInformationProcess` (`0x001C`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtSetInformationProcess` (`0xA3FE8`) for `set information process`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x001C`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtSetInformationProcess`.
- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `NtCurrentProcess`; Checks flag/bitmask branch(es): `StackBase & 0x200`.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_MORE_PROCESSING_REQUIRED`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtSetInformationProcess");
```

### `vtl1_syscall!NtFreeVirtualMemory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x001E` | **RVA:** `0x502FC` | **Kernel Handler:** `securekernel!NtFreeVirtualMemory`

VTL1 trustlet syscall `NtFreeVirtualMemory` (`0x001E`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtFreeVirtualMemory` (`0x502FC`) for `free virtual memory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x001E`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtFreeVirtualMemory`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `FreeType & 0xFFFF3FFF`, `FreeType & 0xC000`, `FreeType & 0x8000`; Acquires synchronization primitive(s): `RtlAcquireSRWLockExclusive`.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_1`, `STATUS_INVALID_PARAMETER_4`, `STATUS_CONFLICTING_ADDRESSES`, `STATUS_FREE_VM_NOT_AT_BASE`, `STATUS_UNABLE_TO_DELETE_SECTION`, `STATUS_UNABLE_TO_FREE_VM`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtFreeVirtualMemory");
```

### `vtl1_syscall!NtQueryInformationToken`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0021` | **RVA:** `0x26600` | **Kernel Handler:** `securekernel!NtQueryInformationToken`

VTL1 trustlet syscall `NtQueryInformationToken` (`0x0021`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryInformationToken` (`0x26600`) for `query information token`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0021`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryInformationToken`.
- **Internal Behavior / Modes:** Dispatches `switch (TokenInformationClass)` across 1 case(s) (incl. `MaxTokenInfoClass`).

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryInformationToken");
```

### `vtl1_syscall!NtQueryVirtualMemory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0023` | **RVA:** `0x507E0` | **Kernel Handler:** `securekernel!NtQueryVirtualMemory`

VTL1 trustlet syscall `NtQueryVirtualMemory` (`0x0023`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryVirtualMemory` (`0x507E0`) for `query virtual memory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0023`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryVirtualMemory`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~23 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_1`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryVirtualMemory");
```

### `vtl1_syscall!NtOpenThreadToken`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0024` | **RVA:** `0x2641C` | **Kernel Handler:** `securekernel!NtOpenThreadToken`

VTL1 trustlet syscall `NtOpenThreadToken` (`0x0024`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtOpenThreadToken` (`0x2641C`) for `open thread token`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0024`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtOpenThreadToken`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~27 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtOpenThreadToken");
```

### `vtl1_syscall!NtQueryInformationThread`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0025` | **RVA:** `0xA3E24` | **Kernel Handler:** `securekernel!NtQueryInformationThread`

VTL1 trustlet syscall `NtQueryInformationThread` (`0x0025`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryInformationThread` (`0xA3E24`) for `query information thread`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0025`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryInformationThread`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Handles standard pseudo-handle(s): `NtCurrentThread`.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryInformationThread");
```

### `vtl1_syscall!NtMapViewOfSection`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0028` | **RVA:** `0x47918` | **Kernel Handler:** `securekernel!NtMapViewOfSection`

VTL1 trustlet syscall `NtMapViewOfSection` (`0x0028`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtMapViewOfSection` (`0x47918`) for `map view of section`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0028`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtMapViewOfSection`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `QuadPart & 0xFFF`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_PARAMETER_4`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INVALID_IMAGE_HASH`, `STATUS_INVALID_PARAMETER_5`, `STATUS_INVALID_PAGE_PROTECTION`, `STATUS_INVALID_PARAMETER_7`, `STATUS_INVALID_PARAMETER_6`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtMapViewOfSection");
```

### `vtl1_syscall!NtUnmapViewOfSection`

**Kind:** `Vtl1Syscall` | **SSN:** `0x002A` | **RVA:** `0x47CA8` | **Kernel Handler:** `securekernel!NtUnmapViewOfSection`

VTL1 trustlet syscall `NtUnmapViewOfSection` (`0x002A`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtUnmapViewOfSection` (`0x47CA8`) for `unmap view of section`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x002A`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtUnmapViewOfSection`.
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtUnmapViewOfSection");
```

### `vtl1_syscall!NtTerminateProcess`

**Kind:** `Vtl1Syscall` | **SSN:** `0x002C` | **RVA:** `0x8ECD8` | **Kernel Handler:** `securekernel!NtTerminateProcess`

VTL1 trustlet syscall `NtTerminateProcess` (`0x002C`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtTerminateProcess` (`0x8ECD8`) for `terminate process`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x002C`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtTerminateProcess`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `StackBase & 0x200`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_CANT_TERMINATE_SELF`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtTerminateProcess");
```

### `vtl1_syscall!NtQueryPerformanceCounter`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0031` | **RVA:** `0xAE118` | **Kernel Handler:** `securekernel!NtQueryPerformanceCounter`

VTL1 trustlet syscall `NtQueryPerformanceCounter` (`0x0031`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryPerformanceCounter` (`0xAE118`) for `query performance counter`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0031`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryPerformanceCounter`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryPerformanceCounter");
```

### `vtl1_syscall!NtQuerySystemInformation`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0036` | **RVA:** `0x2676C` | **Kernel Handler:** `securekernel!NtQuerySystemInformation`

VTL1 trustlet syscall `NtQuerySystemInformation` (`0x0036`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQuerySystemInformation` (`0x2676C`) for `query system information`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0036`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQuerySystemInformation`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Dispatches `switch (v12)` across 13 case(s) (incl. `165`, `171`, `197`, `237`, `145`, `1`).

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_INFO_CLASS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_NOT_SUPPORTED`, `STATUS_BUFFER_OVERFLOW`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQuerySystemInformation");
```

### `vtl1_syscall!NtDuplicateObject`

**Kind:** `Vtl1Syscall` | **SSN:** `0x003C` | **RVA:** `0x968A0` | **Kernel Handler:** `securekernel!NtDuplicateObject`

VTL1 trustlet syscall `NtDuplicateObject` (`0x003C`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtDuplicateObject` (`0x968A0`) for `duplicate object`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x003C`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtDuplicateObject`.
- **Internal Behavior / Modes:** Handles standard pseudo-handle(s): `NtCurrentThread`; Checks flag/bitmask branch(es): `HandleAttributes & 0x200`.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_ACCESS_DENIED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtDuplicateObject");
```

### `vtl1_syscall!NtClearEvent`

**Kind:** `Vtl1Syscall` | **SSN:** `0x003E` | **RVA:** `0x8CB74` | **Kernel Handler:** `securekernel!NtClearEvent`

VTL1 trustlet syscall `NtClearEvent` (`0x003E`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtClearEvent` (`0x8CB74`) for `clear event`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x003E`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtClearEvent`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtClearEvent");
```

### `vtl1_syscall!NtContinue`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0043` | **RVA:** `0xEC220` | **Kernel Handler:** `securekernel!NtContinue`

VTL1 trustlet syscall `NtContinue` (`0x0043`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtContinue` (`0xEC220`) for `continue`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0043`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtContinue`.
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtContinue");
```

### `vtl1_syscall!NtCreateEvent`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0048` | **RVA:** `0x8CC4C` | **Kernel Handler:** `securekernel!NtCreateEvent`

VTL1 trustlet syscall `NtCreateEvent` (`0x0048`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtCreateEvent` (`0x8CC4C`) for `create event`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0048`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtCreateEvent`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtCreateEvent");
```

### `vtl1_syscall!NtQueryVolumeInformationFile`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0049` | **RVA:** `0x26E00` | **Kernel Handler:** `securekernel!NtQueryVolumeInformationFile`

VTL1 trustlet syscall `NtQueryVolumeInformationFile` (`0x0049`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryVolumeInformationFile` (`0x26E00`) for `query volume information file`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0049`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryVolumeInformationFile`.
- **Internal Behavior / Modes:** Executes 4 conditional branch(es) and 0 loop(s) across ~35 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryVolumeInformationFile");
```

### `vtl1_syscall!NtCreateSection`

**Kind:** `Vtl1Syscall` | **SSN:** `0x004A` | **RVA:** `0x477E0` | **Kernel Handler:** `securekernel!NtCreateSection`

VTL1 trustlet syscall `NtCreateSection` (`0x004A`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtCreateSection` (`0x477E0`) for `create section`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x004A`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtCreateSection`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `AllocationAttributes & 0x1000000`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_6`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtCreateSection");
```

### `vtl1_syscall!NtProtectVirtualMemory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0050` | **RVA:** `0x506F4` | **Kernel Handler:** `securekernel!NtProtectVirtualMemory`

VTL1 trustlet syscall `NtProtectVirtualMemory` (`0x0050`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtProtectVirtualMemory` (`0x506F4`) for `protect virtual memory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0050`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtProtectVirtualMemory`.
- **Internal Behavior / Modes:** Executes 5 conditional branch(es) and 0 loop(s) across ~46 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_1`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtProtectVirtualMemory");
```

### `vtl1_syscall!NtTerminateThread`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0053` | **RVA:** `0x8DB3C` | **Kernel Handler:** `securekernel!NtTerminateThread`

VTL1 trustlet syscall `NtTerminateThread` (`0x0053`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtTerminateThread` (`0x8DB3C`) for `terminate thread`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0053`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtTerminateThread`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_CANT_TERMINATE_SELF`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtTerminateThread");
```

### `vtl1_syscall!NtAlertMultipleThreadByThreadId`

**Kind:** `Vtl1Syscall` | **SSN:** `0x006E` | **RVA:** `0x8C90C` | **Kernel Handler:** `securekernel!NtAlertMultipleThreadByThreadId`

VTL1 trustlet syscall `NtAlertMultipleThreadByThreadId` (`0x006E`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlertMultipleThreadByThreadId` (`0x8C90C`) for `alert multiple thread by thread id`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x006E`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlertMultipleThreadByThreadId`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NO_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlertMultipleThreadByThreadId");
```

### `vtl1_syscall!NtAlertThreadByThreadId`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0071` | **RVA:** `0x8CAF0` | **Kernel Handler:** `securekernel!NtAlertThreadByThreadId`

VTL1 trustlet syscall `NtAlertThreadByThreadId` (`0x0071`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlertThreadByThreadId` (`0x8CAF0`) for `alert thread by thread id`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0071`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlertThreadByThreadId`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_ACCESS_DENIED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlertThreadByThreadId");
```

### `vtl1_syscall!NtAlertThreadByThreadIdEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0072` | **RVA:** `0x8CB5C` | **Kernel Handler:** `securekernel!NtAlertThreadByThreadIdEx`

VTL1 trustlet syscall `NtAlertThreadByThreadIdEx` (`0x0072`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlertThreadByThreadIdEx` (`0x8CB5C`) for `alert thread by thread id ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0072`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlertThreadByThreadIdEx`.
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlertThreadByThreadIdEx");
```

### `vtl1_syscall!NtAllocateVirtualMemoryEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0078` | **RVA:** `0x50054` | **Kernel Handler:** `securekernel!NtAllocateVirtualMemoryEx`

VTL1 trustlet syscall `NtAllocateVirtualMemoryEx` (`0x0078`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAllocateVirtualMemoryEx` (`0x50054`) for `allocate virtual memory ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0078`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAllocateVirtualMemoryEx`.
- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `AllocationType & 0xFFEFCFFF`, `AllocationType & 0x3000`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_1`, `STATUS_INVALID_PARAMETER_5`, `STATUS_INVALID_PARAMETER_6`, `STATUS_DYNAMIC_CODE_BLOCKED`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAllocateVirtualMemoryEx");
```

### `vtl1_syscall!NtAlpcAcceptConnectPort`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0079` | **RVA:** `0x27478` | **Kernel Handler:** `securekernel!NtAlpcAcceptConnectPort`

VTL1 trustlet syscall `NtAlpcAcceptConnectPort` (`0x0079`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlpcAcceptConnectPort` (`0x27478`) for `alpc accept connect port`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0079`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlpcAcceptConnectPort`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlpcAcceptConnectPort");
```

### `vtl1_syscall!NtAlpcConnectPort`

**Kind:** `Vtl1Syscall` | **SSN:** `0x007B` | **RVA:** `0x27544` | **Kernel Handler:** `securekernel!NtAlpcConnectPort`

VTL1 trustlet syscall `NtAlpcConnectPort` (`0x007B`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlpcConnectPort` (`0x27544`) for `alpc connect port`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x007B`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlpcConnectPort`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlpcConnectPort");
```

### `vtl1_syscall!NtAlpcQueryInformation`

**Kind:** `Vtl1Syscall` | **SSN:** `0x008B` | **RVA:** `0x276F4` | **Kernel Handler:** `securekernel!NtAlpcQueryInformation`

VTL1 trustlet syscall `NtAlpcQueryInformation` (`0x008B`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlpcQueryInformation` (`0x276F4`) for `alpc query information`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x008B`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlpcQueryInformation`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlpcQueryInformation");
```

### `vtl1_syscall!NtAlpcSendWaitReceivePort`

**Kind:** `Vtl1Syscall` | **SSN:** `0x008E` | **RVA:** `0x27748` | **Kernel Handler:** `securekernel!NtAlpcSendWaitReceivePort`

VTL1 trustlet syscall `NtAlpcSendWaitReceivePort` (`0x008E`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlpcSendWaitReceivePort` (`0x27748`) for `alpc send wait receive port`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x008E`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlpcSendWaitReceivePort`.
- **Internal Behavior / Modes:** Communicates via kernel ALPC port (`NtAlpcSendWaitReceivePort`); Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlpcSendWaitReceivePort");
```

### `vtl1_syscall!NtAlpcSetInformation`

**Kind:** `Vtl1Syscall` | **SSN:** `0x008F` | **RVA:** `0x278CC` | **Kernel Handler:** `securekernel!NtAlpcSetInformation`

VTL1 trustlet syscall `NtAlpcSetInformation` (`0x008F`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAlpcSetInformation` (`0x278CC`) for `alpc set information`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x008F`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAlpcSetInformation`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAlpcSetInformation");
```

### `vtl1_syscall!NtAreMappedFilesTheSame`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0090` | **RVA:** `0x476DC` | **Kernel Handler:** `securekernel!NtAreMappedFilesTheSame`

VTL1 trustlet syscall `NtAreMappedFilesTheSame` (`0x0090`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAreMappedFilesTheSame` (`0x476DC`) for `are mapped files the same`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0090`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAreMappedFilesTheSame`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_ADDRESS`, `STATUS_NOT_MAPPED_VIEW`, `STATUS_NOT_SAME_DEVICE`, `STATUS_SECTION_NOT_IMAGE`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAreMappedFilesTheSame");
```

### `vtl1_syscall!NtAssociateWaitCompletionPacket`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0092` | **RVA:** `0xA3020` | **Kernel Handler:** `securekernel!NtAssociateWaitCompletionPacket`

VTL1 trustlet syscall `NtAssociateWaitCompletionPacket` (`0x0092`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtAssociateWaitCompletionPacket` (`0xA3020`) for `associate wait completion packet`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0092`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtAssociateWaitCompletionPacket`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtAssociateWaitCompletionPacket");
```

### `vtl1_syscall!NtCallEnclave`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0093` | **RVA:** `0xEF2C0` | **Kernel Handler:** `securekernel!NtCallEnclave`

VTL1 trustlet syscall `NtCallEnclave` (`0x0093`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtCallEnclave` (`0xEF2C0`) for `call enclave`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0093`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtCallEnclave`.
- **Internal Behavior / Modes:** Executes 8 conditional branch(es) and 1 loop(s) across ~97 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtCallEnclave");
```

### `vtl1_syscall!NtContinueEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x00A5` | **RVA:** `0xEC230` | **Kernel Handler:** `securekernel!NtContinueEx`

VTL1 trustlet syscall `NtContinueEx` (`0x00A5`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtContinueEx` (`0xEC230`) for `continue ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x00A5`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtContinueEx`.
- **Internal Behavior / Modes:** Executes 10 conditional branch(es) and 1 loop(s) across ~126 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtContinueEx");
```

### `vtl1_syscall!NtCreateSemaphore`

**Kind:** `Vtl1Syscall` | **SSN:** `0x00C7` | **RVA:** `0x8CE5C` | **Kernel Handler:** `securekernel!NtCreateSemaphore`

VTL1 trustlet syscall `NtCreateSemaphore` (`0x00C7`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtCreateSemaphore` (`0x8CE5C`) for `create semaphore`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x00C7`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtCreateSemaphore`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtCreateSemaphore");
```

### `vtl1_syscall!NtCreateThreadEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x00C9` | **RVA:** `0xA3750` | **Kernel Handler:** `securekernel!NtCreateThreadEx`

VTL1 trustlet syscall `NtCreateThreadEx` (`0x00C9`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtCreateThreadEx` (`0xA3750`) for `create thread ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x00C9`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtCreateThreadEx`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_UNSUCCESSFUL`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtCreateThreadEx");
```

### `vtl1_syscall!NtCreateWorkerFactory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x00D5` | **RVA:** `0xA30AC` | **Kernel Handler:** `securekernel!NtCreateWorkerFactory`

VTL1 trustlet syscall `NtCreateWorkerFactory` (`0x00D5`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtCreateWorkerFactory` (`0xA30AC`) for `create worker factory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x00D5`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtCreateWorkerFactory`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtCreateWorkerFactory");
```

### `vtl1_syscall!NtGetCurrentProcessorNumber`

**Kind:** `Vtl1Syscall` | **SSN:** `0x00FC` | **RVA:** `0x25F84` | **Kernel Handler:** `securekernel!NtGetCurrentProcessorNumber`

VTL1 trustlet syscall `NtGetCurrentProcessorNumber` (`0x00FC`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtGetCurrentProcessorNumber` (`0x25F84`) for `get current processor number`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x00FC`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtGetCurrentProcessorNumber`.
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtGetCurrentProcessorNumber");
```

### `vtl1_syscall!NtGetCurrentProcessorNumberEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x00FD` | **RVA:** `0x25F9C` | **Kernel Handler:** `securekernel!NtGetCurrentProcessorNumberEx`

VTL1 trustlet syscall `NtGetCurrentProcessorNumberEx` (`0x00FD`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtGetCurrentProcessorNumberEx` (`0x25F9C`) for `get current processor number ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x00FD`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtGetCurrentProcessorNumberEx`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtGetCurrentProcessorNumberEx");
```

### `vtl1_syscall!NtGetNlsSectionPtr`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0102` | **RVA:** `0x25FF8` | **Kernel Handler:** `securekernel!NtGetNlsSectionPtr`

VTL1 trustlet syscall `NtGetNlsSectionPtr` (`0x0102`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtGetNlsSectionPtr` (`0x25FF8`) for `get nls section ptr`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0102`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtGetNlsSectionPtr`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER_3`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtGetNlsSectionPtr");
```

### `vtl1_syscall!NtManageHotPatch`

**Kind:** `Vtl1Syscall` | **SSN:** `0x011A` | **RVA:** `0x26104` | **Kernel Handler:** `securekernel!NtManageHotPatch`

VTL1 trustlet syscall `NtManageHotPatch` (`0x011A`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtManageHotPatch` (`0x26104`) for `manage hot patch`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x011A`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtManageHotPatch`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtManageHotPatch");
```

### `vtl1_syscall!NtOpenKeyEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x012C` | **RVA:** `0x2640C` | **Kernel Handler:** `securekernel!NtOpenKeyEx`

VTL1 trustlet syscall `NtOpenKeyEx` (`0x012C`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtOpenKeyEx` (`0x2640C`) for `open key ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x012C`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtOpenKeyEx`.
- **Internal Behavior / Modes:** Straight-line execution (~11 decompiled lines, zero internal branches).

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_OBJECT_NAME_NOT_FOUND`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtOpenKeyEx");
```

### `vtl1_syscall!NtQueryDebugFilterState`

**Kind:** `Vtl1Syscall` | **SSN:** `0x014D` | **RVA:** `0x8F534` | **Kernel Handler:** `securekernel!NtQueryDebugFilterState`

VTL1 trustlet syscall `NtQueryDebugFilterState` (`0x014D`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQueryDebugFilterState` (`0x8F534`) for `query debug filter state`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x014D`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQueryDebugFilterState`.
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQueryDebugFilterState");
```

### `vtl1_syscall!NtQuerySecurityObject`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0169` | **RVA:** `0x26728` | **Kernel Handler:** `securekernel!NtQuerySecurityObject`

VTL1 trustlet syscall `NtQuerySecurityObject` (`0x0169`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQuerySecurityObject` (`0x26728`) for `query security object`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0169`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQuerySecurityObject`.
- **Internal Behavior / Modes:** Straight-line execution (~19 decompiled lines, zero internal branches).

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQuerySecurityObject");
```

### `vtl1_syscall!NtQuerySystemInformationEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x016F` | **RVA:** `0x26CF4` | **Kernel Handler:** `securekernel!NtQuerySystemInformationEx`

VTL1 trustlet syscall `NtQuerySystemInformationEx` (`0x016F`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtQuerySystemInformationEx` (`0x26CF4`) for `query system information ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x016F`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtQuerySystemInformationEx`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtQuerySystemInformationEx");
```

### `vtl1_syscall!NtRaiseException`

**Kind:** `Vtl1Syscall` | **SSN:** `0x0175` | **RVA:** `0xEC520` | **Kernel Handler:** `securekernel!NtRaiseException`

VTL1 trustlet syscall `NtRaiseException` (`0x0175`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtRaiseException` (`0xEC520`) for `raise exception`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x0175`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtRaiseException`.
- **Internal Behavior / Modes:** Executes 10 conditional branch(es) and 1 loop(s) across ~127 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtRaiseException");
```

### `vtl1_syscall!NtReleaseWorkerFactoryWorker`

**Kind:** `Vtl1Syscall` | **SSN:** `0x017F` | **RVA:** `0xA32E0` | **Kernel Handler:** `securekernel!NtReleaseWorkerFactoryWorker`

VTL1 trustlet syscall `NtReleaseWorkerFactoryWorker` (`0x017F`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtReleaseWorkerFactoryWorker` (`0xA32E0`) for `release worker factory worker`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x017F`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtReleaseWorkerFactoryWorker`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~30 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtReleaseWorkerFactoryWorker");
```

### `vtl1_syscall!NtSetEventEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01A2` | **RVA:** `0x8D208` | **Kernel Handler:** `securekernel!NtSetEventEx`

VTL1 trustlet syscall `NtSetEventEx` (`0x01A2`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtSetEventEx` (`0x8D208`) for `set event ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01A2`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtSetEventEx`.
- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtSetEventEx");
```

### `vtl1_syscall!NtSetInformationWorkerFactory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01B2` | **RVA:** `0xA3340` | **Kernel Handler:** `securekernel!NtSetInformationWorkerFactory`

VTL1 trustlet syscall `NtSetInformationWorkerFactory` (`0x01B2`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtSetInformationWorkerFactory` (`0xA3340`) for `set information worker factory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01B2`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtSetInformationWorkerFactory`.
- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~44 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_MORE_PROCESSING_REQUIRED`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtSetInformationWorkerFactory");
```

### `vtl1_syscall!NtSystemDebugControl`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01D1` | **RVA:** `0xAE1A4` | **Kernel Handler:** `securekernel!NtSystemDebugControl`

VTL1 trustlet syscall `NtSystemDebugControl` (`0x01D1`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtSystemDebugControl` (`0xAE1A4`) for `system debug control`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01D1`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtSystemDebugControl`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_INSUFFICIENT_RESOURCES`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtSystemDebugControl");
```

### `vtl1_syscall!NtTerminateEnclave`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01D2` | **RVA:** `0xA6974` | **Kernel Handler:** `securekernel!NtTerminateEnclave`

VTL1 trustlet syscall `NtTerminateEnclave` (`0x01D2`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtTerminateEnclave` (`0xA6974`) for `terminate enclave`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01D2`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtTerminateEnclave`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER_1`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtTerminateEnclave");
```

### `vtl1_syscall!NtTraceControl`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01D7` | **RVA:** `0x234CC` | **Kernel Handler:** `securekernel!NtTraceControl`

VTL1 trustlet syscall `NtTraceControl` (`0x01D7`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtTraceControl` (`0x234CC`) for `trace control`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01D7`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtTraceControl`.
- **Internal Behavior / Modes:** Validates writable user-mode buffer via `ProbeForWrite`; Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_BUFFER_OVERFLOW`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtTraceControl");
```

### `vtl1_syscall!NtUnmapViewOfSectionEx`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01E0` | **RVA:** `0x47CC0` | **Kernel Handler:** `securekernel!NtUnmapViewOfSectionEx`

VTL1 trustlet syscall `NtUnmapViewOfSectionEx` (`0x01E0`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtUnmapViewOfSectionEx` (`0x47CC0`) for `unmap view of section ex`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01E0`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtUnmapViewOfSectionEx`.
- **Internal Behavior / Modes:** Executes 1 conditional branch(es) and 0 loop(s) across ~10 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtUnmapViewOfSectionEx");
```

### `vtl1_syscall!NtWaitForAlertByThreadId`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01E4` | **RVA:** `0x8D220` | **Kernel Handler:** `securekernel!NtWaitForAlertByThreadId`

VTL1 trustlet syscall `NtWaitForAlertByThreadId` (`0x01E4`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtWaitForAlertByThreadId` (`0x8D220`) for `wait for alert by thread id`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01E4`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtWaitForAlertByThreadId`.
- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtWaitForAlertByThreadId");
```

### `vtl1_syscall!NtWaitForWorkViaWorkerFactory`

**Kind:** `Vtl1Syscall` | **SSN:** `0x01E7` | **RVA:** `0xA33F0` | **Kernel Handler:** `securekernel!NtWaitForWorkViaWorkerFactory`

VTL1 trustlet syscall `NtWaitForWorkViaWorkerFactory` (`0x01E7`): transitions from VTL1 user-mode trustlet (`iumdll.dll`) into `securekernel!NtWaitForWorkViaWorkerFactory` (`0xA33F0`) for `wait for work via worker factory`.

- **Boundary Transition:** Executed by VTL1 user-mode isolated trustlets via `syscall` with SSN `0x01E7`, dispatched through `securekernel!IumpCompactServiceTable` -> `securekernel!NtWaitForWorkViaWorkerFactory`.
- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~34 decompiled lines.

- **Returns:** `NTSTATUS` returned from `securekernel.exe` to the calling VTL1 trustlet.
- **Status and boundary behavior** Propagates NTSTATUS from invoked lower-layer routine(s).
```cpp
const auto* vs = CbNt::Native::Builds::Win11_26340_10032::FindVtl1SyscallByName("NtWaitForWorkViaWorkerFactory");
```
