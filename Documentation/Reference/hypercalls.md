# CBNT Ring -1 Hyper-V Hypercalls Reference (`NtHypercalls.h`)

Bottom-up Ring -1 hypervisor boundary across `hvix64.exe` (Intel VMX), `hvax64.exe` (AMD SVM), and `vid.sys` extended hypercalls (`0x8000`-`0x8006`).

**Total Documented Entries:** `228` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `hypercall!HvCallSwitchVirtualAddressSpace`

**Kind:** `Hypercall` | **Code:** `0x0001` | **RVA:** `0x28FC40`

Ring -1 Hyper-V hypercall `HvCallSwitchVirtualAddressSpace` (`0x0001`): invokes hypervisor `switch virtual address space` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FC40`) or `vmmcall` (AMD SVM -> `hvax64+0x2A3700`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0001U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSwitchVirtualAddressSpace` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlSwitchVirtualAddressSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0001`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSwitchVirtualAddressSpace` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputSwitchVirtualAddressSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0001U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0001U);
CbNt::Native::HvInputSwitchVirtualAddressSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushVirtualAddressSpace`

**Kind:** `Hypercall` | **Code:** `0x0002` | **RVA:** `0x28DE30`

Ring -1 Hyper-V hypercall `HvCallFlushVirtualAddressSpace` (`0x0002`): invokes hypervisor `flush virtual address space` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DE30`) or `vmmcall` (AMD SVM -> `hvax64+0x22AF30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0002U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFlushVirtualAddressSpace` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (4 across corpus):** `ntoskrnl!HvlFlushTbAllPartitions`, `ntoskrnl!HvlpFastFlushAddressSpaceTb`, `ntoskrnl!HvlpSlowFlushAddressSpaceTb`, `securekernel!ShvlFlushEntireTb`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0002`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushVirtualAddressSpace` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputFlushVirtualAddressSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0002U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0002U);
CbNt::Native::HvInputFlushVirtualAddressSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushVirtualAddressList`

**Kind:** `Hypercall` | **Code:** `0x0003` | **RVA:** `0x28DCB0`

Ring -1 Hyper-V hypercall `HvCallFlushVirtualAddressList` (`0x0003`): invokes hypervisor `flush virtual address list` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DCB0`) or `vmmcall` (AMD SVM -> `hvax64+0x200490`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0003U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputFlushVirtualAddressList` (`3` field(s)); Straight-line execution (~11 decompiled lines, zero internal branches).
- **Callers (2 across corpus):** `securekernel!ShvlpFlushPartialListTb`, `ntoskrnl!HvlFlushRangeListTb`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0003`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushVirtualAddressList` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=8B`, struct `HvInputFlushVirtualAddressList`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0003U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0003U);
CbNt::Native::HvInputFlushVirtualAddressList inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetLogicalProcessorRunTime`

**Kind:** `Hypercall` | **Code:** `0x0004` | **RVA:** `0x28BBD0`

Ring -1 Hyper-V hypercall `HvCallGetLogicalProcessorRunTime` (`0x0004`): invokes hypervisor `get logical processor run time` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BBD0`) or `vmmcall` (AMD SVM -> `hvax64+0x29FEC0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0004U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `32B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetLogicalProcessorRunTime` (`1` field(s)); Output payload struct `HvOutputGetLogicalProcessorRunTime` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvGetLogicalProcessorRunTime`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0004`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetLogicalProcessorRunTime` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputGetLogicalProcessorRunTime`). |
| 2 | `outputPayload` | `HvOutputGetLogicalProcessorRunTime` | `out` | `32/32B` | Output payload buffer (`fixed=32B`, `repElem=0B`, struct `HvOutputGetLogicalProcessorRunTime`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0004U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0004U);
CbNt::Native::HvInputGetLogicalProcessorRunTime inBuf{};
CbNt::Native::HvOutputGetLogicalProcessorRunTime outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUpdateHvClock`

**Kind:** `Hypercall` | **Code:** `0x0005` | **RVA:** `0x27FBB0`

Ring -1 Hyper-V hypercall `HvCallUpdateHvClock` (`0x0005`): invokes hypervisor `update hv clock` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27FBB0`) or `vmmcall` (AMD SVM -> `hvax64+0x296030`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0005U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUpdateHvClock` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0005`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUpdateHvClock` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputUpdateHvClock`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0005U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0005U);
CbNt::Native::HvInputUpdateHvClock inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSwitchVirtualAddressSpaceEx`

**Kind:** `Hypercall` | **Code:** `0x0006` | **RVA:** `0x289A10`

Ring -1 Hyper-V hypercall `HvCallSwitchVirtualAddressSpaceEx` (`0x0006`): invokes hypervisor `switch virtual address space ex` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x289A10`) or `vmmcall` (AMD SVM -> `hvax64+0x29E420`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0006U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x8`; Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0006`, fast-mode bit, and repeat count/start index. |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0006U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0006U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUpdateSecFw`

**Kind:** `Hypercall` | **Code:** `0x0007` | **RVA:** `0x27FE20`

Ring -1 Hyper-V hypercall `HvCallUpdateSecFw` (`0x0007`): invokes hypervisor `update sec fw` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27FE20`) or `vmmcall` (AMD SVM -> `hvax64+0x2962A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0007U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUpdateSecFw` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUpdateSecFw`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0007`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUpdateSecFw` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputUpdateSecFw`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0007U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0007U);
CbNt::Native::HvInputUpdateSecFw inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallNotifyLongSpinWait`

**Kind:** `Hypercall` | **Code:** `0x0008` | **RVA:** `0x291220`

Ring -1 Hyper-V hypercall `HvCallNotifyLongSpinWait` (`0x0008`): invokes hypervisor `notify long spin wait` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291220`) or `vmmcall` (AMD SVM -> `hvax64+0x218580`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0008U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputNotifyLongSpinWait` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (2 across corpus):** `ntoskrnl!HvlNotifyLongSpinWait`, `securekernel!ShvlNotifyLongSpinWait`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0008`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputNotifyLongSpinWait` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputNotifyLongSpinWait`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0008U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0008U);
CbNt::Native::HvInputNotifyLongSpinWait inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallParkLogicalProcessors`

**Kind:** `Hypercall` | **Code:** `0x0009` | **RVA:** `0x28BDE0`

Ring -1 Hyper-V hypercall `HvCallParkLogicalProcessors` (`0x0009`): invokes hypervisor `park logical processors` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BDE0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A00D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0009U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputParkLogicalProcessors` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlParkedVirtualProcessors`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0009`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputParkLogicalProcessors` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputParkLogicalProcessors`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0009U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0009U);
CbNt::Native::HvInputParkLogicalProcessors inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallInvokeHypervisorDebugger`

**Kind:** `Hypercall` | **Code:** `0x000A` | **RVA:** `0x28C710`

Ring -1 Hyper-V hypercall `HvCallInvokeHypervisorDebugger` (`0x000A`): invokes hypervisor `invoke hypervisor debugger` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C710`) or `vmmcall` (AMD SVM -> `hvax64+0x2A09E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x000AU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputInvokeHypervisorDebugger` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlInvokeHypervisorDebugger`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x000A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputInvokeHypervisorDebugger` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputInvokeHypervisorDebugger`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x000AU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x000AU);
CbNt::Native::HvInputInvokeHypervisorDebugger inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSendSyntheticClusterIpi`

**Kind:** `Hypercall` | **Code:** `0x000B` | **RVA:** `0x292790`

Ring -1 Hyper-V hypercall `HvCallSendSyntheticClusterIpi` (`0x000B`): invokes hypervisor `send synthetic cluster ipi` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292790`) or `vmmcall` (AMD SVM -> `hvax64+0x21F600`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x000BU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSendSyntheticClusterIpi` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `securekernel!ShvlSendSyntheticClusterIpiEx`, `ntoskrnl!HvlSendSyntheticClusterIpi`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x000B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSendSyntheticClusterIpi` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputSendSyntheticClusterIpi`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x000BU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x000BU);
CbNt::Native::HvInputSendSyntheticClusterIpi inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallModifyVtlProtectionMask`

**Kind:** `Hypercall` | **Code:** `0x000C` | **RVA:** `0x28EF50`

Ring -1 Hyper-V hypercall `HvCallModifyVtlProtectionMask` (`0x000C`): invokes hypervisor `modify vtl protection mask` handler (provenance: `vid_dispatch_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28EF50`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2A10`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x000CU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputModifyVtlProtectionMask` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `vid!VidExtHypercallHandlerModifyVtlProtectionMask`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x000C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputModifyVtlProtectionMask` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputModifyVtlProtectionMask`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x000CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x000CU);
CbNt::Native::HvInputModifyVtlProtectionMask inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallEnablePartitionVtl`

**Kind:** `Hypercall` | **Code:** `0x000D` | **RVA:** `0x292FD0`

Ring -1 Hyper-V hypercall `HvCallEnablePartitionVtl` (`0x000D`): invokes hypervisor `enable partition vtl` handler (provenance: `winhv_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292FD0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6540`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x000DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputEnablePartitionVtl` (`5` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhv!WinHvEnablePartitionVtl`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x000D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputEnablePartitionVtl` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputEnablePartitionVtl`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x000DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x000DU);
CbNt::Native::HvInputEnablePartitionVtl inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDisablePartitionVtl`

**Kind:** `Hypercall` | **Code:** `0x000E` | **RVA:** `0x292E70`

Ring -1 Hyper-V hypercall `HvCallDisablePartitionVtl` (`0x000E`): invokes hypervisor `disable partition vtl` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292E70`) or `vmmcall` (AMD SVM -> `hvax64+0x2A63E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x000EU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDisablePartitionVtl` (`3` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvDisablePartitionVtl`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x000E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDisablePartitionVtl` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDisablePartitionVtl`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x000EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x000EU);
CbNt::Native::HvInputDisablePartitionVtl inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallEnableVpVtl`

**Kind:** `Hypercall` | **Code:** `0x000F` | **RVA:** `0x2930C0`

Ring -1 Hyper-V hypercall `HvCallEnableVpVtl` (`0x000F`): invokes hypervisor `enable vp vtl` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2930C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6630`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x000FU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `240B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputEnableVpVtl` (`5` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `securekernel!ShvlEnableVpVtl`, `securekernel!ShvlEnableVpVtlForPartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x000F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputEnableVpVtl` | `in` | `240/240B` | Input payload (`fixed=240B`, `repElem=0B`, struct `HvInputEnableVpVtl`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x000FU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x000FU);
CbNt::Native::HvInputEnableVpVtl inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDisableVpVtl`

**Kind:** `Hypercall` | **Code:** `0x0010` | **RVA:** `0x292F20`

Ring -1 Hyper-V hypercall `HvCallDisableVpVtl` (`0x0010`): invokes hypervisor `disable vp vtl` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292F20`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6490`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0010U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDisableVpVtl` (`4` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvDisableVpVtl`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0010`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDisableVpVtl` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDisableVpVtl`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0010U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0010U);
CbNt::Native::HvInputDisableVpVtl inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallVtlCall`

**Kind:** `Hypercall` | **Code:** `0x0011` | **RVA:** `0x293170`

Ring -1 Hyper-V hypercall `HvCallVtlCall` (`0x0011`): invokes hypervisor `vtl call` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293170`) or `vmmcall` (AMD SVM -> `hvax64+0x215540`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0011U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x4`; Executes 1 conditional branch(es) and 0 loop(s) across ~24 decompiled lines.
- **Callers (1 across corpus):** `ntoskrnl!HvlSwitchToVsmVtl1`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0011`, fast-mode bit, and repeat count/start index. |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0011U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0011U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallVtlReturn`

**Kind:** `Hypercall` | **Code:** `0x0012` | **RVA:** `0x293200`

Ring -1 Hyper-V hypercall `HvCallVtlReturn` (`0x0012`): invokes hypervisor `vtl return` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293200`) or `vmmcall` (AMD SVM -> `hvax64+0x214EF0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0012U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x4`; Executes 9 conditional branch(es) and 0 loop(s) across ~61 decompiled lines.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0012`, fast-mode bit, and repeat count/start index. |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0012U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0012U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushVirtualAddressSpaceEx`

**Kind:** `Hypercall` | **Code:** `0x0013` | **RVA:** `0x28DED0`

Ring -1 Hyper-V hypercall `HvCallFlushVirtualAddressSpaceEx` (`0x0013`): invokes hypervisor `flush virtual address space ex` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DED0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1990`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0013U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputFlushVirtualAddressSpaceEx` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpFastFlushAddressSpaceTbEx`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0013`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushVirtualAddressSpaceEx` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputFlushVirtualAddressSpaceEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0013U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0013U);
CbNt::Native::HvInputFlushVirtualAddressSpaceEx inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushVirtualAddressListEx`

**Kind:** `Hypercall` | **Code:** `0x0014` | **RVA:** `0x28DD50`

Ring -1 Hyper-V hypercall `HvCallFlushVirtualAddressListEx` (`0x0014`): invokes hypervisor `flush virtual address list ex` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DD50`) or `vmmcall` (AMD SVM -> `hvax64+0x2000D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0014U, ...)` (repeat (`RepCount` elements); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x3`; Input payload struct `HvInputFlushVirtualAddressListEx` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (2 across corpus):** `ntoskrnl!HvlpFastFlushListTbEx`, `ntoskrnl!HvlpSlowFlushListTbEx`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0014`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushVirtualAddressListEx` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=8B`, struct `HvInputFlushVirtualAddressListEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0014U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0014U);
CbNt::Native::HvInputFlushVirtualAddressListEx inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSendSyntheticClusterIpiEx`

**Kind:** `Hypercall` | **Code:** `0x0015` | **RVA:** `0x292950`

Ring -1 Hyper-V hypercall `HvCallSendSyntheticClusterIpiEx` (`0x0015`): invokes hypervisor `send synthetic cluster ipi ex` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292950`) or `vmmcall` (AMD SVM -> `hvax64+0x21F370`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0015U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputSendSyntheticClusterIpiEx` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (3 across corpus):** `securekernel!ShvlSendSyntheticClusterIpiEx`, `ntoskrnl!HvlpFastSendSyntheticClusterIpiEx`, `ntoskrnl!HvlpSlowSendSyntheticClusterIpiEx`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0015`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSendSyntheticClusterIpiEx` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputSendSyntheticClusterIpiEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0015U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0015U);
CbNt::Native::HvInputSendSyntheticClusterIpiEx inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetHypervisorPatchInformation`

**Kind:** `Hypercall` | **Code:** `0x0016` | **RVA:** `0x276600`

Ring -1 Hyper-V hypercall `HvCallGetHypervisorPatchInformation` (`0x0016`): invokes hypervisor `get hypervisor patch information` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x276600`) or `vmmcall` (AMD SVM -> `hvax64+0x28E130`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0016U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `4096B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetHypervisorPatchInformation` (`1` field(s)); Output payload struct `HvOutputGetHypervisorPatchInformation` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `securekernel!ShvlGetHypervisorPatchInformation`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0016`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetHypervisorPatchInformation` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetHypervisorPatchInformation`). |
| 2 | `outputPayload` | `HvOutputGetHypervisorPatchInformation` | `out` | `4096/4096B` | Output payload buffer (`fixed=4096B`, `repElem=0B`, struct `HvOutputGetHypervisorPatchInformation`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0016U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0016U);
CbNt::Native::HvInputGetHypervisorPatchInformation inBuf{};
CbNt::Native::HvOutputGetHypervisorPatchInformation outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapImagePages`

**Kind:** `Hypercall` | **Code:** `0x0017` | **RVA:** `0x2764E0`

Ring -1 Hyper-V hypercall `HvCallMapImagePages` (`0x0017`): invokes hypervisor `map image pages` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2764E0`) or `vmmcall` (AMD SVM -> `hvax64+0x28E050`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0017U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputMapImagePages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlLoadHypervisorPatch`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0017`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapImagePages` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=8B`, struct `HvInputMapImagePages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0017U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0017U);
CbNt::Native::HvInputMapImagePages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCommitImagePages`

**Kind:** `Hypercall` | **Code:** `0x0018` | **RVA:** `0x2762A0`

Ring -1 Hyper-V hypercall `HvCallCommitImagePages` (`0x0018`): invokes hypervisor `commit image pages` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2762A0`) or `vmmcall` (AMD SVM -> `hvax64+0x28DE40`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0018U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCommitImagePages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlLoadHypervisorPatch`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0018`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCommitImagePages` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputCommitImagePages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0018U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0018U);
CbNt::Native::HvInputCommitImagePages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallWritePerfRegister`

**Kind:** `Hypercall` | **Code:** `0x001B` | **RVA:** `0x294310`

Ring -1 Hyper-V hypercall `HvCallWritePerfRegister` (`0x001B`): invokes hypervisor `write perf register` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294310`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7200`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x001BU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputWritePerfRegister` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpWritePerfRegister`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x001B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputWritePerfRegister` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputWritePerfRegister`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x001BU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x001BU);
CbNt::Native::HvInputWritePerfRegister inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReadPerfRegister`

**Kind:** `Hypercall` | **Code:** `0x001C` | **RVA:** `0x293A60`

Ring -1 Hyper-V hypercall `HvCallReadPerfRegister` (`0x001C`): invokes hypervisor `read perf register` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293A60`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6A70`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x001CU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputReadPerfRegister` (`1` field(s)); Output payload struct `HvOutputReadPerfRegister` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpReadPerfRegister`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x001C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReadPerfRegister` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputReadPerfRegister`). |
| 2 | `outputPayload` | `HvOutputReadPerfRegister` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputReadPerfRegister`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x001CU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x001CU);
CbNt::Native::HvInputReadPerfRegister inBuf{};
CbNt::Native::HvOutputReadPerfRegister outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushCache`

**Kind:** `Hypercall` | **Code:** `0x001D` | **RVA:** `0x28DB40`

Ring -1 Hyper-V hypercall `HvCallFlushCache` (`0x001D`): invokes hypervisor `flush cache` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DB40`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1860`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x001DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvFlushCache`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x001D`, fast-mode bit, and repeat count/start index. |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x001DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x001DU);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreatePartition`

**Kind:** `Hypercall` | **Code:** `0x0040` | **RVA:** `0x2831B0`

Ring -1 Hyper-V hypercall `HvCallCreatePartition` (`0x0040`): invokes hypervisor `create partition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2831B0`) or `vmmcall` (AMD SVM -> `hvax64+0x298E50`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0040U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `56B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreatePartition` (`5` field(s)); Output payload struct `HvOutputCreatePartition` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpCreatePartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0040`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreatePartition` | `in` | `56/56B` | Input payload (`fixed=56B`, `repElem=0B`, struct `HvInputCreatePartition`). |
| 2 | `outputPayload` | `HvOutputCreatePartition` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputCreatePartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0040U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0040U);
CbNt::Native::HvInputCreatePartition inBuf{};
CbNt::Native::HvOutputCreatePartition outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallInitializePartition`

**Kind:** `Hypercall` | **Code:** `0x0041` | **RVA:** `0x2838C0`

Ring -1 Hyper-V hypercall `HvCallInitializePartition` (`0x0041`): invokes hypervisor `initialize partition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2838C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2994D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0041U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputInitializePartition` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvInitializePartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0041`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputInitializePartition` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputInitializePartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0041U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0041U);
CbNt::Native::HvInputInitializePartition inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFinalizePartition`

**Kind:** `Hypercall` | **Code:** `0x0042` | **RVA:** `0x283520`

Ring -1 Hyper-V hypercall `HvCallFinalizePartition` (`0x0042`): invokes hypervisor `finalize partition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x283520`) or `vmmcall` (AMD SVM -> `hvax64+0x2991B0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0042U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFinalizePartition` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvFinalizePartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0042`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFinalizePartition` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputFinalizePartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0042U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0042U);
CbNt::Native::HvInputFinalizePartition inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeletePartition`

**Kind:** `Hypercall` | **Code:** `0x0043` | **RVA:** `0x283450`

Ring -1 Hyper-V hypercall `HvCallDeletePartition` (`0x0043`): invokes hypervisor `delete partition` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x283450`) or `vmmcall` (AMD SVM -> `hvax64+0x2990F0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0043U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeletePartition` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpDeleteHvPartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0043`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeletePartition` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputDeletePartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0043U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0043U);
CbNt::Native::HvInputDeletePartition inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetPartitionProperty`

**Kind:** `Hypercall` | **Code:** `0x0044` | **RVA:** `0x2836F0`

Ring -1 Hyper-V hypercall `HvCallGetPartitionProperty` (`0x0044`): invokes hypervisor `get partition property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2836F0`) or `vmmcall` (AMD SVM -> `hvax64+0x299380`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0044U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetPartitionProperty` (`3` field(s)); Output payload struct `HvOutputGetPartitionProperty` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvGetPartitionProperty`, `securekernel!ShvlGetPartitionProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0044`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetPartitionProperty` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetPartitionProperty`). |
| 2 | `outputPayload` | `HvOutputGetPartitionProperty` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetPartitionProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0044U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0044U);
CbNt::Native::HvInputGetPartitionProperty inBuf{};
CbNt::Native::HvOutputGetPartitionProperty outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetPartitionProperty`

**Kind:** `Hypercall` | **Code:** `0x0045` | **RVA:** `0x2840C0`

Ring -1 Hyper-V hypercall `HvCallSetPartitionProperty` (`0x0045`): invokes hypervisor `set partition property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2840C0`) or `vmmcall` (AMD SVM -> `hvax64+0x299CC0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0045U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetPartitionProperty` (`4` field(s)); Straight-line execution (~19 decompiled lines, zero internal branches).
- **Callers (2 across corpus):** `winhvr!WinHvSetPartitionProperty`, `ntoskrnl!HvlSetPartitionProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0045`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetPartitionProperty` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputSetPartitionProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0045U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0045U);
CbNt::Native::HvInputSetPartitionProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetPartitionId`

**Kind:** `Hypercall` | **Code:** `0x0046` | **RVA:** `0x2836B0`

Ring -1 Hyper-V hypercall `HvCallGetPartitionId` (`0x0046`): invokes hypervisor `get partition id` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2836B0`) or `vmmcall` (AMD SVM -> `hvax64+0x299340`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0046U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Output payload struct `HvOutputGetPartitionId` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpDetermineEnlightenments`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0046`, fast-mode bit, and repeat count/start index. |
| 1 | `outputPayload` | `HvOutputGetPartitionId` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetPartitionId`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0046U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0046U);
CbNt::Native::HvOutputGetPartitionId outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetNextChildPartition`

**Kind:** `Hypercall` | **Code:** `0x0047` | **RVA:** `0x2835A0`

Ring -1 Hyper-V hypercall `HvCallGetNextChildPartition` (`0x0047`): invokes hypervisor `get next child partition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2835A0`) or `vmmcall` (AMD SVM -> `hvax64+0x299230`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0047U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetNextChildPartition` (`2` field(s)); Output payload struct `HvOutputGetNextChildPartition` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetNextChildPartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0047`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetNextChildPartition` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetNextChildPartition`). |
| 2 | `outputPayload` | `HvOutputGetNextChildPartition` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetNextChildPartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0047U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0047U);
CbNt::Native::HvInputGetNextChildPartition inBuf{};
CbNt::Native::HvOutputGetNextChildPartition outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDepositMemory`

**Kind:** `Hypercall` | **Code:** `0x0048` | **RVA:** `0x294670`

Ring -1 Hyper-V hypercall `HvCallDepositMemory` (`0x0048`): invokes hypervisor `deposit memory` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294670`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7520`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0048U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputDepositMemory` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0048`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDepositMemory` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=8B`, struct `HvInputDepositMemory`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0048U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0048U);
CbNt::Native::HvInputDepositMemory inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallWithdrawMemory`

**Kind:** `Hypercall` | **Code:** `0x0049` | **RVA:** `0x295010`

Ring -1 Hyper-V hypercall `HvCallWithdrawMemory` (`0x0049`): invokes hypervisor `withdraw memory` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x295010`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7E60`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0049U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `8B`, dispatch flags `0x1`; Input payload struct `HvInputWithdrawMemory` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpWithdrawPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0049`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputWithdrawMemory` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputWithdrawMemory`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=8B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0049U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0049U);
CbNt::Native::HvInputWithdrawMemory inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetMemoryBalance`

**Kind:** `Hypercall` | **Code:** `0x004A` | **RVA:** `0x294BB0`

Ring -1 Hyper-V hypercall `HvCallGetMemoryBalance` (`0x004A`): invokes hypervisor `get memory balance` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294BB0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7A60`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x004AU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `16B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetMemoryBalance` (`2` field(s)); Output payload struct `HvOutputGetMemoryBalance` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetMemoryBalance`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x004A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetMemoryBalance` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetMemoryBalance`). |
| 2 | `outputPayload` | `HvOutputGetMemoryBalance` | `out` | `16/16B` | Output payload buffer (`fixed=16B`, `repElem=0B`, struct `HvOutputGetMemoryBalance`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x004AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x004AU);
CbNt::Native::HvInputGetMemoryBalance inBuf{};
CbNt::Native::HvOutputGetMemoryBalance outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapGpaPages`

**Kind:** `Hypercall` | **Code:** `0x004B` | **RVA:** `0x28E670`

Ring -1 Hyper-V hypercall `HvCallMapGpaPages` (`0x004B`): invokes hypervisor `map gpa pages` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E670`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2130`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x004BU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputMapGpaPages` (`4` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlMapGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x004B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapGpaPages` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=8B`, struct `HvInputMapGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x004BU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x004BU);
CbNt::Native::HvInputMapGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapGpaPages`

**Kind:** `Hypercall` | **Code:** `0x004C` | **RVA:** `0x290880`

Ring -1 Hyper-V hypercall `HvCallUnmapGpaPages` (`0x004C`): invokes hypervisor `unmap gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x290880`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4370`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x004CU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUnmapGpaPages` (`4` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUnmapGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x004C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapGpaPages` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputUnmapGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x004CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x004CU);
CbNt::Native::HvInputUnmapGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallInstallIntercept`

**Kind:** `Hypercall` | **Code:** `0x004D` | **RVA:** `0x2957D0`

Ring -1 Hyper-V hypercall `HvCallInstallIntercept` (`0x004D`): invokes hypervisor `install intercept` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2957D0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8620`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x004DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputInstallIntercept` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch ((UINT32)a4)` across 16 case(s) (incl. `0`, `1`, `2`, `3`, `6`, `7`).
- **Callers (1 across corpus):** `securekernel!ShvlEnablePortIntercepts`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x004D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputInstallIntercept` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputInstallIntercept`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x004DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x004DU);
CbNt::Native::HvInputInstallIntercept inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreateVp`

**Kind:** `Hypercall` | **Code:** `0x004E` | **RVA:** `0x287D80`

Ring -1 Hyper-V hypercall `HvCallCreateVp` (`0x004E`): invokes hypervisor `create vp` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x287D80`) or `vmmcall` (AMD SVM -> `hvax64+0x29C770`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x004EU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreateVp` (`6` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x004E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreateVp` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputCreateVp`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x004EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x004EU);
CbNt::Native::HvInputCreateVp inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeleteVp`

**Kind:** `Hypercall` | **Code:** `0x004F` | **RVA:** `0x288050`

Ring -1 Hyper-V hypercall `HvCallDeleteVp` (`0x004F`): invokes hypervisor `delete vp` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x288050`) or `vmmcall` (AMD SVM -> `hvax64+0x29CA40`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x004FU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeleteVp` (`3` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvDeleteVp`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x004F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeleteVp` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDeleteVp`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x004FU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x004FU);
CbNt::Native::HvInputDeleteVp inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetVpRegisters`

**Kind:** `Hypercall` | **Code:** `0x0050` | **RVA:** `0x295F70`

Ring -1 Hyper-V hypercall `HvCallGetVpRegisters` (`0x0050`): invokes hypervisor `get vp registers` handler (provenance: `winhv_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x295F70`) or `vmmcall` (AMD SVM -> `hvax64+0x22AFD0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0050U, ...)` (repeat (`RepCount` elements); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `4B`, fixed output `0B`, rep output elem `16B`, dispatch flags `0x1`; Input payload struct `HvInputGetVpRegisters` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (5 across corpus):** `winhv!WinHvGetVpRegisters`, `ntoskrnl!HvlpGetVtlCallVa`, `securekernel!SkmiNtKssAssistWorker`, `securekernel!ShvlGetVpRegister`, `securekernel!ShvlGetVpRegisters`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0050`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetVpRegisters` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=4B`, struct `HvInputGetVpRegisters`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=16B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0050U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0050U);
CbNt::Native::HvInputGetVpRegisters inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetVpRegisters`

**Kind:** `Hypercall` | **Code:** `0x0051` | **RVA:** `0x296620`

Ring -1 Hyper-V hypercall `HvCallSetVpRegisters` (`0x0051`): invokes hypervisor `set vp registers` handler (provenance: `winhv_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x296620`) or `vmmcall` (AMD SVM -> `hvax64+0x22B3C0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0051U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `32B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputSetVpRegisters` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhv!WinHvSetVpRegisters`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0051`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetVpRegisters` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=32B`, struct `HvInputSetVpRegisters`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0051U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0051U);
CbNt::Native::HvInputSetVpRegisters inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallTranslateVirtualAddress`

**Kind:** `Hypercall` | **Code:** `0x0052` | **RVA:** `0x28FD30`

Ring -1 Hyper-V hypercall `HvCallTranslateVirtualAddress` (`0x0052`): invokes hypervisor `translate virtual address` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FD30`) or `vmmcall` (AMD SVM -> `hvax64+0x2A3820`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0052U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `16B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputTranslateVirtualAddress` (`5` field(s)); Output payload struct `HvOutputTranslateVirtualAddress` (`2` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlTranslateVirtualAddress`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0052`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputTranslateVirtualAddress` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputTranslateVirtualAddress`). |
| 2 | `outputPayload` | `HvOutputTranslateVirtualAddress` | `out` | `16/16B` | Output payload buffer (`fixed=16B`, `repElem=0B`, struct `HvOutputTranslateVirtualAddress`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0052U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0052U);
CbNt::Native::HvInputTranslateVirtualAddress inBuf{};
CbNt::Native::HvOutputTranslateVirtualAddress outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReadGpa`

**Kind:** `Hypercall` | **Code:** `0x0053` | **RVA:** `0x28F620`

Ring -1 Hyper-V hypercall `HvCallReadGpa` (`0x0053`): invokes hypervisor `read gpa` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28F620`) or `vmmcall` (AMD SVM -> `hvax64+0x2A30E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0053U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `24B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputReadGpa` (`6` field(s)); Output payload struct `HvOutputReadGpa` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvReadGpa`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0053`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReadGpa` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputReadGpa`). |
| 2 | `outputPayload` | `HvOutputReadGpa` | `out` | `24/24B` | Output payload buffer (`fixed=24B`, `repElem=0B`, struct `HvOutputReadGpa`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0053U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0053U);
CbNt::Native::HvInputReadGpa inBuf{};
CbNt::Native::HvOutputReadGpa outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallWriteGpa`

**Kind:** `Hypercall` | **Code:** `0x0054` | **RVA:** `0x290AA0`

Ring -1 Hyper-V hypercall `HvCallWriteGpa` (`0x0054`): invokes hypervisor `write gpa` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x290AA0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4590`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0054U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `48B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputWriteGpa` (`7` field(s)); Output payload struct `HvOutputWriteGpa` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvWriteGpa`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0054`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputWriteGpa` | `in` | `48/48B` | Input payload (`fixed=48B`, `repElem=0B`, struct `HvInputWriteGpa`). |
| 2 | `outputPayload` | `HvOutputWriteGpa` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputWriteGpa`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0054U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0054U);
CbNt::Native::HvInputWriteGpa inBuf{};
CbNt::Native::HvOutputWriteGpa outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAssertVirtualInterruptLegacy`

**Kind:** `Hypercall` | **Code:** `0x0055` | **RVA:** `0x291470`

Ring -1 Hyper-V hypercall `HvCallAssertVirtualInterruptLegacy` (`0x0055`): invokes hypervisor `assert virtual interrupt legacy` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291470`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4EE0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0055U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAssertVirtualInterruptLegacy` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0055`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAssertVirtualInterruptLegacy` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputAssertVirtualInterruptLegacy`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0055U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0055U);
CbNt::Native::HvInputAssertVirtualInterruptLegacy inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallClearVirtualInterrupt`

**Kind:** `Hypercall` | **Code:** `0x0056` | **RVA:** `0x291650`

Ring -1 Hyper-V hypercall `HvCallClearVirtualInterrupt` (`0x0056`): invokes hypervisor `clear virtual interrupt` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291650`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5070`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0056U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputClearVirtualInterrupt` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvClearVirtualInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0056`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputClearVirtualInterrupt` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputClearVirtualInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0056U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0056U);
CbNt::Native::HvInputClearVirtualInterrupt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreatePort`

**Kind:** `Hypercall` | **Code:** `0x0057` | **RVA:** `0x291E70`

Ring -1 Hyper-V hypercall `HvCallCreatePort` (`0x0057`): invokes hypervisor `create port` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291E70`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5860`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0057U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `56B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreatePort` (`6` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0057`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreatePort` | `in` | `56/56B` | Input payload (`fixed=56B`, `repElem=0B`, struct `HvInputCreatePort`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0057U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0057U);
CbNt::Native::HvInputCreatePort inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeletePort`

**Kind:** `Hypercall` | **Code:** `0x0058` | **RVA:** `0x291E90`

Ring -1 Hyper-V hypercall `HvCallDeletePort` (`0x0058`): invokes hypervisor `delete port` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291E90`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5880`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0058U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeletePort` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvDeletePort`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0058`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeletePort` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDeletePort`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0058U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0058U);
CbNt::Native::HvInputDeletePort inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallConnectPort`

**Kind:** `Hypercall` | **Code:** `0x0059` | **RVA:** `0x291A90`

Ring -1 Hyper-V hypercall `HvCallConnectPort` (`0x0059`): invokes hypervisor `connect port` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291A90`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5490`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0059U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `72B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputConnectPort` (`7` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0059`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputConnectPort` | `in` | `72/72B` | Input payload (`fixed=72B`, `repElem=0B`, struct `HvInputConnectPort`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0059U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0059U);
CbNt::Native::HvInputConnectPort inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetPortProperty`

**Kind:** `Hypercall` | **Code:** `0x005A` | **RVA:** `0x292100`

Ring -1 Hyper-V hypercall `HvCallGetPortProperty` (`0x005A`): invokes hypervisor `get port property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292100`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5AF0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x005AU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetPortProperty` (`4` field(s)); Output payload struct `HvOutputGetPortProperty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetPortProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x005A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetPortProperty` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetPortProperty`). |
| 2 | `outputPayload` | `HvOutputGetPortProperty` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetPortProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x005AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x005AU);
CbNt::Native::HvInputGetPortProperty inBuf{};
CbNt::Native::HvOutputGetPortProperty outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDisconnectPort`

**Kind:** `Hypercall` | **Code:** `0x005B` | **RVA:** `0x292000`

Ring -1 Hyper-V hypercall `HvCallDisconnectPort` (`0x005B`): invokes hypervisor `disconnect port` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292000`) or `vmmcall` (AMD SVM -> `hvax64+0x2A59F0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x005BU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDisconnectPort` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvDisconnectPort`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x005B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDisconnectPort` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDisconnectPort`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x005BU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x005BU);
CbNt::Native::HvInputDisconnectPort inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPostMessage`

**Kind:** `Hypercall` | **Code:** `0x005C` | **RVA:** `0x2924A0`

Ring -1 Hyper-V hypercall `HvCallPostMessage` (`0x005C`): invokes hypervisor `post message` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2924A0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5E60`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x005CU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `256B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputPostMessage` (`5` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhv!WinHvPostMessage2`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x005C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPostMessage` | `in` | `256/256B` | Input payload (`fixed=256B`, `repElem=0B`, struct `HvInputPostMessage`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x005CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x005CU);
CbNt::Native::HvInputPostMessage inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSignalEvent`

**Kind:** `Hypercall` | **Code:** `0x005D` | **RVA:** `0x292C20`

Ring -1 Hyper-V hypercall `HvCallSignalEvent` (`0x005D`): invokes hypervisor `signal event` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292C20`) or `vmmcall` (AMD SVM -> `hvax64+0x212220`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x005DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSignalEvent` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvSignalEvent`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x005D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSignalEvent` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputSignalEvent`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x005DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x005DU);
CbNt::Native::HvInputSignalEvent inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSavePartitionState`

**Kind:** `Hypercall` | **Code:** `0x005E` | **RVA:** `0x296C40`

Ring -1 Hyper-V hypercall `HvCallSavePartitionState` (`0x005E`): invokes hypervisor `save partition state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x296C40`) or `vmmcall` (AMD SVM -> `hvax64+0x2A9260`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x005EU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `4088B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSavePartitionState` (`1` field(s)); Output payload struct `HvOutputSavePartitionState` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvSavePartitionState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x005E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSavePartitionState` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputSavePartitionState`). |
| 2 | `outputPayload` | `HvOutputSavePartitionState` | `out` | `4088/4088B` | Output payload buffer (`fixed=4088B`, `repElem=0B`, struct `HvOutputSavePartitionState`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x005EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x005EU);
CbNt::Native::HvInputSavePartitionState inBuf{};
CbNt::Native::HvOutputSavePartitionState outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRestorePartitionState`

**Kind:** `Hypercall` | **Code:** `0x005F` | **RVA:** `0x296D90`

Ring -1 Hyper-V hypercall `HvCallRestorePartitionState` (`0x005F`): invokes hypervisor `restore partition state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x296D90`) or `vmmcall` (AMD SVM -> `hvax64+0x2A93B0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x005FU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `4096B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputRestorePartitionState` (`1` field(s)); Output payload struct `HvOutputRestorePartitionState` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvRestorePartitionState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x005F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRestorePartitionState` | `in` | `4096/4096B` | Input payload (`fixed=4096B`, `repElem=0B`, struct `HvInputRestorePartitionState`). |
| 2 | `outputPayload` | `HvOutputRestorePartitionState` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputRestorePartitionState`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x005FU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x005FU);
CbNt::Native::HvInputRestorePartitionState inBuf{};
CbNt::Native::HvOutputRestorePartitionState outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallInitializeEventLogBufferGroup`

**Kind:** `Hypercall` | **Code:** `0x0060` | **RVA:** `0x297800`

Ring -1 Hyper-V hypercall `HvCallInitializeEventLogBufferGroup` (`0x0060`): invokes hypervisor `initialize event log buffer group` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x297800`) or `vmmcall` (AMD SVM -> `hvax64+0x2A9BE0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0060U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputInitializeEventLogBufferGroup` (`7` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0060`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputInitializeEventLogBufferGroup` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputInitializeEventLogBufferGroup`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0060U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0060U);
CbNt::Native::HvInputInitializeEventLogBufferGroup inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFinalizeEventLogBufferGroup`

**Kind:** `Hypercall` | **Code:** `0x0061` | **RVA:** `0x297490`

Ring -1 Hyper-V hypercall `HvCallFinalizeEventLogBufferGroup` (`0x0061`): invokes hypervisor `finalize event log buffer group` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x297490`) or `vmmcall` (AMD SVM -> `hvax64+0x2A9A20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0061U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFinalizeEventLogBufferGroup` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvFinalizeEventLogBufferGroup`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0061`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFinalizeEventLogBufferGroup` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputFinalizeEventLogBufferGroup`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0061U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0061U);
CbNt::Native::HvInputFinalizeEventLogBufferGroup inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreateEventLogBuffer`

**Kind:** `Hypercall` | **Code:** `0x0062` | **RVA:** `0x296FC0`

Ring -1 Hyper-V hypercall `HvCallCreateEventLogBuffer` (`0x0062`): invokes hypervisor `create event log buffer` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x296FC0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A9550`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0062U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreateEventLogBuffer` (`4` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvCreateEventLogBuffer`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0062`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreateEventLogBuffer` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputCreateEventLogBuffer`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0062U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0062U);
CbNt::Native::HvInputCreateEventLogBuffer inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeleteEventLogBuffer`

**Kind:** `Hypercall` | **Code:** `0x0063` | **RVA:** `0x297270`

Ring -1 Hyper-V hypercall `HvCallDeleteEventLogBuffer` (`0x0063`): invokes hypervisor `delete event log buffer` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x297270`) or `vmmcall` (AMD SVM -> `hvax64+0x2A9800`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0063U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeleteEventLogBuffer` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvDeleteEventLogBuffer`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0063`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeleteEventLogBuffer` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputDeleteEventLogBuffer`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0063U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0063U);
CbNt::Native::HvInputDeleteEventLogBuffer inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapEventLogBuffer`

**Kind:** `Hypercall` | **Code:** `0x0064` | **RVA:** `0x297C60`

Ring -1 Hyper-V hypercall `HvCallMapEventLogBuffer` (`0x0064`): invokes hypervisor `map event log buffer` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x297C60`) or `vmmcall` (AMD SVM -> `hvax64+0x2AA040`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0064U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `4096B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputMapEventLogBuffer` (`1` field(s)); Output payload struct `HvOutputMapEventLogBuffer` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0064`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapEventLogBuffer` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputMapEventLogBuffer`). |
| 2 | `outputPayload` | `HvOutputMapEventLogBuffer` | `out` | `4096/4096B` | Output payload buffer (`fixed=4096B`, `repElem=0B`, struct `HvOutputMapEventLogBuffer`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0064U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0064U);
CbNt::Native::HvInputMapEventLogBuffer inBuf{};
CbNt::Native::HvOutputMapEventLogBuffer outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapEventLogBuffer`

**Kind:** `Hypercall` | **Code:** `0x0065` | **RVA:** `0x2980F0`

Ring -1 Hyper-V hypercall `HvCallUnmapEventLogBuffer` (`0x0065`): invokes hypervisor `unmap event log buffer` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2980F0`) or `vmmcall` (AMD SVM -> `hvax64+0x2AA3A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0065U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnmapEventLogBuffer` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUnmapEventLogBuffer`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0065`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapEventLogBuffer` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputUnmapEventLogBuffer`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0065U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0065U);
CbNt::Native::HvInputUnmapEventLogBuffer inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetEventLogGroupSources`

**Kind:** `Hypercall` | **Code:** `0x0066` | **RVA:** `0x298030`

Ring -1 Hyper-V hypercall `HvCallSetEventLogGroupSources` (`0x0066`): invokes hypervisor `set event log group sources` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x298030`) or `vmmcall` (AMD SVM -> `hvax64+0x228FA0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0066U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `544B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetEventLogGroupSources` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvSetEventLogGroupSources`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0066`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetEventLogGroupSources` | `in` | `544/544B` | Input payload (`fixed=544B`, `repElem=0B`, struct `HvInputSetEventLogGroupSources`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0066U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0066U);
CbNt::Native::HvInputSetEventLogGroupSources inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReleaseEventLogBuffer`

**Kind:** `Hypercall` | **Code:** `0x0067` | **RVA:** `0x297FC0`

Ring -1 Hyper-V hypercall `HvCallReleaseEventLogBuffer` (`0x0067`): invokes hypervisor `release event log buffer` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x297FC0`) or `vmmcall` (AMD SVM -> `hvax64+0x222E80`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0067U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputReleaseEventLogBuffer` (`2` field(s)); Executes 2 conditional branch(es) and 0 loop(s) across ~22 decompiled lines.
- **Callers (1 across corpus):** `winhvr!WinHvReleaseEventLogBuffer`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0067`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReleaseEventLogBuffer` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputReleaseEventLogBuffer`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0067U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0067U);
CbNt::Native::HvInputReleaseEventLogBuffer inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushEventLogBuffer`

**Kind:** `Hypercall` | **Code:** `0x0068` | **RVA:** `0x297650`

Ring -1 Hyper-V hypercall `HvCallFlushEventLogBuffer` (`0x0068`): invokes hypervisor `flush event log buffer` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x297650`) or `vmmcall` (AMD SVM -> `hvax64+0x228140`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0068U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFlushEventLogBuffer` (`2` field(s)); Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0068`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushEventLogBuffer` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputFlushEventLogBuffer`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0068U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0068U);
CbNt::Native::HvInputFlushEventLogBuffer inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPostDebugData`

**Kind:** `Hypercall` | **Code:** `0x0069` | **RVA:** `0x28C7C0`

Ring -1 Hyper-V hypercall `HvCallPostDebugData` (`0x0069`): invokes hypervisor `post debug data` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C7C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A0A90`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0069U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `4096B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputPostDebugData` (`1` field(s)); Output payload struct `HvOutputPostDebugData` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0069`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPostDebugData` | `in` | `4096/4096B` | Input payload (`fixed=4096B`, `repElem=0B`, struct `HvInputPostDebugData`). |
| 2 | `outputPayload` | `HvOutputPostDebugData` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputPostDebugData`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0069U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0069U);
CbNt::Native::HvInputPostDebugData inBuf{};
CbNt::Native::HvOutputPostDebugData outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRetrieveDebugData`

**Kind:** `Hypercall` | **Code:** `0x006A` | **RVA:** `0x28C960`

Ring -1 Hyper-V hypercall `HvCallRetrieveDebugData` (`0x006A`): invokes hypervisor `retrieve debug data` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C960`) or `vmmcall` (AMD SVM -> `hvax64+0x2A0C30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x006AU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `4096B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputRetrieveDebugData` (`1` field(s)); Output payload struct `HvOutputRetrieveDebugData` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x006A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRetrieveDebugData` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputRetrieveDebugData`). |
| 2 | `outputPayload` | `HvOutputRetrieveDebugData` | `out` | `4096/4096B` | Output payload buffer (`fixed=4096B`, `repElem=0B`, struct `HvOutputRetrieveDebugData`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x006AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x006AU);
CbNt::Native::HvInputRetrieveDebugData inBuf{};
CbNt::Native::HvOutputRetrieveDebugData outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallResetDebugSession`

**Kind:** `Hypercall` | **Code:** `0x006B` | **RVA:** `0x28C860`

Ring -1 Hyper-V hypercall `HvCallResetDebugSession` (`0x006B`): invokes hypervisor `reset debug session` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C860`) or `vmmcall` (AMD SVM -> `hvax64+0x2A0B30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x006BU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `48B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputResetDebugSession` (`1` field(s)); Output payload struct `HvOutputResetDebugSession` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x006B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputResetDebugSession` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputResetDebugSession`). |
| 2 | `outputPayload` | `HvOutputResetDebugSession` | `out` | `48/48B` | Output payload buffer (`fixed=48B`, `repElem=0B`, struct `HvOutputResetDebugSession`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x006BU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x006BU);
CbNt::Native::HvInputResetDebugSession inBuf{};
CbNt::Native::HvOutputResetDebugSession outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapStatsPage`

**Kind:** `Hypercall` | **Code:** `0x006C` | **RVA:** `0x281E20`

Ring -1 Hyper-V hypercall `HvCallMapStatsPage` (`0x006C`): invokes hypervisor `map stats page` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x281E20`) or `vmmcall` (AMD SVM -> `hvax64+0x297A00`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x006CU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputMapStatsPage` (`4` field(s)); Output payload struct `HvOutputMapStatsPage` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpMapStatisticsPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x006C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapStatsPage` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputMapStatsPage`). |
| 2 | `outputPayload` | `HvOutputMapStatsPage` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputMapStatsPage`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x006CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x006CU);
CbNt::Native::HvInputMapStatsPage inBuf{};
CbNt::Native::HvOutputMapStatsPage outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapStatsPage`

**Kind:** `Hypercall` | **Code:** `0x006D` | **RVA:** `0x281F00`

Ring -1 Hyper-V hypercall `HvCallUnmapStatsPage` (`0x006D`): invokes hypervisor `unmap stats page` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x281F00`) or `vmmcall` (AMD SVM -> `hvax64+0x297AE0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x006DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnmapStatsPage` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (*a1)` across 4 case(s) (incl. `1`, `2`, `0x10001`, `0x10002`).
- **Callers (1 across corpus):** `winhvr!WinHvUnmapStatsPage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x006D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapStatsPage` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputUnmapStatsPage`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x006DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x006DU);
CbNt::Native::HvInputUnmapStatsPage inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapSparseGpaPages`

**Kind:** `Hypercall` | **Code:** `0x006E` | **RVA:** `0x28E980`

Ring -1 Hyper-V hypercall `HvCallMapSparseGpaPages` (`0x006E`): invokes hypervisor `map sparse gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E980`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2440`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x006EU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `16B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputMapSparseGpaPages` (`3` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvMapSparseGpaPages`, `ntoskrnl!HvlMapSparseGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x006E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapSparseGpaPages` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=16B`, struct `HvInputMapSparseGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x006EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x006EU);
CbNt::Native::HvInputMapSparseGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetHvDebugProperty`

**Kind:** `Hypercall` | **Code:** `0x006F` | **RVA:** `0x299270`

Ring -1 Hyper-V hypercall `HvCallSetHvDebugProperty` (`0x006F`): invokes hypervisor `set hv debug property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x299270`) or `vmmcall` (AMD SVM -> `hvax64+0x2AB590`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x006FU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetHvDebugProperty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch ((UINT32)v4)` across 24 case(s) (incl. `1`, `3`, `4`, `5`, `7`, `9`); Checks flag/bitmask branch(es): `g_data_785DC & 0x10000`, `g_data_785D4 & 0x4000000`.
- **Callers (10 across corpus):** `winhvr!WinHvSetHvDebugProperty`, `ntoskrnl!HvlSetQpcBias`, `ntoskrnl!HvlHvDebuggerPowerHandler`, `ntoskrnl!HvlNotifyHpetEnabled`, `ntoskrnl!HvlSetHpetConfig`, `ntoskrnl!HvlSetRootFaultReportingReady`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x006F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetHvDebugProperty` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputSetHvDebugProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x006FU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x006FU);
CbNt::Native::HvInputSetHvDebugProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetPortProperty`

**Kind:** `Hypercall` | **Code:** `0x0070` | **RVA:** `0x292AE0`

Ring -1 Hyper-V hypercall `HvCallSetPortProperty` (`0x0070`): invokes hypervisor `set port property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292AE0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6130`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0070U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetPortProperty` (`5` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvSetPortProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0070`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetPortProperty` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputSetPortProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0070U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0070U);
CbNt::Native::HvInputSetPortProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAddLogicalProcessor`

**Kind:** `Hypercall` | **Code:** `0x0076` | **RVA:** `0x2935B0`

Ring -1 Hyper-V hypercall `HvCallAddLogicalProcessor` (`0x0076`): invokes hypervisor `add logical processor` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2935B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6920`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0076U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `56B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAddLogicalProcessor` (`4` field(s)); Output payload struct `HvOutputAddLogicalProcessor` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpStartLogicalProcessor`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0076`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAddLogicalProcessor` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputAddLogicalProcessor`). |
| 2 | `outputPayload` | `HvOutputAddLogicalProcessor` | `out` | `56/56B` | Output payload buffer (`fixed=56B`, `repElem=0B`, struct `HvOutputAddLogicalProcessor`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0076U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0076U);
CbNt::Native::HvInputAddLogicalProcessor inBuf{};
CbNt::Native::HvOutputAddLogicalProcessor outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRemoveLogicalProcessor`

**Kind:** `Hypercall` | **Code:** `0x0077` | **RVA:** `0x293EC0`

Ring -1 Hyper-V hypercall `HvCallRemoveLogicalProcessor` (`0x0077`): invokes hypervisor `remove logical processor` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293EC0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6DB0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0077U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputRemoveLogicalProcessor` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0077`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRemoveLogicalProcessor` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputRemoveLogicalProcessor`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0077U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0077U);
CbNt::Native::HvInputRemoveLogicalProcessor inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallQueryNumaDistance`

**Kind:** `Hypercall` | **Code:** `0x0078` | **RVA:** `0x293D00`

Ring -1 Hyper-V hypercall `HvCallQueryNumaDistance` (`0x0078`): invokes hypervisor `query numa distance` handler (provenance: `vid_dispatch_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293D00`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6D10`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0078U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputQueryNumaDistance` (`2` field(s)); Output payload struct `HvOutputQueryNumaDistance` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (2 across corpus):** `vid!VidExtHypercallHandlerQueryNumaDistance`, `ntoskrnl!HvlQueryNumaDistance`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0078`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputQueryNumaDistance` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputQueryNumaDistance`). |
| 2 | `outputPayload` | `HvOutputQueryNumaDistance` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputQueryNumaDistance`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0078U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0078U);
CbNt::Native::HvInputQueryNumaDistance inBuf{};
CbNt::Native::HvOutputQueryNumaDistance outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetLogicalProcessorProperty`

**Kind:** `Hypercall` | **Code:** `0x0079` | **RVA:** `0x293EF0`

Ring -1 Hyper-V hypercall `HvCallSetLogicalProcessorProperty` (`0x0079`): invokes hypervisor `set logical processor property` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293EF0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6DE0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0079U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetLogicalProcessorProperty` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpUpdateLpcbIndex`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0079`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetLogicalProcessorProperty` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputSetLogicalProcessorProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0079U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0079U);
CbNt::Native::HvInputSetLogicalProcessorProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetLogicalProcessorProperty`

**Kind:** `Hypercall` | **Code:** `0x007A` | **RVA:** `0x293600`

Ring -1 Hyper-V hypercall `HvCallGetLogicalProcessorProperty` (`0x007A`): invokes hypervisor `get logical processor property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293600`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6970`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x007AU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `32B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetLogicalProcessorProperty` (`2` field(s)); Output payload struct `HvOutputGetLogicalProcessorProperty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetLogicalProcessorProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x007A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetLogicalProcessorProperty` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputGetLogicalProcessorProperty`). |
| 2 | `outputPayload` | `HvOutputGetLogicalProcessorProperty` | `out` | `32/32B` | Output payload buffer (`fixed=32B`, `repElem=0B`, struct `HvOutputGetLogicalProcessorProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x007AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x007AU);
CbNt::Native::HvInputGetLogicalProcessorProperty inBuf{};
CbNt::Native::HvOutputGetLogicalProcessorProperty outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetSystemInformation`

**Kind:** `Hypercall` | **Code:** `0x007B` | **RVA:** `0x2986F0`

Ring -1 Hyper-V hypercall `HvCallGetSystemInformation` (`0x007B`): invokes hypervisor `get system information` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2986F0`) or `vmmcall` (AMD SVM -> `hvax64+0x2AA9B0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x007BU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `1032B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetSystemInformation` (`1` field(s)); Output payload struct `HvOutputGetSystemInformation` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (a1[2])` across 15 case(s) (incl. `2`, `3`, `6`, `7`, `8`, `9`).
- **Callers (2 across corpus):** `winhvr!WinHvGetSystemInformation`, `ntoskrnl!HvlDmaGetDmaGuardEnabled`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x007B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetSystemInformation` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetSystemInformation`). |
| 2 | `outputPayload` | `HvOutputGetSystemInformation` | `out` | `1032/1032B` | Output payload buffer (`fixed=1032B`, `repElem=0B`, struct `HvOutputGetSystemInformation`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x007BU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x007BU);
CbNt::Native::HvInputGetSystemInformation inBuf{};
CbNt::Native::HvOutputGetSystemInformation outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapDeviceInterrupt`

**Kind:** `Hypercall` | **Code:** `0x007C` | **RVA:** `0x27E5D0`

Ring -1 Hyper-V hypercall `HvCallMapDeviceInterrupt` (`0x007C`): invokes hypervisor `map device interrupt` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E5D0`) or `vmmcall` (AMD SVM -> `hvax64+0x294B20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x007CU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `72B`, rep input elem `0B`, fixed output `56B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputMapDeviceInterrupt` (`1` field(s)); Output payload struct `HvOutputMapDeviceInterrupt` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvMapDeviceInterruptEx`, `ntoskrnl!HvlMapDeviceInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x007C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapDeviceInterrupt` | `in` | `72/72B` | Input payload (`fixed=72B`, `repElem=0B`, struct `HvInputMapDeviceInterrupt`). |
| 2 | `outputPayload` | `HvOutputMapDeviceInterrupt` | `out` | `56/56B` | Output payload buffer (`fixed=56B`, `repElem=0B`, struct `HvOutputMapDeviceInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x007CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x007CU);
CbNt::Native::HvInputMapDeviceInterrupt inBuf{};
CbNt::Native::HvOutputMapDeviceInterrupt outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapDeviceInterrupt`

**Kind:** `Hypercall` | **Code:** `0x007D` | **RVA:** `0x27F0B0`

Ring -1 Hyper-V hypercall `HvCallUnmapDeviceInterrupt` (`0x007D`): invokes hypervisor `unmap device interrupt` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27F0B0`) or `vmmcall` (AMD SVM -> `hvax64+0x295600`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x007DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnmapDeviceInterrupt` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlUnmapDeviceInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x007D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapDeviceInterrupt` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputUnmapDeviceInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x007DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x007DU);
CbNt::Native::HvInputUnmapDeviceInterrupt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRetargetDeviceInterrupt`

**Kind:** `Hypercall` | **Code:** `0x007E` | **RVA:** `0x27ED30`

Ring -1 Hyper-V hypercall `HvCallRetargetDeviceInterrupt` (`0x007E`): invokes hypervisor `retarget device interrupt` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27ED30`) or `vmmcall` (AMD SVM -> `hvax64+0x295280`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x007EU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `56B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputRetargetDeviceInterrupt` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (1 across corpus):** `ntoskrnl!HvlRetargetDeviceInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x007E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRetargetDeviceInterrupt` | `in` | `56/56B` | Input payload (`fixed=56B`, `repElem=0B`, struct `HvInputRetargetDeviceInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x007EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x007EU);
CbNt::Native::HvInputRetargetDeviceInterrupt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRetargetDeviceInterruptEx`

**Kind:** `Hypercall` | **Code:** `0x007F` | **RVA:** `0x27ED50`

Ring -1 Hyper-V hypercall `HvCallRetargetDeviceInterruptEx` (`0x007F`): invokes hypervisor `retarget device interrupt ex` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27ED50`) or `vmmcall` (AMD SVM -> `hvax64+0x2952A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x007FU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `56B`, rep input elem `0B`, fixed output `16B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputRetargetDeviceInterruptEx` (`1` field(s)); Output payload struct `HvOutputRetargetDeviceInterruptEx` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlRetargetDeviceInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x007F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRetargetDeviceInterruptEx` | `in` | `56/56B` | Input payload (`fixed=56B`, `repElem=0B`, struct `HvInputRetargetDeviceInterruptEx`). |
| 2 | `outputPayload` | `HvOutputRetargetDeviceInterruptEx` | `out` | `16/16B` | Output payload buffer (`fixed=16B`, `repElem=0B`, struct `HvOutputRetargetDeviceInterruptEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x007FU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x007FU);
CbNt::Native::HvInputRetargetDeviceInterruptEx inBuf{};
CbNt::Native::HvOutputRetargetDeviceInterruptEx outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAssertDeviceInterrupt`

**Kind:** `Hypercall` | **Code:** `0x0080` | **RVA:** `0x27D050`

Ring -1 Hyper-V hypercall `HvCallAssertDeviceInterrupt` (`0x0080`): invokes hypervisor `assert device interrupt` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D050`) or `vmmcall` (AMD SVM -> `hvax64+0x293580`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0080U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAssertDeviceInterrupt` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvAssertDeviceInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0080`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAssertDeviceInterrupt` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputAssertDeviceInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0080U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0080U);
CbNt::Native::HvInputAssertDeviceInterrupt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAttachDevice`

**Kind:** `Hypercall` | **Code:** `0x0082` | **RVA:** `0x27D0E0`

Ring -1 Hyper-V hypercall `HvCallAttachDevice` (`0x0082`): invokes hypervisor `attach device` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D0E0`) or `vmmcall` (AMD SVM -> `hvax64+0x293610`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0082U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputAttachDevice` (`6` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlRegisterDeviceId`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0082`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAttachDevice` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputAttachDevice`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0082U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0082U);
CbNt::Native::HvInputAttachDevice inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDetachDevice`

**Kind:** `Hypercall` | **Code:** `0x0083` | **RVA:** `0x27DCB0`

Ring -1 Hyper-V hypercall `HvCallDetachDevice` (`0x0083`): invokes hypervisor `detach device` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DCB0`) or `vmmcall` (AMD SVM -> `hvax64+0x2941E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0083U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDetachDevice` (`2` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvDetachDevice`, `ntoskrnl!HvlUnregisterDeviceId`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0083`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDetachDevice` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDetachDevice`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0083U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0083U);
CbNt::Native::HvInputDetachDevice inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallEnterSleepState`

**Kind:** `Hypercall` | **Code:** `0x0084` | **RVA:** `0x286ED0`

Ring -1 Hyper-V hypercall `HvCallEnterSleepState` (`0x0084`): invokes hypervisor `enter sleep state` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x286ED0`) or `vmmcall` (AMD SVM -> `hvax64+0x29B7D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0084U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputEnterSleepState` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlEnterSleepState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0084`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputEnterSleepState` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputEnterSleepState`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0084U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0084U);
CbNt::Native::HvInputEnterSleepState inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallNotifyStandbyTransition`

**Kind:** `Hypercall` | **Code:** `0x0085` | **RVA:** `0x286F40`

Ring -1 Hyper-V hypercall `HvCallNotifyStandbyTransition` (`0x0085`): invokes hypervisor `notify standby transition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x286F40`) or `vmmcall` (AMD SVM -> `hvax64+0x29B840`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0085U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputNotifyStandbyTransition` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvNotifyStandbyTransition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0085`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputNotifyStandbyTransition` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputNotifyStandbyTransition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0085U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0085U);
CbNt::Native::HvInputNotifyStandbyTransition inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPrepareForHibernate`

**Kind:** `Hypercall` | **Code:** `0x0086` | **RVA:** `0x2870E0`

Ring -1 Hyper-V hypercall `HvCallPrepareForHibernate` (`0x0086`): invokes hypervisor `prepare for hibernate` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2870E0`) or `vmmcall` (AMD SVM -> `hvax64+0x29B9D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0086U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `88B`, rep input elem `0B`, fixed output `32B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputPrepareForHibernate` (`1` field(s)); Output payload struct `HvOutputPrepareForHibernate` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlPrepareForHibernate`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0086`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPrepareForHibernate` | `in` | `88/88B` | Input payload (`fixed=88B`, `repElem=0B`, struct `HvInputPrepareForHibernate`). |
| 2 | `outputPayload` | `HvOutputPrepareForHibernate` | `out` | `32/32B` | Output payload buffer (`fixed=32B`, `repElem=0B`, struct `HvOutputPrepareForHibernate`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0086U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0086U);
CbNt::Native::HvInputPrepareForHibernate inBuf{};
CbNt::Native::HvOutputPrepareForHibernate outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallNotifyPartitionEvent`

**Kind:** `Hypercall` | **Code:** `0x0087` | **RVA:** `0x283960`

Ring -1 Hyper-V hypercall `HvCallNotifyPartitionEvent` (`0x0087`): invokes hypervisor `notify partition event` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x283960`) or `vmmcall` (AMD SVM -> `hvax64+0x299570`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0087U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputNotifyPartitionEvent` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (*a1)` across 5 case(s) (incl. `1`, `2`, `3`, `4`, `5`).
- **Callers (5 across corpus):** `ntoskrnl!HvlNotifyAcpiReenabled`, `ntoskrnl!HvlStartBootLogicalProcessors`, `ntoskrnl!HvlNotifyAllProcessorsStarted`, `ntoskrnl!HvlNotifyDebugDeviceAvailable`, `ntoskrnl!HvlNotifyRootCrashdump`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0087`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputNotifyPartitionEvent` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputNotifyPartitionEvent`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0087U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0087U);
CbNt::Native::HvInputNotifyPartitionEvent inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetLogicalProcessorRegisters`

**Kind:** `Hypercall` | **Code:** `0x0088` | **RVA:** `0x293700`

Ring -1 Hyper-V hypercall `HvCallGetLogicalProcessorRegisters` (`0x0088`): invokes hypervisor `get logical processor registers` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293700`) or `vmmcall` (AMD SVM -> `hvax64+0x211420`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0088U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `16B`, fixed output `0B`, rep output elem `16B`, dispatch flags `0x1`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvGetLogicalProcessorRegisters`, `ntoskrnl!HvlLpReadCpuid`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0088`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `const void*` | `in` | `8/4B` | Input payload (`fixed=0B`, `repElem=16B`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=16B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0088U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0088U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetLogicalProcessorRegisters`

**Kind:** `Hypercall` | **Code:** `0x0089` | **RVA:** `0x293F90`

Ring -1 Hyper-V hypercall `HvCallSetLogicalProcessorRegisters` (`0x0089`): invokes hypervisor `set logical processor registers` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293F90`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6E80`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0089U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `32B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvSetLogicalProcessorRegisters`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0089`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `const void*` | `in` | `8/4B` | Input payload (`fixed=0B`, `repElem=32B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0089U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0089U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallQueryAssociatedLpsForMda`

**Kind:** `Hypercall` | **Code:** `0x008A` | **RVA:** `0x293B60`

Ring -1 Hyper-V hypercall `HvCallQueryAssociatedLpsForMda` (`0x008A`): invokes hypervisor `query associated lps for mda` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293B60`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6B70`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x008AU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `2056B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputQueryAssociatedLpsForMda` (`1` field(s)); Output payload struct `HvOutputQueryAssociatedLpsForMda` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpBuildLpIndexCache`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x008A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputQueryAssociatedLpsForMda` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputQueryAssociatedLpsForMda`). |
| 2 | `outputPayload` | `HvOutputQueryAssociatedLpsForMda` | `out` | `2056/2056B` | Output payload buffer (`fixed=2056B`, `repElem=0B`, struct `HvOutputQueryAssociatedLpsForMda`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x008AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x008AU);
CbNt::Native::HvInputQueryAssociatedLpsForMda inBuf{};
CbNt::Native::HvOutputQueryAssociatedLpsForMda outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallNotifyPortRingEmpty`

**Kind:** `Hypercall` | **Code:** `0x008B` | **RVA:** `0x2923E0`

Ring -1 Hyper-V hypercall `HvCallNotifyPortRingEmpty` (`0x008B`): invokes hypervisor `notify port ring empty` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2923E0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5D90`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x008BU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputNotifyPortRingEmpty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvGetNextQueuedPort`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x008B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputNotifyPortRingEmpty` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputNotifyPortRingEmpty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x008BU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x008BU);
CbNt::Native::HvInputNotifyPortRingEmpty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallInjectSyntheticMachineCheckEvent`

**Kind:** `Hypercall` | **Code:** `0x008C` | **RVA:** `0x288C80`

Ring -1 Hyper-V hypercall `HvCallInjectSyntheticMachineCheckEvent` (`0x008C`): invokes hypervisor `inject synthetic machine check event` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x288C80`) or `vmmcall` (AMD SVM -> `hvax64+0x29D6B0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x008CU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `128B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputInjectSyntheticMachineCheckEvent` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvInjectSyntheticMachineCheckEvent`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x008C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputInjectSyntheticMachineCheckEvent` | `in` | `128/128B` | Input payload (`fixed=128B`, `repElem=0B`, struct `HvInputInjectSyntheticMachineCheckEvent`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x008CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x008CU);
CbNt::Native::HvInputInjectSyntheticMachineCheckEvent inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallScrubPartition`

**Kind:** `Hypercall` | **Code:** `0x008D` | **RVA:** `0x284050`

Ring -1 Hyper-V hypercall `HvCallScrubPartition` (`0x008D`): invokes hypervisor `scrub partition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x284050`) or `vmmcall` (AMD SVM -> `hvax64+0x299C50`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x008DU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputScrubPartition` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvScrubPartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x008D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputScrubPartition` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputScrubPartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x008DU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x008DU);
CbNt::Native::HvInputScrubPartition inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCollectLivedump`

**Kind:** `Hypercall` | **Code:** `0x008E` | **RVA:** `0x28C670`

Ring -1 Hyper-V hypercall `HvCallCollectLivedump` (`0x008E`): invokes hypervisor `collect livedump` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C670`) or `vmmcall` (AMD SVM -> `hvax64+0x2A0940`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x008EU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `16B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCollectLivedump` (`1` field(s)); Output payload struct `HvOutputCollectLivedump` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (2 across corpus):** `ntoskrnl!HvlCollectLivedump`, `securekernel!ShvlCollectLivedump`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x008E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCollectLivedump` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputCollectLivedump`). |
| 2 | `outputPayload` | `HvOutputCollectLivedump` | `out` | `16/16B` | Output payload buffer (`fixed=16B`, `repElem=0B`, struct `HvOutputCollectLivedump`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x008EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x008EU);
CbNt::Native::HvInputCollectLivedump inBuf{};
CbNt::Native::HvOutputCollectLivedump outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDisableHypervisor`

**Kind:** `Hypercall` | **Code:** `0x008F` | **RVA:** `0x27FA30`

Ring -1 Hyper-V hypercall `HvCallDisableHypervisor` (`0x008F`): invokes hypervisor `disable hypervisor` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27FA30`) or `vmmcall` (AMD SVM -> `hvax64+0x295EC0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x008FU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDisableHypervisor` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x008F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDisableHypervisor` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputDisableHypervisor`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x008FU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x008FU);
CbNt::Native::HvInputDisableHypervisor inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallModifySparseGpaPages`

**Kind:** `Hypercall` | **Code:** `0x0090` | **RVA:** `0x28EE50`

Ring -1 Hyper-V hypercall `HvCallModifySparseGpaPages` (`0x0090`): invokes hypervisor `modify sparse gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28EE50`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2910`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0090U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputModifySparseGpaPages` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvModifySparseGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0090`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputModifySparseGpaPages` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputModifySparseGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0090U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0090U);
CbNt::Native::HvInputModifySparseGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRegisterInterceptResult`

**Kind:** `Hypercall` | **Code:** `0x0091` | **RVA:** `0x295CC0`

Ring -1 Hyper-V hypercall `HvCallRegisterInterceptResult` (`0x0091`): invokes hypervisor `register intercept result` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x295CC0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8B10`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0091U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `64B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputRegisterInterceptResult` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvRegisterInterceptResult`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0091`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRegisterInterceptResult` | `in` | `64/64B` | Input payload (`fixed=64B`, `repElem=0B`, struct `HvInputRegisterInterceptResult`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0091U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0091U);
CbNt::Native::HvInputRegisterInterceptResult inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnregisterInterceptResult`

**Kind:** `Hypercall` | **Code:** `0x0092` | **RVA:** `0x295E00`

Ring -1 Hyper-V hypercall `HvCallUnregisterInterceptResult` (`0x0092`): invokes hypervisor `unregister intercept result` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x295E00`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8C50`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0092U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnregisterInterceptResult` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUnregisterInterceptResult`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0092`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnregisterInterceptResult` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputUnregisterInterceptResult`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0092U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0092U);
CbNt::Native::HvInputUnregisterInterceptResult inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAssertVirtualInterrupt`

**Kind:** `Hypercall` | **Code:** `0x0094` | **RVA:** `0x291310`

Ring -1 Hyper-V hypercall `HvCallAssertVirtualInterrupt` (`0x0094`): invokes hypervisor `assert virtual interrupt` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291310`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4DB0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0094U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAssertVirtualInterrupt` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvAssertVirtualInterrupt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0094`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAssertVirtualInterrupt` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputAssertVirtualInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0094U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0094U);
CbNt::Native::HvInputAssertVirtualInterrupt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreatePortV2`

**Kind:** `Hypercall` | **Code:** `0x0095` | **RVA:** `0x291AB0`

Ring -1 Hyper-V hypercall `HvCallCreatePortV2` (`0x0095`): invokes hypervisor `create port v2` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291AB0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A54B0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0095U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `56B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreatePortV2` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (*(UINT32 *)(a1 + 24))` across 3 case(s) (incl. `1`, `2`, `3`).
- **Callers (1 across corpus):** `winhvr!WinHvCreatePort`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0095`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreatePortV2` | `in` | `56/56B` | Input payload (`fixed=56B`, `repElem=0B`, struct `HvInputCreatePortV2`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0095U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0095U);
CbNt::Native::HvInputCreatePortV2 inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallConnectPortV2`

**Kind:** `Hypercall` | **Code:** `0x0096` | **RVA:** `0x2916F0`

Ring -1 Hyper-V hypercall `HvCallConnectPortV2` (`0x0096`): invokes hypervisor `connect port v2` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2916F0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5110`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0096U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `72B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputConnectPortV2` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvConnectPort`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0096`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputConnectPortV2` | `in` | `72/72B` | Input payload (`fixed=72B`, `repElem=0B`, struct `HvInputConnectPortV2`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0096U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0096U);
CbNt::Native::HvInputConnectPortV2 inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetSpaPageList`

**Kind:** `Hypercall` | **Code:** `0x0097` | **RVA:** `0x294D00`

Ring -1 Hyper-V hypercall `HvCallGetSpaPageList` (`0x0097`): invokes hypervisor `get spa page list` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294D00`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1860`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0097U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `4096B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetSpaPageList` (`1` field(s)); Output payload struct `HvOutputGetSpaPageList` (`1` field(s)).
- **Callers (1 across corpus):** `ntoskrnl!HvlpInvokeGetPageListHypercall`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0097`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetSpaPageList` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetSpaPageList`). |
| 2 | `outputPayload` | `HvOutputGetSpaPageList` | `out` | `4096/4096B` | Output payload buffer (`fixed=4096B`, `repElem=0B`, struct `HvOutputGetSpaPageList`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0097U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0097U);
CbNt::Native::HvInputGetSpaPageList inBuf{};
CbNt::Native::HvOutputGetSpaPageList outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallStartVirtualProcessor`

**Kind:** `Hypercall` | **Code:** `0x0099` | **RVA:** `0x289640`

Ring -1 Hyper-V hypercall `HvCallStartVirtualProcessor` (`0x0099`): invokes hypervisor `start virtual processor` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x289640`) or `vmmcall` (AMD SVM -> `hvax64+0x29E050`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0099U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `240B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputStartVirtualProcessor` (`5` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpStartVirtualProcessor`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0099`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputStartVirtualProcessor` | `in` | `240/240B` | Input payload (`fixed=240B`, `repElem=0B`, struct `HvInputStartVirtualProcessor`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0099U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0099U);
CbNt::Native::HvInputStartVirtualProcessor inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetVpIndexFromApicId`

**Kind:** `Hypercall` | **Code:** `0x009A` | **RVA:** `0x292250`

Ring -1 Hyper-V hypercall `HvCallGetVpIndexFromApicId` (`0x009A`): invokes hypervisor `get vp index from apic id` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292250`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5C30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x009AU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `4B`, fixed output `0B`, rep output elem `4B`, dispatch flags `0x1`; Input payload struct `HvInputGetVpIndexFromApicId` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpGetVpIndexFromApicId`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x009A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetVpIndexFromApicId` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=4B`, struct `HvInputGetVpIndexFromApicId`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=4B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x009AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x009AU);
CbNt::Native::HvInputGetVpIndexFromApicId inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallInitializePowerStatistics`

**Kind:** `Hypercall` | **Code:** `0x009B` | **RVA:** `0x298590`

Ring -1 Hyper-V hypercall `HvCallInitializePowerStatistics` (`0x009B`): invokes hypervisor `initialize power statistics` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x298590`) or `vmmcall` (AMD SVM -> `hvax64+0x2AA840`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x009BU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `520B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputInitializePowerStatistics` (`1` field(s)); Output payload struct `HvOutputInitializePowerStatistics` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (v6)` across 4 case(s) (incl. `0`, `4`, `5`, `7`).
- **Callers (1 across corpus):** `ntoskrnl!HvlpInitializePowerStatistics`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x009B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputInitializePowerStatistics` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputInitializePowerStatistics`). |
| 2 | `outputPayload` | `HvOutputInitializePowerStatistics` | `out` | `520/520B` | Output payload buffer (`fixed=520B`, `repElem=0B`, struct `HvOutputInitializePowerStatistics`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x009BU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x009BU);
CbNt::Native::HvInputInitializePowerStatistics inBuf{};
CbNt::Native::HvOutputInitializePowerStatistics outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetPowerProperty`

**Kind:** `Hypercall` | **Code:** `0x009C` | **RVA:** `0x298F70`

Ring -1 Hyper-V hypercall `HvCallSetPowerProperty` (`0x009C`): invokes hypervisor `set power property` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x298F70`) or `vmmcall` (AMD SVM -> `hvax64+0x2AB2B0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x009CU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `536B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetPowerProperty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (v4)` across 7 case(s) (incl. `0`, `1`, `2`, `3`, `5`, `6`); Checks flag/bitmask branch(es): `g_AtomicCount_FE0E0 & 0x7FFFFFFF`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpSetPowerProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x009C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetPowerProperty` | `in` | `536/536B` | Input payload (`fixed=536B`, `repElem=0B`, struct `HvInputSetPowerProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x009CU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x009CU);
CbNt::Native::HvInputSetPowerProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreatePasidSpace`

**Kind:** `Hypercall` | **Code:** `0x009D` | **RVA:** `0x27DA00`

Ring -1 Hyper-V hypercall `HvCallCreatePasidSpace` (`0x009D`): invokes hypervisor `create pasid space` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DA00`) or `vmmcall` (AMD SVM -> `hvax64+0x293F30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x009DU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreatePasidSpace` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlCreatePasidSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x009D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreatePasidSpace` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputCreatePasidSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x009DU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x009DU);
CbNt::Native::HvInputCreatePasidSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSlot_0x009E`

**Kind:** `Hypercall` | **Code:** `0x009E` | **RVA:** `0x27DBD0`

Unpublished active Ring -1 Hyper-V hypercall slot `0x009E` dispatched by both `hvix64.exe` (Intel VMX, RVA `0x27DBD0`) and `hvax64.exe` (AMD SVM, RVA `0x294100`) with identical dispatch-table geometry; no first-party TLFS name or kernel caller symbol exists in Build 26340.

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DBD0`) or `vmmcall` (AMD SVM -> `hvax64+0x294100`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x009EU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSlot_0x009E` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x009E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSlot_0x009E` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputSlot_0x009E`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x009EU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x009EU);
CbNt::Native::HvInputSlot_0x009E inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetPasidAddressSpace`

**Kind:** `Hypercall` | **Code:** `0x009F` | **RVA:** `0x27EF10`

Ring -1 Hyper-V hypercall `HvCallSetPasidAddressSpace` (`0x009F`): invokes hypervisor `set pasid address space` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27EF10`) or `vmmcall` (AMD SVM -> `hvax64+0x295460`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x009FU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetPasidAddressSpace` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlSetPasidAddressSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x009F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetPasidAddressSpace` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputSetPasidAddressSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x009FU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x009FU);
CbNt::Native::HvInputSetPasidAddressSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushPasidAddressSpace`

**Kind:** `Hypercall` | **Code:** `0x00A0` | **RVA:** `0x27E4A0`

Ring -1 Hyper-V hypercall `HvCallFlushPasidAddressSpace` (`0x00A0`): invokes hypervisor `flush pasid address space` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E4A0`) or `vmmcall` (AMD SVM -> `hvax64+0x2949D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A0U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFlushPasidAddressSpace` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpFlushPasidAddressSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A0`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushPasidAddressSpace` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputFlushPasidAddressSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A0U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A0U);
CbNt::Native::HvInputFlushPasidAddressSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushPasidAddressList`

**Kind:** `Hypercall` | **Code:** `0x00A1` | **RVA:** `0x27E410`

Ring -1 Hyper-V hypercall `HvCallFlushPasidAddressList` (`0x00A1`): invokes hypervisor `flush pasid address list` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E410`) or `vmmcall` (AMD SVM -> `hvax64+0x294940`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A1U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputFlushPasidAddressList` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpSlowFlushPasidAddressList`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A1`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushPasidAddressList` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputFlushPasidAddressList`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A1U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A1U);
CbNt::Native::HvInputFlushPasidAddressList inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAttachPasidSpace`

**Kind:** `Hypercall` | **Code:** `0x00A2` | **RVA:** `0x27D700`

Ring -1 Hyper-V hypercall `HvCallAttachPasidSpace` (`0x00A2`): invokes hypervisor `attach pasid space` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D700`) or `vmmcall` (AMD SVM -> `hvax64+0x293C30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A2U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAttachPasidSpace` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlAttachPasidSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A2`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAttachPasidSpace` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputAttachPasidSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A2U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A2U);
CbNt::Native::HvInputAttachPasidSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDetachPasidSpace`

**Kind:** `Hypercall` | **Code:** `0x00A3` | **RVA:** `0x27DEE0`

Ring -1 Hyper-V hypercall `HvCallDetachPasidSpace` (`0x00A3`): invokes hypervisor `detach pasid space` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DEE0`) or `vmmcall` (AMD SVM -> `hvax64+0x294410`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A3U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDetachPasidSpace` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDetachPasidSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A3`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDetachPasidSpace` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDetachPasidSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A3U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A3U);
CbNt::Native::HvInputDetachPasidSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallEnablePasid`

**Kind:** `Hypercall` | **Code:** `0x00A4` | **RVA:** `0x27E0A0`

Ring -1 Hyper-V hypercall `HvCallEnablePasid` (`0x00A4`): invokes hypervisor `enable pasid` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E0A0`) or `vmmcall` (AMD SVM -> `hvax64+0x2945D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A4U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputEnablePasid` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlEnablePasid`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A4`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputEnablePasid` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputEnablePasid`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A4U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A4U);
CbNt::Native::HvInputEnablePasid inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDisablePasid`

**Kind:** `Hypercall` | **Code:** `0x00A5` | **RVA:** `0x27DFB0`

Ring -1 Hyper-V hypercall `HvCallDisablePasid` (`0x00A5`): invokes hypervisor `disable pasid` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DFB0`) or `vmmcall` (AMD SVM -> `hvax64+0x2944E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A5U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDisablePasid` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDisablePasid`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A5`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDisablePasid` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputDisablePasid`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A5U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A5U);
CbNt::Native::HvInputDisablePasid inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAcknowledgePageRequest`

**Kind:** `Hypercall` | **Code:** `0x00A6` | **RVA:** `0x27CFB0`

Ring -1 Hyper-V hypercall `HvCallAcknowledgePageRequest` (`0x00A6`): invokes hypervisor `acknowledge page request` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27CFB0`) or `vmmcall` (AMD SVM -> `hvax64+0x2934E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A6U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `32B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpSlowAcknowledgePageRequest`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A6`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `const void*` | `in` | `8/4B` | Input payload (`fixed=0B`, `repElem=32B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A6U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A6U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreatePrQueue`

**Kind:** `Hypercall` | **Code:** `0x00A7` | **RVA:** `0x27D900`

Ring -1 Hyper-V hypercall `HvCallCreatePrQueue` (`0x00A7`): invokes hypervisor `create pr queue` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D900`) or `vmmcall` (AMD SVM -> `hvax64+0x293E30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A7U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreatePrQueue` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlCreatePrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A7`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreatePrQueue` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputCreatePrQueue`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A7U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A7U);
CbNt::Native::HvInputCreatePrQueue inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeletePrQueue`

**Kind:** `Hypercall` | **Code:** `0x00A8` | **RVA:** `0x27DAF0`

Ring -1 Hyper-V hypercall `HvCallDeletePrQueue` (`0x00A8`): invokes hypervisor `delete pr queue` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DAF0`) or `vmmcall` (AMD SVM -> `hvax64+0x294020`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A8U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeletePrQueue` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDeletePrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A8`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeletePrQueue` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDeletePrQueue`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A8U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A8U);
CbNt::Native::HvInputDeletePrQueue inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallClearPrqStalled`

**Kind:** `Hypercall` | **Code:** `0x00A9` | **RVA:** `0x27EE40`

Ring -1 Hyper-V hypercall `HvCallClearPrqStalled` (`0x00A9`): invokes hypervisor `clear prq stalled` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27EE40`) or `vmmcall` (AMD SVM -> `hvax64+0x295390`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00A9U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputClearPrqStalled` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlClearPrqStalled`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00A9`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputClearPrqStalled` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputClearPrqStalled`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00A9U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00A9U);
CbNt::Native::HvInputClearPrqStalled inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetDeviceCapabilities`

**Kind:** `Hypercall` | **Code:** `0x00AA` | **RVA:** `0x27E500`

Ring -1 Hyper-V hypercall `HvCallGetDeviceCapabilities` (`0x00AA`): invokes hypervisor `get device capabilities` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E500`) or `vmmcall` (AMD SVM -> `hvax64+0x294A30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00AAU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `16B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetDeviceCapabilities` (`1` field(s)); Output payload struct `HvOutputGetDeviceCapabilities` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlGetDeviceCapabilities`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00AA`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetDeviceCapabilities` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetDeviceCapabilities`). |
| 2 | `outputPayload` | `HvOutputGetDeviceCapabilities` | `out` | `16/16B` | Output payload buffer (`fixed=16B`, `repElem=0B`, struct `HvOutputGetDeviceCapabilities`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00AAU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00AAU);
CbNt::Native::HvInputGetDeviceCapabilities inBuf{};
CbNt::Native::HvOutputGetDeviceCapabilities outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetPhysicalDeviceProperty`

**Kind:** `Hypercall` | **Code:** `0x00AB` | **RVA:** `0x27EFF0`

Ring -1 Hyper-V hypercall `HvCallSetPhysicalDeviceProperty` (`0x00AB`): invokes hypervisor `set physical device property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27EFF0`) or `vmmcall` (AMD SVM -> `hvax64+0x295540`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00ABU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputSetPhysicalDeviceProperty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (2 across corpus):** `winhvr!WinHvSetPhysicalDeviceProperty`, `ntoskrnl!HvlSetDeviceDmaEnabled`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00AB`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetPhysicalDeviceProperty` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputSetPhysicalDeviceProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00ABU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00ABU);
CbNt::Native::HvInputSetPhysicalDeviceProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallTranslateVirtualAddressEx`

**Kind:** `Hypercall` | **Code:** `0x00AC` | **RVA:** `0x28FDD0`

Ring -1 Hyper-V hypercall `HvCallTranslateVirtualAddressEx` (`0x00AC`): invokes hypervisor `translate virtual address ex` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FDD0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A38C0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00ACU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `64B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputTranslateVirtualAddressEx` (`1` field(s)); Output payload struct `HvOutputTranslateVirtualAddressEx` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvTranslateVirtualAddress`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00AC`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputTranslateVirtualAddressEx` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputTranslateVirtualAddressEx`). |
| 2 | `outputPayload` | `HvOutputTranslateVirtualAddressEx` | `out` | `64/64B` | Output payload buffer (`fixed=64B`, `repElem=0B`, struct `HvOutputTranslateVirtualAddressEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00ACU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00ACU);
CbNt::Native::HvInputTranslateVirtualAddressEx inBuf{};
CbNt::Native::HvOutputTranslateVirtualAddressEx outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCheckForIoIntercept`

**Kind:** `Hypercall` | **Code:** `0x00AD` | **RVA:** `0x2951B0`

Ring -1 Hyper-V hypercall `HvCallCheckForIoIntercept` (`0x00AD`): invokes hypervisor `check for io intercept` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2951B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8000`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00ADU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCheckForIoIntercept` (`1` field(s)); Output payload struct `HvOutputCheckForIoIntercept` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvCheckForIoIntercept`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00AD`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCheckForIoIntercept` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputCheckForIoIntercept`). |
| 2 | `outputPayload` | `HvOutputCheckForIoIntercept` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputCheckForIoIntercept`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00ADU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00ADU);
CbNt::Native::HvInputCheckForIoIntercept inBuf{};
CbNt::Native::HvOutputCheckForIoIntercept outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetGpaPageAttributes`

**Kind:** `Hypercall` | **Code:** `0x00AE` | **RVA:** `0x28FB30`

Ring -1 Hyper-V hypercall `HvCallSetGpaPageAttributes` (`0x00AE`): invokes hypervisor `set gpa page attributes` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FB30`) or `vmmcall` (AMD SVM -> `hvax64+0x2A35F0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00AEU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputSetGpaPageAttributes` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlSetGpaPageAttributes`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00AE`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetGpaPageAttributes` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputSetGpaPageAttributes`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00AEU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00AEU);
CbNt::Native::HvInputSetGpaPageAttributes inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushGuestPhysicalAddressSpace`

**Kind:** `Hypercall` | **Code:** `0x00AF` | **RVA:** `0x28DC40`

Ring -1 Hyper-V hypercall `HvCallFlushGuestPhysicalAddressSpace` (`0x00AF`): invokes hypervisor `flush guest physical address space` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DC40`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1920`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00AFU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFlushGuestPhysicalAddressSpace` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00AF`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushGuestPhysicalAddressSpace` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputFlushGuestPhysicalAddressSpace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_INVALID_VP_STATE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00AFU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00AFU);
CbNt::Native::HvInputFlushGuestPhysicalAddressSpace inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushGuestPhysicalAddressList`

**Kind:** `Hypercall` | **Code:** `0x00B0` | **RVA:** `0x28DBB0`

Ring -1 Hyper-V hypercall `HvCallFlushGuestPhysicalAddressList` (`0x00B0`): invokes hypervisor `flush guest physical address list` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DBB0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1890`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B0U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputFlushGuestPhysicalAddressList` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B0`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushGuestPhysicalAddressList` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputFlushGuestPhysicalAddressList`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_INVALID_VP_STATE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B0U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B0U);
CbNt::Native::HvInputFlushGuestPhysicalAddressList inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreateDeviceDomain`

**Kind:** `Hypercall` | **Code:** `0x00B1` | **RVA:** `0x28D9B0`

Ring -1 Hyper-V hypercall `HvCallCreateDeviceDomain` (`0x00B1`): invokes hypervisor `create device domain` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D9B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A16D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B1U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreateDeviceDomain` (`5` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaAllocateDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B1`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreateDeviceDomain` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputCreateDeviceDomain`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B1U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B1U);
CbNt::Native::HvInputCreateDeviceDomain inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAttachDeviceDomain`

**Kind:** `Hypercall` | **Code:** `0x00B2` | **RVA:** `0x27D250`

Ring -1 Hyper-V hypercall `HvCallAttachDeviceDomain` (`0x00B2`): invokes hypervisor `attach device domain` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D250`) or `vmmcall` (AMD SVM -> `hvax64+0x293780`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B2U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAttachDeviceDomain` (`5` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Checks flag/bitmask branch(es): `g_data_B1F24 & 0x40`.
- **Callers (2 across corpus):** `securekernel!ShvlAttachDeviceDomain`, `ntoskrnl!HvlDmaAttachDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B2`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAttachDeviceDomain` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputAttachDeviceDomain`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B2U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B2U);
CbNt::Native::HvInputAttachDeviceDomain inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapDeviceGpaPages`

**Kind:** `Hypercall` | **Code:** `0x00B3` | **RVA:** `0x28E3C0`

Ring -1 Hyper-V hypercall `HvCallMapDeviceGpaPages` (`0x00B3`): invokes hypervisor `map device gpa pages` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E3C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1E80`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B3U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputMapDeviceGpaPages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlMapDeviceGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B3`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapDeviceGpaPages` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=8B`, struct `HvInputMapDeviceGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B3U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B3U);
CbNt::Native::HvInputMapDeviceGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapDeviceGpaPages`

**Kind:** `Hypercall` | **Code:** `0x00B4` | **RVA:** `0x290680`

Ring -1 Hyper-V hypercall `HvCallUnmapDeviceGpaPages` (`0x00B4`): invokes hypervisor `unmap device gpa pages` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x290680`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4170`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B4U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUnmapDeviceGpaPages` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `securekernel!ShvlUnmapDeviceGpaPages`, `ntoskrnl!HvlDmaAllocateDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B4`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapDeviceGpaPages` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputUnmapDeviceGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B4U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B4U);
CbNt::Native::HvInputUnmapDeviceGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreateCpuGroup`

**Kind:** `Hypercall` | **Code:** `0x00B5` | **RVA:** `0x28B980`

Ring -1 Hyper-V hypercall `HvCallCreateCpuGroup` (`0x00B5`): invokes hypervisor `create cpu group` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28B980`) or `vmmcall` (AMD SVM -> `hvax64+0x29FC70`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B5U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x2`; Output payload struct `HvOutputCreateCpuGroup` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (3 across corpus):** `winhvr!WinHvCreateCpuGroup`, `ntoskrnl!HvlDmaAttachDeviceDomain`, `securekernel!ShvlAttachDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B5`, fast-mode bit, and repeat count/start index. |
| 1 | `outputPayload` | `HvOutputCreateCpuGroup` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputCreateCpuGroup`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B5U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B5U);
CbNt::Native::HvOutputCreateCpuGroup outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeleteCpuGroup`

**Kind:** `Hypercall` | **Code:** `0x00B6` | **RVA:** `0x28BA40`

Ring -1 Hyper-V hypercall `HvCallDeleteCpuGroup` (`0x00B6`): invokes hypervisor `delete cpu group` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BA40`) or `vmmcall` (AMD SVM -> `hvax64+0x29FD30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B6U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeleteCpuGroup` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvDeleteCpuGroup`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B6`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeleteCpuGroup` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputDeleteCpuGroup`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B6U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B6U);
CbNt::Native::HvInputDeleteCpuGroup inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetCpuGroupProperty`

**Kind:** `Hypercall` | **Code:** `0x00B7` | **RVA:** `0x28BB50`

Ring -1 Hyper-V hypercall `HvCallGetCpuGroupProperty` (`0x00B7`): invokes hypervisor `get cpu group property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BB50`) or `vmmcall` (AMD SVM -> `hvax64+0x29FE40`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B7U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetCpuGroupProperty` (`3` field(s)); Output payload struct `HvOutputGetCpuGroupProperty` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (v3)` across 3 case(s) (incl. `65536`, `131072`, `196608`).
- **Callers (1 across corpus):** `winhvr!WinHvGetCpuGroupProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B7`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetCpuGroupProperty` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetCpuGroupProperty`). |
| 2 | `outputPayload` | `HvOutputGetCpuGroupProperty` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetCpuGroupProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_UNKNOWN_PROPERTY`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B7U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B7U);
CbNt::Native::HvInputGetCpuGroupProperty inBuf{};
CbNt::Native::HvOutputGetCpuGroupProperty outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetCpuGroupProperty`

**Kind:** `Hypercall` | **Code:** `0x00B8` | **RVA:** `0x28C0C0`

Ring -1 Hyper-V hypercall `HvCallSetCpuGroupProperty` (`0x00B8`): invokes hypervisor `set cpu group property` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C0C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A0390`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B8U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetCpuGroupProperty` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Dispatches `switch (v3)` across 3 case(s) (incl. `65536`, `131072`, `196608`).
- **Callers (1 across corpus):** `winhvr!WinHvSetCpuGroupProperty`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B8`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetCpuGroupProperty` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputSetCpuGroupProperty`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_UNKNOWN_PROPERTY`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B8U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B8U);
CbNt::Native::HvInputSetCpuGroupProperty inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetCpuGroupAffinity`

**Kind:** `Hypercall` | **Code:** `0x00B9` | **RVA:** `0x28BA90`

Ring -1 Hyper-V hypercall `HvCallGetCpuGroupAffinity` (`0x00B9`): invokes hypervisor `get cpu group affinity` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BA90`) or `vmmcall` (AMD SVM -> `hvax64+0x29FD80`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00B9U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `280B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetCpuGroupAffinity` (`1` field(s)); Output payload struct `HvOutputGetCpuGroupAffinity` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetCpuGroupAffinity`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00B9`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetCpuGroupAffinity` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputGetCpuGroupAffinity`). |
| 2 | `outputPayload` | `HvOutputGetCpuGroupAffinity` | `out` | `280/280B` | Output payload buffer (`fixed=280B`, `repElem=0B`, struct `HvOutputGetCpuGroupAffinity`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00B9U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00B9U);
CbNt::Native::HvInputGetCpuGroupAffinity inBuf{};
CbNt::Native::HvOutputGetCpuGroupAffinity outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetNextCpuGroup`

**Kind:** `Hypercall` | **Code:** `0x00BA` | **RVA:** `0x28BCB0`

Ring -1 Hyper-V hypercall `HvCallGetNextCpuGroup` (`0x00BA`): invokes hypervisor `get next cpu group` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BCB0`) or `vmmcall` (AMD SVM -> `hvax64+0x29FFA0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00BAU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetNextCpuGroup` (`1` field(s)); Output payload struct `HvOutputGetNextCpuGroup` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvGetNextCpuGroup`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00BA`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetNextCpuGroup` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputGetNextCpuGroup`). |
| 2 | `outputPayload` | `HvOutputGetNextCpuGroup` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetNextCpuGroup`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00BAU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00BAU);
CbNt::Native::HvInputGetNextCpuGroup inBuf{};
CbNt::Native::HvOutputGetNextCpuGroup outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetNextCpuGroupPartition`

**Kind:** `Hypercall` | **Code:** `0x00BB` | **RVA:** `0x28BD00`

Ring -1 Hyper-V hypercall `HvCallGetNextCpuGroupPartition` (`0x00BB`): invokes hypervisor `get next cpu group partition` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28BD00`) or `vmmcall` (AMD SVM -> `hvax64+0x29FFF0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00BBU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetNextCpuGroupPartition` (`1` field(s)); Output payload struct `HvOutputGetNextCpuGroupPartition` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetNextCpuGroupPartition`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00BB`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetNextCpuGroupPartition` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetNextCpuGroupPartition`). |
| 2 | `outputPayload` | `HvOutputGetNextCpuGroupPartition` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputGetNextCpuGroupPartition`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00BBU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00BBU);
CbNt::Native::HvInputGetNextCpuGroupPartition inBuf{};
CbNt::Native::HvOutputGetNextCpuGroupPartition outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAddPhysicalMemory`

**Kind:** `Hypercall` | **Code:** `0x00BC` | **RVA:** `0x28D610`

Ring -1 Hyper-V hypercall `HvCallAddPhysicalMemory` (`0x00BC`): invokes hypervisor `add physical memory` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D610`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1330`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00BCU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputAddPhysicalMemory` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvAddPhysicalMemory`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00BC`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAddPhysicalMemory` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputAddPhysicalMemory`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00BCU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00BCU);
CbNt::Native::HvInputAddPhysicalMemory inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCompleteIntercept`

**Kind:** `Hypercall` | **Code:** `0x00BD` | **RVA:** `0x2953F0`

Ring -1 Hyper-V hypercall `HvCallCompleteIntercept` (`0x00BD`): invokes hypervisor `complete intercept` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2953F0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8240`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00BDU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputCompleteIntercept` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvCompleteIntercept`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00BD`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCompleteIntercept` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputCompleteIntercept`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00BDU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00BDU);
CbNt::Native::HvInputCompleteIntercept inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPrecommitGpaPages`

**Kind:** `Hypercall` | **Code:** `0x00BE` | **RVA:** `0x28F3D0`

Ring -1 Hyper-V hypercall `HvCallPrecommitGpaPages` (`0x00BE`): invokes hypervisor `precommit gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28F3D0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2E90`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00BEU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputPrecommitGpaPages` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvPrecommitGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00BE`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPrecommitGpaPages` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputPrecommitGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00BEU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00BEU);
CbNt::Native::HvInputPrecommitGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUncommitGpaPages`

**Kind:** `Hypercall` | **Code:** `0x00BF` | **RVA:** `0x2904E0`

Ring -1 Hyper-V hypercall `HvCallUncommitGpaPages` (`0x00BF`): invokes hypervisor `uncommit gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2904E0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A3FD0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00BFU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUncommitGpaPages` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUncommitGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00BF`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUncommitGpaPages` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputUncommitGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00BFU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00BFU);
CbNt::Native::HvInputUncommitGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSignalEventDirect`

**Kind:** `Hypercall` | **Code:** `0x00C0` | **RVA:** `0x292CC0`

Ring -1 Hyper-V hypercall `HvCallSignalEventDirect` (`0x00C0`): invokes hypervisor `signal event direct` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292CC0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6260`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C0U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSignalEventDirect` (`5` field(s)); Output payload struct `HvOutputSignalEventDirect` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvSignalEventDirect`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C0`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSignalEventDirect` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputSignalEventDirect`). |
| 2 | `outputPayload` | `HvOutputSignalEventDirect` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputSignalEventDirect`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C0U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C0U);
CbNt::Native::HvInputSignalEventDirect inBuf{};
CbNt::Native::HvOutputSignalEventDirect outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPostMessageDirect`

**Kind:** `Hypercall` | **Code:** `0x00C1` | **RVA:** `0x292550`

Ring -1 Hyper-V hypercall `HvCallPostMessageDirect` (`0x00C1`): invokes hypervisor `post message direct` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x292550`) or `vmmcall` (AMD SVM -> `hvax64+0x2A5F00`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C1U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `280B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputPostMessageDirect` (`7` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvPostMessageDirect`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C1`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPostMessageDirect` | `in` | `280/280B` | Input payload (`fixed=280B`, `repElem=0B`, struct `HvInputPostMessageDirect`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C1U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C1U);
CbNt::Native::HvInputPostMessageDirect inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDispatchVp`

**Kind:** `Hypercall` | **Code:** `0x00C2` | **RVA:** `0x288170`

Ring -1 Hyper-V hypercall `HvCallDispatchVp` (`0x00C2`): invokes hypervisor `dispatch vp` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x288170`) or `vmmcall` (AMD SVM -> `hvax64+0x29CB60`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C2U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDispatchVp` (`5` field(s)); Output payload struct `HvOutputDispatchVp` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpVpDispatchLoop`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C2`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDispatchVp` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputDispatchVp`). |
| 2 | `outputPayload` | `HvOutputDispatchVp` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputDispatchVp`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C2U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C2U);
CbNt::Native::HvInputDispatchVp inBuf{};
CbNt::Native::HvOutputDispatchVp outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallProcessIommuPrq`

**Kind:** `Hypercall` | **Code:** `0x00C3` | **RVA:** `0x27E9C0`

Ring -1 Hyper-V hypercall `HvCallProcessIommuPrq` (`0x00C3`): invokes hypervisor `process iommu prq` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E9C0`) or `vmmcall` (AMD SVM -> `hvax64+0x294F10`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C3U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputProcessIommuPrq` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Checks flag/bitmask branch(es): `g_data_B1F24 & 0x30`.
- **Callers (1 across corpus):** `ntoskrnl!HvlpProcessIommuPrq`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C3`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputProcessIommuPrq` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputProcessIommuPrq`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C3U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C3U);
CbNt::Native::HvInputProcessIommuPrq inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDetachDeviceDomain`

**Kind:** `Hypercall` | **Code:** `0x00C4` | **RVA:** `0x27DD40`

Ring -1 Hyper-V hypercall `HvCallDetachDeviceDomain` (`0x00C4`): invokes hypervisor `detach device domain` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DD40`) or `vmmcall` (AMD SVM -> `hvax64+0x294270`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C4U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDetachDeviceDomain` (`2` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaDetachDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C4`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDetachDeviceDomain` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDetachDeviceDomain`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C4U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C4U);
CbNt::Native::HvInputDetachDeviceDomain inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeleteDeviceDomain`

**Kind:** `Hypercall` | **Code:** `0x00C5` | **RVA:** `0x28DA80`

Ring -1 Hyper-V hypercall `HvCallDeleteDeviceDomain` (`0x00C5`): invokes hypervisor `delete device domain` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DA80`) or `vmmcall` (AMD SVM -> `hvax64+0x2A17A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C5U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeleteDeviceDomain` (`4` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaDeleteDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C5`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeleteDeviceDomain` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputDeleteDeviceDomain`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C5U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C5U);
CbNt::Native::HvInputDeleteDeviceDomain inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapDeviceSparsePages`

**Kind:** `Hypercall` | **Code:** `0x00C7` | **RVA:** `0x28E7B0`

Ring -1 Hyper-V hypercall `HvCallMapDeviceSparsePages` (`0x00C7`): invokes hypervisor `map device sparse pages` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E7B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2270`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C7U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `16B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputMapDeviceSparsePages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaMapDeviceSparsePages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C7`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapDeviceSparsePages` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=16B`, struct `HvInputMapDeviceSparsePages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C7U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C7U);
CbNt::Native::HvInputMapDeviceSparsePages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapDeviceSparsePages`

**Kind:** `Hypercall` | **Code:** `0x00C8` | **RVA:** `0x290980`

Ring -1 Hyper-V hypercall `HvCallUnmapDeviceSparsePages` (`0x00C8`): invokes hypervisor `unmap device sparse pages` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x290980`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4470`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C8U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUnmapDeviceSparsePages` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaUnmapDeviceSparsePages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C8`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapDeviceSparsePages` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=8B`, struct `HvInputUnmapDeviceSparsePages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C8U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C8U);
CbNt::Native::HvInputUnmapDeviceSparsePages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetGpaPagesAccessState`

**Kind:** `Hypercall` | **Code:** `0x00C9` | **RVA:** `0x28DF80`

Ring -1 Hyper-V hypercall `HvCallGetGpaPagesAccessState` (`0x00C9`): invokes hypervisor `get gpa pages access state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28DF80`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1A40`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00C9U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `1B`, dispatch flags `0x1`; Input payload struct `HvInputGetGpaPagesAccessState` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvGetGpaPagesAccessState`, `ntoskrnl!HvlGetGpaPagesAccessState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00C9`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetGpaPagesAccessState` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetGpaPagesAccessState`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=1B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00C9U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00C9U);
CbNt::Native::HvInputGetGpaPagesAccessState inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetSparseGpaPagesAccessState`

**Kind:** `Hypercall` | **Code:** `0x00CA` | **RVA:** `0x28E1D0`

Ring -1 Hyper-V hypercall `HvCallGetSparseGpaPagesAccessState` (`0x00CA`): invokes hypervisor `get sparse gpa pages access state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E1D0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1C90`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00CAU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `1B`, dispatch flags `0x1`; Input payload struct `HvInputGetSparseGpaPagesAccessState` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvGetSparseGpaPagesAccessState`, `ntoskrnl!HvlGetSparseGpaPagesAccessState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00CA`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetSparseGpaPagesAccessState` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputGetSparseGpaPagesAccessState`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=1B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00CAU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00CAU);
CbNt::Native::HvInputGetSparseGpaPagesAccessState inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallQueryVtlProtectionMaskRange`

**Kind:** `Hypercall` | **Code:** `0x00CC` | **RVA:** `0x28F4B0`

Ring -1 Hyper-V hypercall `HvCallQueryVtlProtectionMaskRange` (`0x00CC`): invokes hypervisor `query vtl protection mask range` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28F4B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2F70`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00CCU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `4B`, dispatch flags `0x1`; Input payload struct `HvInputQueryVtlProtectionMaskRange` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvQueryVtlProtectionMaskRange`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00CC`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputQueryVtlProtectionMaskRange` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputQueryVtlProtectionMaskRange`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=4B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00CCU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00CCU);
CbNt::Native::HvInputQueryVtlProtectionMaskRange inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallModifyVtlProtectionMaskRange`

**Kind:** `Hypercall` | **Code:** `0x00CD` | **RVA:** `0x28F1F0`

Ring -1 Hyper-V hypercall `HvCallModifyVtlProtectionMaskRange` (`0x00CD`): invokes hypervisor `modify vtl protection mask range` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28F1F0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2CB0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00CDU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `4B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputModifyVtlProtectionMaskRange` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvModifyVtlProtectionMaskRange`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00CD`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputModifyVtlProtectionMaskRange` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=4B`, struct `HvInputModifyVtlProtectionMaskRange`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00CDU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00CDU);
CbNt::Native::HvInputModifyVtlProtectionMaskRange inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallConfigureDeviceDomain`

**Kind:** `Hypercall` | **Code:** `0x00CE` | **RVA:** `0x27D7F0`

Ring -1 Hyper-V hypercall `HvCallConfigureDeviceDomain` (`0x00CE`): invokes hypervisor `configure device domain` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D7F0`) or `vmmcall` (AMD SVM -> `hvax64+0x293D20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00CEU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputConfigureDeviceDomain` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaConfigureDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00CE`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputConfigureDeviceDomain` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputConfigureDeviceDomain`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00CEU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00CEU);
CbNt::Native::HvInputConfigureDeviceDomain inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushDeviceDomain`

**Kind:** `Hypercall` | **Code:** `0x00D0` | **RVA:** `0x27E190`

Ring -1 Hyper-V hypercall `HvCallFlushDeviceDomain` (`0x00D0`): invokes hypervisor `flush device domain` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E190`) or `vmmcall` (AMD SVM -> `hvax64+0x2946C0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D0U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputFlushDeviceDomain` (`5` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `ntoskrnl!HvlDmaFlushDeviceDomain`, `ntoskrnl!HvlDmaDeleteDeviceDomain`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D0`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushDeviceDomain` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputFlushDeviceDomain`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D0U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D0U);
CbNt::Native::HvInputFlushDeviceDomain inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallFlushDeviceDomainVaList`

**Kind:** `Hypercall` | **Code:** `0x00D1` | **RVA:** `0x27E2B0`

Ring -1 Hyper-V hypercall `HvCallFlushDeviceDomainVaList` (`0x00D1`): invokes hypervisor `flush device domain va list` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E2B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2947E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D1U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputFlushDeviceDomainVaList` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlpDmaSlowFlushDeviceDomainVaList`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D1`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputFlushDeviceDomainVaList` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=8B`, struct `HvInputFlushDeviceDomainVaList`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D1U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D1U);
CbNt::Native::HvInputFlushDeviceDomainVaList inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAcquireSparseGpaPageHostAccess`

**Kind:** `Hypercall` | **Code:** `0x00D2` | **RVA:** `0x28D5B0`

Ring -1 Hyper-V hypercall `HvCallAcquireSparseGpaPageHostAccess` (`0x00D2`): invokes hypervisor `acquire sparse gpa page host access` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D5B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A12D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D2U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputAcquireSparseGpaPageHostAccess` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (2 across corpus):** `winhvr!WinHvAcquireSparseGpaPageHostAccess`, `ntoskrnl!HvlDmaMapDeviceSparsePages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D2`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAcquireSparseGpaPageHostAccess` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputAcquireSparseGpaPageHostAccess`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D2U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D2U);
CbNt::Native::HvInputAcquireSparseGpaPageHostAccess inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReleaseSparseGpaPageHostAccess`

**Kind:** `Hypercall` | **Code:** `0x00D3` | **RVA:** `0x28FA20`

Ring -1 Hyper-V hypercall `HvCallReleaseSparseGpaPageHostAccess` (`0x00D3`): invokes hypervisor `release sparse gpa page host access` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FA20`) or `vmmcall` (AMD SVM -> `hvax64+0x2A34E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D3U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputReleaseSparseGpaPageHostAccess` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (2 across corpus):** `winhvr!WinHvReleaseSparseGpaPageHostAccess`, `ntoskrnl!HvlDmaUnmapDeviceSparsePages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D3`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReleaseSparseGpaPageHostAccess` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputReleaseSparseGpaPageHostAccess`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D3U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D3U);
CbNt::Native::HvInputReleaseSparseGpaPageHostAccess inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCheckSparseGpaPageVtlAccess`

**Kind:** `Hypercall` | **Code:** `0x00D4` | **RVA:** `0x28D720`

Ring -1 Hyper-V hypercall `HvCallCheckSparseGpaPageVtlAccess` (`0x00D4`): invokes hypervisor `check sparse gpa page vtl access` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D720`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1440`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D4U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `8B`, dispatch flags `0x1`; Input payload struct `HvInputCheckSparseGpaPageVtlAccess` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvCheckSparseGpaPageVtlAccess`, `ntoskrnl!HvlDmaMapDeviceLogicalRange`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D4`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCheckSparseGpaPageVtlAccess` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputCheckSparseGpaPageVtlAccess`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=8B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D4U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D4U);
CbNt::Native::HvInputCheckSparseGpaPageVtlAccess inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAcquireSparseSpaPageHostAccess`

**Kind:** `Hypercall` | **Code:** `0x00D7` | **RVA:** `0x28D5E0`

Ring -1 Hyper-V hypercall `HvCallAcquireSparseSpaPageHostAccess` (`0x00D7`): invokes hypervisor `acquire sparse spa page host access` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D5E0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1300`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D7U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputAcquireSparseSpaPageHostAccess` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (1 across corpus):** `winhvr!WinHvAcquireSparseSpaPageHostAccess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D7`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAcquireSparseSpaPageHostAccess` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputAcquireSparseSpaPageHostAccess`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D7U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D7U);
CbNt::Native::HvInputAcquireSparseSpaPageHostAccess inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReleaseSparseSpaPageHostAccess`

**Kind:** `Hypercall` | **Code:** `0x00D8` | **RVA:** `0x28FA50`

Ring -1 Hyper-V hypercall `HvCallReleaseSparseSpaPageHostAccess` (`0x00D8`): invokes hypervisor `release sparse spa page host access` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FA50`) or `vmmcall` (AMD SVM -> `hvax64+0x2A3510`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D8U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputReleaseSparseSpaPageHostAccess` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (1 across corpus):** `winhvr!WinHvReleaseSparseSpaPageHostAccess`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D8`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReleaseSparseSpaPageHostAccess` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputReleaseSparseSpaPageHostAccess`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D8U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D8U);
CbNt::Native::HvInputReleaseSparseSpaPageHostAccess inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAcceptGpaPages`

**Kind:** `Hypercall` | **Code:** `0x00D9` | **RVA:** `0x28D2D0`

Ring -1 Hyper-V hypercall `HvCallAcceptGpaPages` (`0x00D9`): invokes hypervisor `accept gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D2D0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A0FF0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00D9U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputAcceptGpaPages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvAcceptGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00D9`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAcceptGpaPages` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputAcceptGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00D9U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00D9U);
CbNt::Native::HvInputAcceptGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnacceptGpaPages`

**Kind:** `Hypercall` | **Code:** `0x00DA` | **RVA:** `0x290240`

Ring -1 Hyper-V hypercall `HvCallUnacceptGpaPages` (`0x00DA`): invokes hypervisor `unaccept gpa pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x290240`) or `vmmcall` (AMD SVM -> `hvax64+0x2A3D30`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00DAU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUnacceptGpaPages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUnacceptGpaPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00DA`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnacceptGpaPages` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputUnacceptGpaPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00DAU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00DAU);
CbNt::Native::HvInputUnacceptGpaPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallModifySparseGpaPageHostVisibility`

**Kind:** `Hypercall` | **Code:** `0x00DB` | **RVA:** `0x28EC60`

Ring -1 Hyper-V hypercall `HvCallModifySparseGpaPageHostVisibility` (`0x00DB`): invokes hypervisor `modify sparse gpa page host visibility` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28EC60`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2720`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00DBU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputModifySparseGpaPageHostVisibility` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvModifySparseGpaPageHostVisibility`, `ntoskrnl!HvlChangeIsolatedMemoryVisibility`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00DB`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputModifySparseGpaPageHostVisibility` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputModifySparseGpaPageHostVisibility`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00DBU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00DBU);
CbNt::Native::HvInputModifySparseGpaPageHostVisibility inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallLockSparseGpaPageMapping`

**Kind:** `Hypercall` | **Code:** `0x00DC` | **RVA:** `0x28E2C0`

Ring -1 Hyper-V hypercall `HvCallLockSparseGpaPageMapping` (`0x00DC`): invokes hypervisor `lock sparse gpa page mapping` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E2C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1D80`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00DCU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `16B`, dispatch flags `0x1`; Input payload struct `HvInputLockSparseGpaPageMapping` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlLockSparseGpaPageMapping`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00DC`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputLockSparseGpaPageMapping` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputLockSparseGpaPageMapping`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=16B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00DCU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00DCU);
CbNt::Native::HvInputLockSparseGpaPageMapping inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnlockSparseGpaPageMapping`

**Kind:** `Hypercall` | **Code:** `0x00DD` | **RVA:** `0x2905B0`

Ring -1 Hyper-V hypercall `HvCallUnlockSparseGpaPageMapping` (`0x00DD`): invokes hypervisor `unlock sparse gpa page mapping` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2905B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A40A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00DDU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `16B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUnlockSparseGpaPageMapping` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlUnlockSparseGpaPageMapping`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00DD`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnlockSparseGpaPageMapping` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=16B`, struct `HvInputUnlockSparseGpaPageMapping`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00DDU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00DDU);
CbNt::Native::HvInputUnlockSparseGpaPageMapping inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRequestProcessorHalt`

**Kind:** `Hypercall` | **Code:** `0x00DE` | **RVA:** `0x299950`

Ring -1 Hyper-V hypercall `HvCallRequestProcessorHalt` (`0x00DE`): invokes hypervisor `request processor halt` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x299950`) or `vmmcall` (AMD SVM -> `hvax64+0x2ABC20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00DEU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputRequestProcessorHalt` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlRequestProcessorHalt`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00DE`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRequestProcessorHalt` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputRequestProcessorHalt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00DEU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00DEU);
CbNt::Native::HvInputRequestProcessorHalt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetInterceptData`

**Kind:** `Hypercall` | **Code:** `0x00DF` | **RVA:** `0x2955B0`

Ring -1 Hyper-V hypercall `HvCallGetInterceptData` (`0x00DF`): invokes hypervisor `get intercept data` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2955B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8400`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00DFU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `1B`, dispatch flags `0x1`; Input payload struct `HvInputGetInterceptData` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlGetInterceptData`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00DF`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetInterceptData` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputGetInterceptData`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=1B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00DFU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00DFU);
CbNt::Native::HvInputGetInterceptData inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallQueryDeviceInterruptTarget`

**Kind:** `Hypercall` | **Code:** `0x00E0` | **RVA:** `0x27EA10`

Ring -1 Hyper-V hypercall `HvCallQueryDeviceInterruptTarget` (`0x00E0`): invokes hypervisor `query device interrupt target` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27EA10`) or `vmmcall` (AMD SVM -> `hvax64+0x294F60`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E0U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `304B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputQueryDeviceInterruptTarget` (`1` field(s)); Output payload struct `HvOutputQueryDeviceInterruptTarget` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvQueryDeviceInterruptTarget`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E0`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputQueryDeviceInterruptTarget` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputQueryDeviceInterruptTarget`). |
| 2 | `outputPayload` | `HvOutputQueryDeviceInterruptTarget` | `out` | `304/304B` | Output payload buffer (`fixed=304B`, `repElem=0B`, struct `HvOutputQueryDeviceInterruptTarget`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E0U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E0U);
CbNt::Native::HvInputQueryDeviceInterruptTarget inBuf{};
CbNt::Native::HvOutputQueryDeviceInterruptTarget outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapVpStatePage`

**Kind:** `Hypercall` | **Code:** `0x00E1` | **RVA:** `0x296360`

Ring -1 Hyper-V hypercall `HvCallMapVpStatePage` (`0x00E1`): invokes hypervisor `map vp state page` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x296360`) or `vmmcall` (AMD SVM -> `hvax64+0x2A8DC0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E1U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputMapVpStatePage` (`6` field(s)); Output payload struct `HvOutputMapVpStatePage` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvMapVpStatePage`, `ntoskrnl!HvlCreatePasidSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E1`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMapVpStatePage` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputMapVpStatePage`). |
| 2 | `outputPayload` | `HvOutputMapVpStatePage` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputMapVpStatePage`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E1U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E1U);
CbNt::Native::HvInputMapVpStatePage inBuf{};
CbNt::Native::HvOutputMapVpStatePage outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapVpStatePage`

**Kind:** `Hypercall` | **Code:** `0x00E2` | **RVA:** `0x296A60`

Ring -1 Hyper-V hypercall `HvCallUnmapVpStatePage` (`0x00E2`): invokes hypervisor `unmap vp state page` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x296A60`) or `vmmcall` (AMD SVM -> `hvax64+0x2A9080`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E2U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnmapVpStatePage` (`5` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvUnmapVpStatePage`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E2`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnmapVpStatePage` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputUnmapVpStatePage`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E2U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E2U);
CbNt::Native::HvInputUnmapVpStatePage inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetVpState`

**Kind:** `Hypercall` | **Code:** `0x00E3` | **RVA:** `0x288510`

Ring -1 Hyper-V hypercall `HvCallGetVpState` (`0x00E3`): invokes hypervisor `get vp state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x288510`) or `vmmcall` (AMD SVM -> `hvax64+0x29CF40`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E3U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `200B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputGetVpState` (`1` field(s)); Output payload struct `HvOutputGetVpState` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvGetVpState`, `ntoskrnl!HvlAttachPasidSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E3`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetVpState` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputGetVpState`). |
| 2 | `outputPayload` | `HvOutputGetVpState` | `out` | `200/200B` | Output payload buffer (`fixed=200B`, `repElem=0B`, struct `HvOutputGetVpState`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E3U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E3U);
CbNt::Native::HvInputGetVpState inBuf{};
CbNt::Native::HvOutputGetVpState outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetVpState`

**Kind:** `Hypercall` | **Code:** `0x00E4` | **RVA:** `0x288E60`

Ring -1 Hyper-V hypercall `HvCallSetVpState` (`0x00E4`): invokes hypervisor `set vp state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x288E60`) or `vmmcall` (AMD SVM -> `hvax64+0x29D870`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E4U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputSetVpState` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvSetVpState`, `ntoskrnl!HvlDetachPasidSpace`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E4`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetVpState` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputSetVpState`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E4U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E4U);
CbNt::Native::HvInputSetVpState inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetVpSetFromMda`

**Kind:** `Hypercall` | **Code:** `0x00E5` | **RVA:** `0x291490`

Ring -1 Hyper-V hypercall `HvCallGetVpSetFromMda` (`0x00E5`): invokes hypervisor `get vp set from mda` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x291490`) or `vmmcall` (AMD SVM -> `hvax64+0x2A4F00`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E5U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `272B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputGetVpSetFromMda` (`6` field(s)); Output payload struct `HvOutputGetVpSetFromMda` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `WinHvPlatform!WHvApi::Hypercall::GetVpSetFromMda`, `ntoskrnl!HvlEnablePasid`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E5`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetVpSetFromMda` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetVpSetFromMda`). |
| 2 | `outputPayload` | `HvOutputGetVpSetFromMda` | `out` | `272/272B` | Output payload buffer (`fixed=272B`, `repElem=0B`, struct `HvOutputGetVpSetFromMda`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E5U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E5U);
CbNt::Native::HvInputGetVpSetFromMda inBuf{};
CbNt::Native::HvOutputGetVpSetFromMda outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCreateIptBuffers`

**Kind:** `Hypercall` | **Code:** `0x00E7` | **RVA:** `0x28B500`

Ring -1 Hyper-V hypercall `HvCallCreateIptBuffers` (`0x00E7`): invokes hypervisor `create ipt buffers` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28B500`) or `vmmcall` (AMD SVM -> `hvax64+0x29F980`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E7U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCreateIptBuffers` (`1` field(s)); Output payload struct `HvOutputCreateIptBuffers` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (2 across corpus):** `winhvr!WinHvCreateIptBuffers`, `ntoskrnl!HvlFlushPasid`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E7`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCreateIptBuffers` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputCreateIptBuffers`). |
| 2 | `outputPayload` | `HvOutputCreateIptBuffers` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputCreateIptBuffers`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E7U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E7U);
CbNt::Native::HvInputCreateIptBuffers inBuf{};
CbNt::Native::HvOutputCreateIptBuffers outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDeleteIptBuffers`

**Kind:** `Hypercall` | **Code:** `0x00E8` | **RVA:** `0x28B520`

Ring -1 Hyper-V hypercall `HvCallDeleteIptBuffers` (`0x00E8`): invokes hypervisor `delete ipt buffers` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28B520`) or `vmmcall` (AMD SVM -> `hvax64+0x29F980`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E8U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDeleteIptBuffers` (`1` field(s)); Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Callers (2 across corpus):** `winhvr!WinHvDeleteIptBuffers`, `ntoskrnl!HvlCreatePrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E8`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDeleteIptBuffers` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputDeleteIptBuffers`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E8U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E8U);
CbNt::Native::HvInputDeleteIptBuffers inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallControlHypervisorIptTrace`

**Kind:** `Hypercall` | **Code:** `0x00E9` | **RVA:** `0x28B390`

Ring -1 Hyper-V hypercall `HvCallControlHypervisorIptTrace` (`0x00E9`): invokes hypervisor `control hypervisor ipt trace` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28B390`) or `vmmcall` (AMD SVM -> `hvax64+0x29F810`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00E9U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `2080B`, rep input elem `0B`, fixed output `4096B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputControlHypervisorIptTrace` (`1` field(s)); Output payload struct `HvOutputControlHypervisorIptTrace` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvControlHypervisorIptTrace`, `ntoskrnl!HvlDeletePrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00E9`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputControlHypervisorIptTrace` | `in` | `2080/2080B` | Input payload (`fixed=2080B`, `repElem=0B`, struct `HvInputControlHypervisorIptTrace`). |
| 2 | `outputPayload` | `HvOutputControlHypervisorIptTrace` | `out` | `4096/4096B` | Output payload buffer (`fixed=4096B`, `repElem=0B`, struct `HvOutputControlHypervisorIptTrace`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00E9U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00E9U);
CbNt::Native::HvInputControlHypervisorIptTrace inBuf{};
CbNt::Native::HvOutputControlHypervisorIptTrace outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReserveDeviceInterrupt`

**Kind:** `Hypercall` | **Code:** `0x00EA` | **RVA:** `0x27EC90`

Ring -1 Hyper-V hypercall `HvCallReserveDeviceInterrupt` (`0x00EA`): invokes hypervisor `reserve device interrupt` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27EC90`) or `vmmcall` (AMD SVM -> `hvax64+0x2951E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00EAU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `56B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputReserveDeviceInterrupt` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvReserveDeviceInterruptRemote`, `ntoskrnl!HvlAttachPrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00EA`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReserveDeviceInterrupt` | `in` | `56/56B` | Input payload (`fixed=56B`, `repElem=0B`, struct `HvInputReserveDeviceInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00EAU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00EAU);
CbNt::Native::HvInputReserveDeviceInterrupt inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPersistDevice`

**Kind:** `Hypercall` | **Code:** `0x00EB` | **RVA:** `0x27E7A0`

Ring -1 Hyper-V hypercall `HvCallPersistDevice` (`0x00EB`): invokes hypervisor `persist device` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E7A0`) or `vmmcall` (AMD SVM -> `hvax64+0x294CF0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00EBU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `40B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputPersistDevice` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvpPersistDevice`, `ntoskrnl!HvlDetachPrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00EB`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPersistDevice` | `in` | `40/40B` | Input payload (`fixed=40B`, `repElem=0B`, struct `HvInputPersistDevice`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00EBU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00EBU);
CbNt::Native::HvInputPersistDevice inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnpersistDevice`

**Kind:** `Hypercall` | **Code:** `0x00EC` | **RVA:** `0x27F170`

Ring -1 Hyper-V hypercall `HvCallUnpersistDevice` (`0x00EC`): invokes hypervisor `unpersist device` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27F170`) or `vmmcall` (AMD SVM -> `hvax64+0x2956C0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00ECU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnpersistDevice` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvpUnpersistDevice`, `ntoskrnl!HvlClearPrqStalled`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00EC`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnpersistDevice` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputUnpersistDevice`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00ECU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00ECU);
CbNt::Native::HvInputUnpersistDevice inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPersistDeviceInterrupt`

**Kind:** `Hypercall` | **Code:** `0x00ED` | **RVA:** `0x27E8D0`

Ring -1 Hyper-V hypercall `HvCallPersistDeviceInterrupt` (`0x00ED`): invokes hypervisor `persist device interrupt` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27E8D0`) or `vmmcall` (AMD SVM -> `hvax64+0x294E20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00EDU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `48B`, rep input elem `0B`, fixed output `8B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputPersistDeviceInterrupt` (`1` field(s)); Output payload struct `HvOutputPersistDeviceInterrupt` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (2 across corpus):** `winhvr!WinHvpPersistDeviceInterrupt`, `ntoskrnl!HvlpFastAcknowledgePageRequest`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00ED`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPersistDeviceInterrupt` | `in` | `48/48B` | Input payload (`fixed=48B`, `repElem=0B`, struct `HvInputPersistDeviceInterrupt`). |
| 2 | `outputPayload` | `HvOutputPersistDeviceInterrupt` | `out` | `8/8B` | Output payload buffer (`fixed=8B`, `repElem=0B`, struct `HvOutputPersistDeviceInterrupt`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00EDU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00EDU);
CbNt::Native::HvInputPersistDeviceInterrupt inBuf{};
CbNt::Native::HvOutputPersistDeviceInterrupt outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUpdatePerformanceStateCountersForLp`

**Kind:** `Hypercall` | **Code:** `0x00EE` | **RVA:** `0x293DA0`

Ring -1 Hyper-V hypercall `HvCallUpdatePerformanceStateCountersForLp` (`0x00EE`): invokes hypervisor `update performance state counters for lp` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293DA0`) or `vmmcall` (AMD SVM -> `hvax64+0x23FDB0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00EEU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUpdatePerformanceStateCountersForLp` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `ntoskrnl!HvlUpdatePerformanceStateCountersForLp`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00EE`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUpdatePerformanceStateCountersForLp` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputUpdatePerformanceStateCountersForLp`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_LP_INDEX`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00EEU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00EEU);
CbNt::Native::HvInputUpdatePerformanceStateCountersForLp inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallImportIsolatedPages`

**Kind:** `Hypercall` | **Code:** `0x00EF` | **RVA:** `0x299A50`

Ring -1 Hyper-V hypercall `HvCallImportIsolatedPages` (`0x00EF`): invokes hypervisor `import isolated pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x299A50`) or `vmmcall` (AMD SVM -> `hvax64+0x2ABD20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00EFU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputImportIsolatedPages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvImportIsolatedPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00EF`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputImportIsolatedPages` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=8B`, struct `HvInputImportIsolatedPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00EFU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00EFU);
CbNt::Native::HvInputImportIsolatedPages inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallCompleteIsolatedImport`

**Kind:** `Hypercall` | **Code:** `0x00F1` | **RVA:** `0x283110`

Ring -1 Hyper-V hypercall `HvCallCompleteIsolatedImport` (`0x00F1`): invokes hypervisor `complete isolated import` handler (provenance: `securekernel_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x283110`) or `vmmcall` (AMD SVM -> `hvax64+0x298DA0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F1U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `3344B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputCompleteIsolatedImport` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `securekernel!ShvlCompleteIsolatedImport`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F1`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputCompleteIsolatedImport` | `in` | `3344/3344B` | Input payload (`fixed=3344B`, `repElem=0B`, struct `HvInputCompleteIsolatedImport`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F1U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F1U);
CbNt::Native::HvInputCompleteIsolatedImport inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallIssueSnpPspGuestRequest`

**Kind:** `Hypercall` | **Code:** `0x00F2` | **RVA:** `0x299B90`

Ring -1 Hyper-V hypercall `HvCallIssueSnpPspGuestRequest` (`0x00F2`): invokes hypervisor `issue snp psp guest request` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x299B90`) or `vmmcall` (AMD SVM -> `hvax64+0x2ABE10`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F2U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputIssueSnpPspGuestRequest` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvIssueSnpPspGuestRequest`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F2`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputIssueSnpPspGuestRequest` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputIssueSnpPspGuestRequest`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F2U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F2U);
CbNt::Native::HvInputIssueSnpPspGuestRequest inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSignalEventWithSchedulerAssist`

**Kind:** `Hypercall` | **Code:** `0x00F3` | **RVA:** `0x2926B0`

Ring -1 Hyper-V hypercall `HvCallSignalEventWithSchedulerAssist` (`0x00F3`): invokes hypervisor `signal event with scheduler assist` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2926B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6060`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F3U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `16B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSignalEventWithSchedulerAssist` (`1` field(s)); Output payload struct `HvOutputSignalEventWithSchedulerAssist` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvSignalEventWithSchedulerAssist`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F3`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSignalEventWithSchedulerAssist` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputSignalEventWithSchedulerAssist`). |
| 2 | `outputPayload` | `HvOutputSignalEventWithSchedulerAssist` | `out` | `16/16B` | Output payload buffer (`fixed=16B`, `repElem=0B`, struct `HvOutputSignalEventWithSchedulerAssist`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F3U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F3U);
CbNt::Native::HvInputSignalEventWithSchedulerAssist inBuf{};
CbNt::Native::HvOutputSignalEventWithSchedulerAssist outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetVpCpuidValues`

**Kind:** `Hypercall` | **Code:** `0x00F4` | **RVA:** `0x277C70`

Ring -1 Hyper-V hypercall `HvCallGetVpCpuidValues` (`0x00F4`): invokes hypervisor `get vp cpuid values` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x277C70`) or `vmmcall` (AMD SVM -> `hvax64+0x28EF80`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F4U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `24B`, fixed output `0B`, rep output elem `16B`, dispatch flags `0x1`; Input payload struct `HvInputGetVpCpuidValues` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetVpCpuidValues`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F4`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetVpCpuidValues` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=24B`, struct `HvInputGetVpCpuidValues`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=16B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F4U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F4U);
CbNt::Native::HvInputGetVpCpuidValues inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSlot_0x00F5`

**Kind:** `Hypercall` | **Code:** `0x00F5` | **RVA:** `0x28F900`

Unpublished active Ring -1 Hyper-V hypercall slot `0x00F5` dispatched by both `hvix64.exe` (Intel VMX, RVA `0x28F900`) and `hvax64.exe` (AMD SVM, RVA `0x2A33C0`) with identical dispatch-table geometry; no first-party TLFS name or kernel caller symbol exists in Build 26340.

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28F900`) or `vmmcall` (AMD SVM -> `hvax64+0x2A33C0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F5U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `8B`, fixed output `0B`, rep output elem `8B`, dispatch flags `0x1`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F5`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `const void*` | `in` | `8/4B` | Input payload (`fixed=0B`, `repElem=8B`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=8B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F5U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F5U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetHwWatchdogConfig`

**Kind:** `Hypercall` | **Code:** `0x00F6` | **RVA:** `0x298F60`

Ring -1 Hyper-V hypercall `HvCallSetHwWatchdogConfig` (`0x00F6`): invokes hypervisor `set hw watchdog config` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x298F60`) or `vmmcall` (AMD SVM -> `hvax64+0x2AB2A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F6U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `1B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputSetHwWatchdogConfig` (`1` field(s)); Straight-line execution (~6 decompiled lines, zero internal branches).
- **Callers (1 across corpus):** `winhvr!WinHvSetHwWatchdogConfig`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F6`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetHwWatchdogConfig` | `in` | `1/1B` | Input payload (`fixed=1B`, `repElem=0B`, struct `HvInputSetHwWatchdogConfig`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F6U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F6U);
CbNt::Native::HvInputSetHwWatchdogConfig inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRemovePhysicalMemory`

**Kind:** `Hypercall` | **Code:** `0x00F7` | **RVA:** `0x28FA80`

Ring -1 Hyper-V hypercall `HvCallRemovePhysicalMemory` (`0x00F7`): invokes hypervisor `remove physical memory` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28FA80`) or `vmmcall` (AMD SVM -> `hvax64+0x2A3540`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F7U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputRemovePhysicalMemory` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvRemovePhysicalMemory`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F7`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRemovePhysicalMemory` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputRemovePhysicalMemory`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F7U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F7U);
CbNt::Native::HvInputRemovePhysicalMemory inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallLogHypervisorSystemConfig`

**Kind:** `Hypercall` | **Code:** `0x00F8` | **RVA:** `0x298F10`

Ring -1 Hyper-V hypercall `HvCallLogHypervisorSystemConfig` (`0x00F8`): invokes hypervisor `log hypervisor system config` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x298F10`) or `vmmcall` (AMD SVM -> `hvax64+0x2AB250`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00F8U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvLogHypervisorSystemConfig`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00F8`, fast-mode bit, and repeat count/start index. |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00F8U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00F8U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSubsumeInitializedMemory`

**Kind:** `Hypercall` | **Code:** `0x00FB` | **RVA:** `0x294ED0`

Ring -1 Hyper-V hypercall `HvCallSubsumeInitializedMemory` (`0x00FB`): invokes hypervisor `subsume initialized memory` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294ED0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7D20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00FBU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputSubsumeInitializedMemory` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpSubsumeInitializedMemory`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00FB`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSubsumeInitializedMemory` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=8B`, struct `HvInputSubsumeInitializedMemory`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00FBU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00FBU);
CbNt::Native::HvInputSubsumeInitializedMemory inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSubsumeVp`

**Kind:** `Hypercall` | **Code:** `0x00FC` | **RVA:** `0x289720`

Ring -1 Hyper-V hypercall `HvCallSubsumeVp` (`0x00FC`): invokes hypervisor `subsume vp` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x289720`) or `vmmcall` (AMD SVM -> `hvax64+0x29E130`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00FCU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSubsumeVp` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpSubsumeVp`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00FC`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSubsumeVp` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputSubsumeVp`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00FCU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00FCU);
CbNt::Native::HvInputSubsumeVp inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDestroySubsumedContext`

**Kind:** `Hypercall` | **Code:** `0x00FD` | **RVA:** `0x294910`

Ring -1 Hyper-V hypercall `HvCallDestroySubsumedContext` (`0x00FD`): invokes hypervisor `destroy subsumed context` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294910`) or `vmmcall` (AMD SVM -> `hvax64+0x2A77A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00FDU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvpDestroySubsumedContext`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00FD`, fast-mode bit, and repeat count/start index. |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00FDU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00FDU);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSlot_0x00FF`

**Kind:** `Hypercall` | **Code:** `0x00FF` | **RVA:** `0x2947F0`

Unpublished active Ring -1 Hyper-V hypercall slot `0x00FF` dispatched by both `hvix64.exe` (Intel VMX, RVA `0x2947F0`) and `hvax64.exe` (AMD SVM, RVA `0x2A7690`) with identical dispatch-table geometry; no first-party TLFS name or kernel caller symbol exists in Build 26340.

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2947F0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7690`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x00FFU, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputSlot_0x00FF` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x00FF`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSlot_0x00FF` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=8B`, struct `HvInputSlot_0x00FF`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x00FFU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x00FFU);
CbNt::Native::HvInputSlot_0x00FF inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetDeviceCapabilities`

**Kind:** `Hypercall` | **Code:** `0x0100` | **RVA:** `0x27ED90`

Ring -1 Hyper-V hypercall `HvCallSetDeviceCapabilities` (`0x0100`): invokes hypervisor `set device capabilities` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27ED90`) or `vmmcall` (AMD SVM -> `hvax64+0x2952E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0100U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetDeviceCapabilities` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlSetDeviceCapabilities`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0100`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetDeviceCapabilities` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputSetDeviceCapabilities`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0100U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0100U);
CbNt::Native::HvInputSetDeviceCapabilities inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetPartitionPropertyEx`

**Kind:** `Hypercall` | **Code:** `0x0101` | **RVA:** `0x283790`

Ring -1 Hyper-V hypercall `HvCallGetPartitionPropertyEx` (`0x0101`): invokes hypervisor `get partition property ex` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x283790`) or `vmmcall` (AMD SVM -> `hvax64+0x299420`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0101U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `4072B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputGetPartitionPropertyEx` (`1` field(s)); Output payload struct `HvOutputGetPartitionPropertyEx` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (3 across corpus):** `winhvr!WinHvGetPartitionPropertyEx`, `ntoskrnl!HvlGetRootVpSharedPages`, `ntoskrnl!HvlDmaGetHybridPassthroughReservedRegions`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0101`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetPartitionPropertyEx` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputGetPartitionPropertyEx`). |
| 2 | `outputPayload` | `HvOutputGetPartitionPropertyEx` | `out` | `4072/4072B` | Output payload buffer (`fixed=4072B`, `repElem=0B`, struct `HvOutputGetPartitionPropertyEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0101U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0101U);
CbNt::Native::HvInputGetPartitionPropertyEx inBuf{};
CbNt::Native::HvOutputGetPartitionPropertyEx outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallGetGpaRangesAccessState`

**Kind:** `Hypercall` | **Code:** `0x0102` | **RVA:** `0x28E080`

Ring -1 Hyper-V hypercall `HvCallGetGpaRangesAccessState` (`0x0102`): invokes hypervisor `get gpa ranges access state` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E080`) or `vmmcall` (AMD SVM -> `hvax64+0x2A1B40`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0102U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `1B`, dispatch flags `0x1`; Input payload struct `HvInputGetGpaRangesAccessState` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvGetGpaRangesAccessState`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0102`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputGetGpaRangesAccessState` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputGetGpaRangesAccessState`). |
| 2 | `outputPayload` | `void*` | `out` | `8/4B` | Output payload buffer (`fixed=0B`, `repElem=1B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0102U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0102U);
CbNt::Native::HvInputGetGpaRangesAccessState inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallRestoreTime`

**Kind:** `Hypercall` | **Code:** `0x0103` | **RVA:** `0x283D50`

Ring -1 Hyper-V hypercall `HvCallRestoreTime` (`0x0103`): invokes hypervisor `restore time` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x283D50`) or `vmmcall` (AMD SVM -> `hvax64+0x299950`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0103U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputRestoreTime` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlRestoreTime`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0103`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputRestoreTime` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputRestoreTime`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0103U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0103U);
CbNt::Native::HvInputRestoreTime inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallQueryAssociatedProcessors`

**Kind:** `Hypercall` | **Code:** `0x0104` | **RVA:** `0x293C60`

Ring -1 Hyper-V hypercall `HvCallQueryAssociatedProcessors` (`0x0104`): invokes hypervisor `query associated processors` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x293C60`) or `vmmcall` (AMD SVM -> `hvax64+0x2A6C70`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0104U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `0B`, fixed output `272B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputQueryAssociatedProcessors` (`1` field(s)); Output payload struct `HvOutputQueryAssociatedProcessors` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlQueryAssociatedProcessors`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0104`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputQueryAssociatedProcessors` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=0B`, struct `HvInputQueryAssociatedProcessors`). |
| 2 | `outputPayload` | `HvOutputQueryAssociatedProcessors` | `out` | `272/272B` | Output payload buffer (`fixed=272B`, `repElem=0B`, struct `HvOutputQueryAssociatedProcessors`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0104U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0104U);
CbNt::Native::HvInputQueryAssociatedProcessors inBuf{};
CbNt::Native::HvOutputQueryAssociatedProcessors outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallQueryPartitionReservedPages`

**Kind:** `Hypercall` | **Code:** `0x0105` | **RVA:** `0x294D30`

Ring -1 Hyper-V hypercall `HvCallQueryPartitionReservedPages` (`0x0105`): invokes hypervisor `query partition reserved pages` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x294D30`) or `vmmcall` (AMD SVM -> `hvax64+0x2A7BB0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0105U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `4096B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputQueryPartitionReservedPages` (`1` field(s)); Output payload struct `HvOutputQueryPartitionReservedPages` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `winhvr!WinHvQueryPartitionReservedPages`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0105`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputQueryPartitionReservedPages` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputQueryPartitionReservedPages`). |
| 2 | `outputPayload` | `HvOutputQueryPartitionReservedPages` | `out` | `4096/4096B` | Output payload buffer (`fixed=4096B`, `repElem=0B`, struct `HvOutputQueryPartitionReservedPages`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0105U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0105U);
CbNt::Native::HvInputQueryPartitionReservedPages inBuf{};
CbNt::Native::HvOutputQueryPartitionReservedPages outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMemoryMappedIoRead`

**Kind:** `Hypercall` | **Code:** `0x0106` | **RVA:** `0x28EAD0`

Ring -1 Hyper-V hypercall `HvCallMemoryMappedIoRead` (`0x0106`): invokes hypervisor `memory mapped io read` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28EAD0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2590`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0106U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `64B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputMemoryMappedIoRead` (`3` field(s)); Output payload struct `HvOutputMemoryMappedIoRead` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0106`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMemoryMappedIoRead` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputMemoryMappedIoRead`). |
| 2 | `outputPayload` | `HvOutputMemoryMappedIoRead` | `out` | `64/64B` | Output payload buffer (`fixed=64B`, `repElem=0B`, struct `HvOutputMemoryMappedIoRead`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_SUCCESS`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0106U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0106U);
CbNt::Native::HvInputMemoryMappedIoRead inBuf{};
CbNt::Native::HvOutputMemoryMappedIoRead outBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMemoryMappedIoWrite`

**Kind:** `Hypercall` | **Code:** `0x0107` | **RVA:** `0x28EB60`

Ring -1 Hyper-V hypercall `HvCallMemoryMappedIoWrite` (`0x0107`): invokes hypervisor `memory mapped io write` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28EB60`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2620`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0107U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `80B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputMemoryMappedIoWrite` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0107`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputMemoryMappedIoWrite` | `in` | `80/80B` | Input payload (`fixed=80B`, `repElem=0B`, struct `HvInputMemoryMappedIoWrite`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_HYPERCALL_CODE`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_SUCCESS`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0107U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0107U);
CbNt::Native::HvInputMemoryMappedIoWrite inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallMapDmaRanges`

**Kind:** `Hypercall` | **Code:** `0x0108` | **RVA:** `0x28E5A0`

Ring -1 Hyper-V hypercall `HvCallMapDmaRanges` (`0x0108`): invokes hypervisor `map dma ranges` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28E5A0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A2060`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0108U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `16B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlMapDmaRanges`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0108`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `const void*` | `in` | `8/4B` | Input payload (`fixed=0B`, `repElem=16B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0108U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0108U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnmapDmaRanges`

**Kind:** `Hypercall` | **Code:** `0x0109` | **RVA:** `0x2907B0`

Ring -1 Hyper-V hypercall `HvCallUnmapDmaRanges` (`0x0109`): invokes hypervisor `unmap dma ranges` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x2907B0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A42A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0109U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input elem `16B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlUnmapDmaRanges`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0109`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `const void*` | `in` | `8/4B` | Input payload (`fixed=0B`, `repElem=16B`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0109U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0109U);
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetPartitionPropertyEx`

**Kind:** `Hypercall` | **Code:** `0x010A` | **RVA:** `0x284120`

Ring -1 Hyper-V hypercall `HvCallSetPartitionPropertyEx` (`0x010A`): invokes hypervisor `set partition property ex` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x284120`) or `vmmcall` (AMD SVM -> `hvax64+0x299D20`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x010AU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputSetPartitionPropertyEx` (`4` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x010A`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetPartitionPropertyEx` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputSetPartitionPropertyEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x010AU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x010AU);
CbNt::Native::HvInputSetPartitionPropertyEx inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallAttachPrQueue`

**Kind:** `Hypercall` | **Code:** `0x010B` | **RVA:** `0x27D620`

Ring -1 Hyper-V hypercall `HvCallAttachPrQueue` (`0x010B`): invokes hypervisor `attach pr queue` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27D620`) or `vmmcall` (AMD SVM -> `hvax64+0x293B50`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x010BU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputAttachPrQueue` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlAttachPrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x010B`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputAttachPrQueue` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputAttachPrQueue`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x010BU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x010BU);
CbNt::Native::HvInputAttachPrQueue inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDetachPrQueue`

**Kind:** `Hypercall` | **Code:** `0x010C` | **RVA:** `0x27DE10`

Ring -1 Hyper-V hypercall `HvCallDetachPrQueue` (`0x010C`): invokes hypervisor `detach pr queue` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27DE10`) or `vmmcall` (AMD SVM -> `hvax64+0x294340`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x010CU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDetachPrQueue` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDetachPrQueue`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x010C`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDetachPrQueue` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDetachPrQueue`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x010CU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x010CU);
CbNt::Native::HvInputDetachPrQueue inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallReserveDeviceDomainAttachment`

**Kind:** `Hypercall` | **Code:** `0x010D` | **RVA:** `0x27EB40`

Ring -1 Hyper-V hypercall `HvCallReserveDeviceDomainAttachment` (`0x010D`): invokes hypervisor `reserve device domain attachment` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27EB40`) or `vmmcall` (AMD SVM -> `hvax64+0x295090`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x010DU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `32B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputReserveDeviceDomainAttachment` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaReserveDeviceDomainAttachment`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x010D`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputReserveDeviceDomainAttachment` | `in` | `32/32B` | Input payload (`fixed=32B`, `repElem=0B`, struct `HvInputReserveDeviceDomainAttachment`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x010DU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x010DU);
CbNt::Native::HvInputReserveDeviceDomainAttachment inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnreserveDeviceDomainAttachment`

**Kind:** `Hypercall` | **Code:** `0x010E` | **RVA:** `0x27F240`

Ring -1 Hyper-V hypercall `HvCallUnreserveDeviceDomainAttachment` (`0x010E`): invokes hypervisor `unreserve device domain attachment` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27F240`) or `vmmcall` (AMD SVM -> `hvax64+0x295790`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x010EU, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputUnreserveDeviceDomainAttachment` (`1` field(s)); Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlDmaUnreserveDeviceDomainAttachment`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x010E`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnreserveDeviceDomainAttachment` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputUnreserveDeviceDomainAttachment`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x010EU, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x010EU);
CbNt::Native::HvInputUnreserveDeviceDomainAttachment inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallDisableHypEx`

**Kind:** `Hypercall` | **Code:** `0x010F` | **RVA:** `0x27FAC0`

Ring -1 Hyper-V hypercall `HvCallDisableHypEx` (`0x010F`): invokes hypervisor `disable hyp ex` handler (provenance: `microsoft_tlfs`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x27FAC0`) or `vmmcall` (AMD SVM -> `hvax64+0x295F50`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x010FU, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputDisableHypEx` (`2` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x010F`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputDisableHypEx` | `in` | `16/16B` | Input payload (`fixed=16B`, `repElem=0B`, struct `HvInputDisableHypEx`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x010FU, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x010FU);
CbNt::Native::HvInputDisableHypEx inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallPinGpaPageRanges`

**Kind:** `Hypercall` | **Code:** `0x0112` | **RVA:** `0x28D6C0`

Ring -1 Hyper-V hypercall `HvCallPinGpaPageRanges` (`0x0112`): invokes hypervisor `pin gpa page ranges` handler (provenance: `vid_dispatch_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D6C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A13E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0112U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputPinGpaPageRanges` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `vid!VidExtHypercallHandlerPinGpaPageRanges`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0112`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputPinGpaPageRanges` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=8B`, struct `HvInputPinGpaPageRanges`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0112U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0112U);
CbNt::Native::HvInputPinGpaPageRanges inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallUnpinGpaPageRanges`

**Kind:** `Hypercall` | **Code:** `0x0113` | **RVA:** `0x28D6C0`

Ring -1 Hyper-V hypercall `HvCallUnpinGpaPageRanges` (`0x0113`): invokes hypervisor `unpin gpa page ranges` handler (provenance: `vid_dispatch_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28D6C0`) or `vmmcall` (AMD SVM -> `hvax64+0x2A13E0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0113U, ...)` (repeat (`RepCount` elements); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input elem `8B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x1`; Input payload struct `HvInputUnpinGpaPageRanges` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `vid!VidExtHypercallHandlerUnpinGpaPageRanges`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0113`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputUnpinGpaPageRanges` | `in` | `8/8B` | Input payload (`fixed=8B`, `repElem=8B`, struct `HvInputUnpinGpaPageRanges`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_OPERATION_DENIED`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0113U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0113U);
CbNt::Native::HvInputUnpinGpaPageRanges inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallWakeVirtualProcessors`

**Kind:** `Hypercall` | **Code:** `0x0114` | **RVA:** `0x289A90`

Ring -1 Hyper-V hypercall `HvCallWakeVirtualProcessors` (`0x0114`): invokes hypervisor `wake virtual processors` handler (provenance: `ntoskrnl_caller_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x289A90`) or `vmmcall` (AMD SVM -> `hvax64+0x29E4A0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0114U, ...)` (simple (single operation); supports fast register-based calling (`RCX` control, `RDX`/`R8`/`XMM0..5` payload)).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x2`; Input payload struct `HvInputWakeVirtualProcessors` (`3` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`; Validates nullable/required pointer parameter(s) before body execution.
- **Callers (1 across corpus):** `ntoskrnl!HvlWakeVirtualProcessors`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0114`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputWakeVirtualProcessors` | `in` | `24/24B` | Input payload (`fixed=24B`, `repElem=0B`, struct `HvInputWakeVirtualProcessors`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0114U, true, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0114U);
CbNt::Native::HvInputWakeVirtualProcessors inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvCallSetCpuGroupAffinity`

**Kind:** `Hypercall` | **Code:** `0x0115` | **RVA:** `0x28C000`

Ring -1 Hyper-V hypercall `HvCallSetCpuGroupAffinity` (`0x0115`): invokes hypervisor `set cpu group affinity` handler (provenance: `winhvr_pdb`; 0 Intel/AMD ABI diffs across `hvix64.exe` and `hvax64.exe`).

- **Boundary Transition:** Transitions from Ring 0/VTL0/VTL1 into Ring -1 via `vmcall` (Intel VMX -> `hvix64+0x28C000`) or `vmmcall` (AMD SVM -> `hvax64+0x2A02D0`) through the hypercall code page with `RCX = HvCallInputControl::Make(0x0115U, ...)` (simple (single operation); memory-GPA calling (`RDX` input GPA, `R8` output GPA, 8-byte aligned)).
- **Internal Behavior / Modes:** Fixed input `280B`, rep input elem `0B`, fixed output `0B`, rep output elem `0B`, dispatch flags `0x0`; Input payload struct `HvInputSetCpuGroupAffinity` (`1` field(s)); Reads hypervisor per-LP processor state via `GS:[0x30]`.
- **Callers (1 across corpus):** `winhvr!WinHvSetCpuGroupAffinity`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | 64-bit hypercall input control in `RCX` encoding call code `0x0115`, fast-mode bit, and repeat count/start index. |
| 1 | `inputPayload` | `HvInputSetCpuGroupAffinity` | `in` | `280/280B` | Input payload (`fixed=280B`, `repElem=0B`, struct `HvInputSetCpuGroupAffinity`). |

- **Returns:** `HvCallResultValue` in `RAX` (`result.status()` = `HvStatusCode`; `0x0000` = `HV_STATUS_SUCCESS`; decode with `CbNt::Native::HvStatusToString`).
- **Possible Error / Status Codes:** `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_FEATURE_UNAVAILABLE`, `HV_STATUS_INVALID_PARAMETER`, `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0115U, false, 0U, 0U);
const auto* desc = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByCode(0x0115U);
CbNt::Native::HvInputSetCpuGroupAffinity inBuf{};
// Execute via Ring-0 hypercall page with RCX=ctl.raw, RDX=input, R8=output.
```

### `hypercall!HvExtCallUnimplemented`

**Kind:** `ExtendedHypercall` | **Code:** `0x8000`

Extended Hyper-V partition hypercall `HvExtCallUnimplemented` (`0x8000`) handled by `vid.sys` (`vid!VidExtHypercallHandlerUnimplemented`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8000` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input `0B`, fixed output `0B`, rep output `0B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8000`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8000U, false, 0U, 0U);
```

### `hypercall!HvExtCallQueryCapabilities`

**Kind:** `ExtendedHypercall` | **Code:** `0x8001`

Extended Hyper-V partition hypercall `HvExtCallQueryCapabilities` (`0x8001`) handled by `vid.sys` (`vid!VidExtHypercallHandlerQueryCapabilities`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8001` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input `0B`, fixed output `8B`, rep output `0B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8001`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8001U, false, 0U, 0U);
```

### `hypercall!HvExtCallGetBootZeroedMemory`

**Kind:** `ExtendedHypercall` | **Code:** `0x8002`

Extended Hyper-V partition hypercall `HvExtCallGetBootZeroedMemory` (`0x8002`) handled by `vid.sys` (`vid!VidExtHypercallHandlerGetBootZeroedMemory`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8002` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `0B`, rep input `0B`, fixed output `4088B`, rep output `0B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8002`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8002U, false, 0U, 0U);
```

### `hypercall!HvExtCallMemoryHeatHintSync`

**Kind:** `ExtendedHypercall` | **Code:** `0x8003`

Extended Hyper-V partition hypercall `HvExtCallMemoryHeatHintSync` (`0x8003`) handled by `vid.sys` (`vid!VidExtHypercallHandlerMemoryHeatHintSync`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8003` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input `8B`, fixed output `0B`, rep output `0B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8003`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8003U, false, 0U, 0U);
```

### `hypercall!HvExtCallEpfSetup`

**Kind:** `ExtendedHypercall` | **Code:** `0x8004`

Extended Hyper-V partition hypercall `HvExtCallEpfSetup` (`0x8004`) handled by `vid.sys` (`vid!VidExtHypercallHandlerEpfSetup`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8004` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `24B`, rep input `0B`, fixed output `8B`, rep output `0B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8004`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8004U, false, 0U, 0U);
```

### `hypercall!HvExtCallSchedulerAssistSetup`

**Kind:** `ExtendedHypercall` | **Code:** `0x8005`

Extended Hyper-V partition hypercall `HvExtCallSchedulerAssistSetup` (`0x8005`) handled by `vid.sys` (`vid!VidExtHypercallHandlerSchedulerAssistSetup`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8005` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `16B`, rep input `0B`, fixed output `0B`, rep output `0B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8005`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8005U, false, 0U, 0U);
```

### `hypercall!HvExtCallMemoryHeatHintAsync`

**Kind:** `ExtendedHypercall` | **Code:** `0x8006`

Extended Hyper-V partition hypercall `HvExtCallMemoryHeatHintAsync` (`0x8006`) handled by `vid.sys` (`vid!VidExtHypercallHandlerMemoryHeatHintAsync`).

- **Boundary Transition:** Dispatched through `vid.sys!VidExtHypercallExtendedDispatchTable` via extended hypercall call code `0x8006` (`hvcall` >= `0x8000`).
- **Internal Behavior / Modes:** Fixed input `8B`, rep input `8B`, fixed output `0B`, rep output `8B`..

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputControl` | `HvCallInputControl` | `in` | `8/8B` | Extended hypercall control code `0x8006`. |

- **Returns:** `HvCallResultValue` (`HvStatusCode` in low 16 bits).
- **Possible Error / Status Codes:** `HV_STATUS_SUCCESS`, `HV_STATUS_INVALID_HYPERCALL_INPUT`, `HV_STATUS_ACCESS_DENIED`, `HV_STATUS_INVALID_PARAMETER`
```cpp
constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x8006U, false, 0U, 0U);
```
