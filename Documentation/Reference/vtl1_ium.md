# CBNT VTL1 IUM Trustlet & SKCI Exports Reference (`NtIum.h`)

All `91 / 91` PDB-verified exports across `iumdll.dll` (`25`), `iumbase.dll` (`37`), `iumcrypt.dll` (`10`), and `skci.dll` (`19`).

**Total Documented Entries:** `91` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `iumdll!IumAssignMemoryToSocDomain`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000000` | **Ordinal:** `1` | **RVA:** `0x1120` | **Kernel Handler:** `securekernel!securekernel!IumAssignMemoryToSocDomain`

VTL1 trustlet syscall stub `iumdll!IumAssignMemoryToSocDomain` (SSN `0x08000000`): transitions into `securekernel!securekernel!IumAssignMemoryToSocDomain` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000000` -> `securekernel!securekernel!IumAssignMemoryToSocDomain`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumAssignMemoryToSocDomain
```

### `iumdll!IumAwaitSmc`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000001` | **Ordinal:** `2` | **RVA:** `0x1130` | **Kernel Handler:** `securekernel!securekernel!IumAwaitSmc`

VTL1 trustlet syscall stub `iumdll!IumAwaitSmc` (SSN `0x08000001`): transitions into `securekernel!securekernel!IumAwaitSmc` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000001` -> `securekernel!securekernel!IumAwaitSmc`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumAwaitSmc
```

### `iumdll!IumCreateSecureDevice`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000002` | **Ordinal:** `3` | **RVA:** `0x1140` | **Kernel Handler:** `securekernel!securekernel!IumCreateSecureDevice`

VTL1 trustlet syscall stub `iumdll!IumCreateSecureDevice` (SSN `0x08000002`): transitions into `securekernel!securekernel!IumCreateSecureDevice` (`0xABBD0`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000002` -> `securekernel!securekernel!IumCreateSecureDevice`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCreateSecureDevice
```

### `iumdll!IumCreateSecureSection`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000003` | **Ordinal:** `4` | **RVA:** `0x1150` | **Kernel Handler:** `securekernel!securekernel!IumCreateSecureSection`

VTL1 trustlet syscall stub `iumdll!IumCreateSecureSection` (SSN `0x08000003`): transitions into `securekernel!securekernel!IumCreateSecureSection` (`0x468A4`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000003` -> `securekernel!securekernel!IumCreateSecureSection`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCreateSecureSection
```

### `iumdll!IumCreateSecureSectionSpecifyPages`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000004` | **Ordinal:** `5` | **RVA:** `0x1160` | **Kernel Handler:** `securekernel!securekernel!IumCreateSecureSectionSpecifyPages`

VTL1 trustlet syscall stub `iumdll!IumCreateSecureSectionSpecifyPages` (SSN `0x08000004`): transitions into `securekernel!securekernel!IumCreateSecureSectionSpecifyPages` (`0x46CF0`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000004` -> `securekernel!securekernel!IumCreateSecureSectionSpecifyPages`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCreateSecureSectionSpecifyPages
```

### `iumdll!IumCrypto`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000005` | **Ordinal:** `6` | **RVA:** `0x1170` | **Kernel Handler:** `securekernel!securekernel!IumCrypto`

VTL1 trustlet syscall stub `iumdll!IumCrypto` (SSN `0x08000005`): transitions into `securekernel!securekernel!IumCrypto` (`0xB9AE4`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000005` -> `securekernel!securekernel!IumCrypto`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumCrypto
```

### `iumdll!IumDmaMapMemory`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000006` | **Ordinal:** `7` | **RVA:** `0x1180` | **Kernel Handler:** `securekernel!securekernel!IumDmaMapMemory`

VTL1 trustlet syscall stub `iumdll!IumDmaMapMemory` (SSN `0x08000006`): transitions into `securekernel!securekernel!IumDmaMapMemory` (`0x7DE84`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000006` -> `securekernel!securekernel!IumDmaMapMemory`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumDmaMapMemory
```

### `iumdll!IumEmitSmc`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000007` | **Ordinal:** `8` | **RVA:** `0x1190` | **Kernel Handler:** `securekernel!securekernel!IumEmitSmc`

VTL1 trustlet syscall stub `iumdll!IumEmitSmc` (SSN `0x08000007`): transitions into `securekernel!securekernel!IumEmitSmc` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000007` -> `securekernel!securekernel!IumEmitSmc`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumEmitSmc
```

### `iumdll!IumFlushSecureSectionBuffers`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000008` | **Ordinal:** `10` | **RVA:** `0x11A0` | **Kernel Handler:** `securekernel!securekernel!IumFlushSecureSectionBuffers`

VTL1 trustlet syscall stub `iumdll!IumFlushSecureSectionBuffers` (SSN `0x08000008`): transitions into `securekernel!securekernel!IumFlushSecureSectionBuffers` (`0x474C8`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000008` -> `securekernel!securekernel!IumFlushSecureSectionBuffers`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumFlushSecureSectionBuffers
```

### `iumdll!IumGetDmaEnabler`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000009` | **Ordinal:** `11` | **RVA:** `0x11B0` | **Kernel Handler:** `securekernel!securekernel!IumGetDmaEnabler`

VTL1 trustlet syscall stub `iumdll!IumGetDmaEnabler` (SSN `0x08000009`): transitions into `securekernel!securekernel!IumGetDmaEnabler` (`0x7E32C`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000009` -> `securekernel!securekernel!IumGetDmaEnabler`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumGetDmaEnabler
```

### `iumdll!IumGetExposedSecureSection`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000A` | **Ordinal:** `12` | **RVA:** `0x11C0` | **Kernel Handler:** `securekernel!securekernel!IumGetExposedSecureSection`

VTL1 trustlet syscall stub `iumdll!IumGetExposedSecureSection` (SSN `0x0800000A`): transitions into `securekernel!securekernel!IumGetExposedSecureSection` (`0x47584`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000A` -> `securekernel!securekernel!IumGetExposedSecureSection`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumGetExposedSecureSection
```

### `iumdll!IumGetIdk`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000B` | **Ordinal:** `13` | **RVA:** `0x11D0` | **Kernel Handler:** `securekernel!securekernel!IumGetIdk`

VTL1 trustlet syscall stub `iumdll!IumGetIdk` (SSN `0x0800000B`): transitions into `securekernel!securekernel!IumGetIdk` (`0xB9BC8`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000B` -> `securekernel!securekernel!IumGetIdk`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumGetIdk
```

### `iumdll!IumMapSecureIo`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000C` | **Ordinal:** `14` | **RVA:** `0x11E0` | **Kernel Handler:** `securekernel!securekernel!IumMapSecureIo`

VTL1 trustlet syscall stub `iumdll!IumMapSecureIo` (SSN `0x0800000C`): transitions into `securekernel!securekernel!IumMapSecureIo` (`0x7A518`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000C` -> `securekernel!securekernel!IumMapSecureIo`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumMapSecureIo
```

### `iumdll!IumOpenCurrentExtension`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000D` | **Ordinal:** `15` | **RVA:** `0x11F0` | **Kernel Handler:** `securekernel!securekernel!IumOpenCurrentExtension`

VTL1 trustlet syscall stub `iumdll!IumOpenCurrentExtension` (SSN `0x0800000D`): transitions into `securekernel!securekernel!IumOpenCurrentExtension` (`0x7D768`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000D` -> `securekernel!securekernel!IumOpenCurrentExtension`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumOpenCurrentExtension
```

### `iumdll!IumOpenSecureSection`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000E` | **Ordinal:** `16` | **RVA:** `0x1200` | **Kernel Handler:** `securekernel!securekernel!IumOpenSecureSection`

VTL1 trustlet syscall stub `iumdll!IumOpenSecureSection` (SSN `0x0800000E`): transitions into `securekernel!securekernel!IumOpenSecureSection` (`0x47678`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000E` -> `securekernel!securekernel!IumOpenSecureSection`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumOpenSecureSection
```

### `iumdll!IumPostMailbox`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x0800000F` | **Ordinal:** `17` | **RVA:** `0x1210` | **Kernel Handler:** `securekernel!securekernel!IumPostMailbox`

VTL1 trustlet syscall stub `iumdll!IumPostMailbox` (SSN `0x0800000F`): transitions into `securekernel!securekernel!IumPostMailbox` (`0xA8CC0`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x0800000F` -> `securekernel!securekernel!IumPostMailbox`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumPostMailbox
```

### `iumdll!IumProtectSecureIo`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000010` | **Ordinal:** `18` | **RVA:** `0x1220` | **Kernel Handler:** `securekernel!securekernel!IumProtectSecureIo`

VTL1 trustlet syscall stub `iumdll!IumProtectSecureIo` (SSN `0x08000010`): transitions into `securekernel!securekernel!IumProtectSecureIo` (`0x7A6B4`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000010` -> `securekernel!securekernel!IumProtectSecureIo`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumProtectSecureIo
```

### `iumdll!IumQuerySecureDeviceInformation`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000011` | **Ordinal:** `19` | **RVA:** `0x1230` | **Kernel Handler:** `securekernel!securekernel!IumQuerySecureDeviceInformation`

VTL1 trustlet syscall stub `iumdll!IumQuerySecureDeviceInformation` (SSN `0x08000011`): transitions into `securekernel!securekernel!IumQuerySecureDeviceInformation` (`0xABD14`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000011` -> `securekernel!securekernel!IumQuerySecureDeviceInformation`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumQuerySecureDeviceInformation
```

### `iumdll!IumSecureStorageGet`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000012` | **Ordinal:** `20` | **RVA:** `0x1240` | **Kernel Handler:** `securekernel!securekernel!IumSecureStorageGet`

VTL1 trustlet syscall stub `iumdll!IumSecureStorageGet` (SSN `0x08000012`): transitions into `securekernel!securekernel!IumSecureStorageGet` (`0xB3394`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000012` -> `securekernel!securekernel!IumSecureStorageGet`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSecureStorageGet
```

### `iumdll!IumSecureStoragePut`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000013` | **Ordinal:** `21` | **RVA:** `0x1250` | **Kernel Handler:** `securekernel!securekernel!IumSecureStoragePut`

VTL1 trustlet syscall stub `iumdll!IumSecureStoragePut` (SSN `0x08000013`): transitions into `securekernel!securekernel!IumSecureStoragePut` (`0xB34BC`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000013` -> `securekernel!securekernel!IumSecureStoragePut`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSecureStoragePut
```

### `iumdll!IumSetDmaTargetProperties`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000014` | **Ordinal:** `22` | **RVA:** `0x1260` | **Kernel Handler:** `securekernel!securekernel!IumSetDmaTargetProperties`

VTL1 trustlet syscall stub `iumdll!IumSetDmaTargetProperties` (SSN `0x08000014`): transitions into `securekernel!securekernel!IumSetDmaTargetProperties` (`0xAB038`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000014` -> `securekernel!securekernel!IumSetDmaTargetProperties`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSetDmaTargetProperties
```

### `iumdll!IumSetPolicyExtension`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000015` | **Ordinal:** `23` | **RVA:** `0x1270` | **Kernel Handler:** `securekernel!securekernel!IumSetPolicyExtension`

VTL1 trustlet syscall stub `iumdll!IumSetPolicyExtension` (SSN `0x08000015`): transitions into `securekernel!securekernel!IumSetPolicyExtension` (`0xA8E5C`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000015` -> `securekernel!securekernel!IumSetPolicyExtension`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumSetPolicyExtension
```

### `iumdll!IumUnmapSecureIo`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000016` | **Ordinal:** `24` | **RVA:** `0x1280` | **Kernel Handler:** `securekernel!securekernel!IumUnmapSecureIo`

VTL1 trustlet syscall stub `iumdll!IumUnmapSecureIo` (SSN `0x08000016`): transitions into `securekernel!securekernel!IumUnmapSecureIo` (`0x7AA94`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000016` -> `securekernel!securekernel!IumUnmapSecureIo`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumUnmapSecureIo
```

### `iumdll!IumUpdateSecureDeviceState`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000017` | **Ordinal:** `25` | **RVA:** `0x1290` | **Kernel Handler:** `securekernel!securekernel!IumUpdateSecureDeviceState`

VTL1 trustlet syscall stub `iumdll!IumUpdateSecureDeviceState` (SSN `0x08000017`): transitions into `securekernel!securekernel!IumUpdateSecureDeviceState` (`0xABB48`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000017` -> `securekernel!securekernel!IumUpdateSecureDeviceState`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumUpdateSecureDeviceState
```

### `iumdll!IumEnclaveUsesAttestedKeys`

**Kind:** `Vtl1TrustletSyscall` | **SSN:** `0x08000018` | **Ordinal:** `9` | **RVA:** `0x12A0` | **Kernel Handler:** `securekernel!securekernel!IumEnclaveUsesAttestedKeys`

VTL1 trustlet syscall stub `iumdll!IumEnclaveUsesAttestedKeys` (SSN `0x08000018`): transitions into `securekernel!securekernel!IumEnclaveUsesAttestedKeys` (`0xAC758`, PDB-verified).

- **Boundary Transition:** Issues `syscall` inside a VTL1 isolated user-mode trustlet with SSN `0x08000018` -> `securekernel!securekernel!IumEnclaveUsesAttestedKeys`.

- **Returns:** `NTSTATUS` (VTL1 syscall status).
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumdllExports; // symbol: IumEnclaveUsesAttestedKeys
```

### `iumbase!AssignMemoryToSocDomain`

**Kind:** `Vtl1Export` | **Ordinal:** `1` | **RVA:** `0x12C0`

VTL1 trustlet base runtime export `iumbase!AssignMemoryToSocDomain` (PDB-verified, arity `7`), delegates to `iumdll!IumAssignMemoryToSocDomain`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: AssignMemoryToSocDomain
```

### `iumbase!AwaitSmc`

**Kind:** `Vtl1Export` | **Ordinal:** `2` | **RVA:** `0x1340`

VTL1 trustlet base runtime export `iumbase!AwaitSmc` (PDB-verified, arity `0`), delegates to `iumdll!IumAwaitSmc`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: AwaitSmc
```

### `iumbase!CreateSecureDevice`

**Kind:** `Vtl1Export` | **Ordinal:** `3` | **RVA:** `0x1380`

VTL1 trustlet base runtime export `iumbase!CreateSecureDevice` (PDB-verified, arity `1`), delegates to `iumdll!IumCreateSecureDevice`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: CreateSecureDevice
```

### `iumbase!CreateSecureSection`

**Kind:** `Vtl1Export` | **Ordinal:** `4` | **RVA:** `0x13D0`

VTL1 trustlet base runtime export `iumbase!CreateSecureSection` (PDB-verified, arity `5`), delegates to `iumdll!IumCreateSecureSection`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: CreateSecureSection
```

### `iumbase!CreateSecureSectionSpecifyPages`

**Kind:** `Vtl1Export` | **Ordinal:** `5` | **RVA:** `0x1430`

VTL1 trustlet base runtime export `iumbase!CreateSecureSectionSpecifyPages` (PDB-verified, arity `6`), delegates to `iumdll!IumCreateSecureSectionSpecifyPages`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: CreateSecureSectionSpecifyPages
```

### `iumbase!DecryptData`

**Kind:** `Vtl1Export` | **Ordinal:** `6` | **RVA:** `0x14A0`

VTL1 trustlet base runtime export `iumbase!DecryptData` (PDB-verified, arity `6`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: DecryptData
```

### `iumbase!DecryptISKBoundData`

**Kind:** `Vtl1Export` | **Ordinal:** `7` | **RVA:** `0x1570`

VTL1 trustlet base runtime export `iumbase!DecryptISKBoundData` (PDB-verified, arity `5`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: DecryptISKBoundData
```

### `iumbase!DmaMapMemory`

**Kind:** `Vtl1Export` | **Ordinal:** `8` | **RVA:** `0x1620`

VTL1 trustlet base runtime export `iumbase!DmaMapMemory` (PDB-verified, arity `7`), delegates to `iumdll!IumDmaMapMemory`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: DmaMapMemory
```

### `iumbase!EmitSmc`

**Kind:** `Vtl1Export` | **Ordinal:** `9` | **RVA:** `0x16D0`

VTL1 trustlet base runtime export `iumbase!EmitSmc` (PDB-verified, arity `0`), delegates to `iumdll!IumEmitSmc`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: EmitSmc
```

### `iumbase!EncryptData`

**Kind:** `Vtl1Export` | **Ordinal:** `10` | **RVA:** `0x1710`

VTL1 trustlet base runtime export `iumbase!EncryptData` (PDB-verified, arity `8`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: EncryptData
```

### `iumbase!FlushSecureSectionBuffers`

**Kind:** `Vtl1Export` | **Ordinal:** `11` | **RVA:** `0x17E0`

VTL1 trustlet base runtime export `iumbase!FlushSecureSectionBuffers` (PDB-verified, arity `0`), delegates to `iumdll!IumFlushSecureSectionBuffers`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: FlushSecureSectionBuffers
```

### `iumbase!GetDmaEnabler`

**Kind:** `Vtl1Export` | **Ordinal:** `12` | **RVA:** `0x1820`

VTL1 trustlet base runtime export `iumbase!GetDmaEnabler` (PDB-verified, arity `2`), delegates to `iumdll!IumGetDmaEnabler`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetDmaEnabler
```

### `iumbase!GetExposedSecureSection`

**Kind:** `Vtl1Export` | **Ordinal:** `13` | **RVA:** `0x1890`

VTL1 trustlet base runtime export `iumbase!GetExposedSecureSection` (PDB-verified, arity `1`), delegates to `iumdll!IumGetExposedSecureSection`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetExposedSecureSection
```

### `iumbase!GetFipsModeFromIumKernelState`

**Kind:** `Vtl1Export` | **Ordinal:** `14` | **RVA:** `0x18E0`

VTL1 trustlet base runtime export `iumbase!GetFipsModeFromIumKernelState` (PDB-verified, arity `1`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetFipsModeFromIumKernelState
```

### `iumbase!GetSecureIdentityKey`

**Kind:** `Vtl1Export` | **Ordinal:** `15` | **RVA:** `0x1980`

VTL1 trustlet base runtime export `iumbase!GetSecureIdentityKey` (PDB-verified, arity `2`), delegates to `iumdll!IumGetIdk`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSecureIdentityKey
```

### `iumbase!GetSecureIdentitySigningKey`

**Kind:** `Vtl1Export` | **Ordinal:** `16` | **RVA:** `0x1A00`

VTL1 trustlet base runtime export `iumbase!GetSecureIdentitySigningKey` (PDB-verified, arity `2`), delegates to `iumdll!IumGetIdk`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSecureIdentitySigningKey
```

### `iumbase!GetSeedFromIumKernelState`

**Kind:** `Vtl1Export` | **Ordinal:** `17` | **RVA:** `0x1A80`

VTL1 trustlet base runtime export `iumbase!GetSeedFromIumKernelState` (PDB-verified, arity `3`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSeedFromIumKernelState
```

### `iumbase!GetSignedReport`

**Kind:** `Vtl1Export` | **Ordinal:** `18` | **RVA:** `0x1B50`

VTL1 trustlet base runtime export `iumbase!GetSignedReport` (PDB-verified, arity `9`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetSignedReport
```

### `iumbase!GetTaggedData`

**Kind:** `Vtl1Export` | **Ordinal:** `19` | **RVA:** `0x1C50`

VTL1 trustlet base runtime export `iumbase!GetTaggedData` (PDB-verified, arity `1`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetTaggedData
```

### `iumbase!GetTaggedDataSize`

**Kind:** `Vtl1Export` | **Ordinal:** `20` | **RVA:** `0x1C60`

VTL1 trustlet base runtime export `iumbase!GetTaggedDataSize` (PDB-verified, arity `1`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetTaggedDataSize
```

### `iumbase!GetTpmBindingInfo`

**Kind:** `Vtl1Export` | **Ordinal:** `21` | **RVA:** `0x1C70`

VTL1 trustlet base runtime export `iumbase!GetTpmBindingInfo` (PDB-verified, arity `2`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: GetTpmBindingInfo
```

### `iumbase!IsSecureProcess`

**Kind:** `Vtl1Export` | **Ordinal:** `22` | **RVA:** `0x1D20`

VTL1 trustlet base runtime export `iumbase!IsSecureProcess` (PDB-verified, arity `0`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: IsSecureProcess
```

### `iumbase!MapSecureIo`

**Kind:** `Vtl1Export` | **Ordinal:** `23` | **RVA:** `0x1D40`

VTL1 trustlet base runtime export `iumbase!MapSecureIo` (PDB-verified, arity `5`), delegates to `iumdll!IumMapSecureIo`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: MapSecureIo
```

### `iumbase!OpenCurrentExtension`

**Kind:** `Vtl1Export` | **Ordinal:** `24` | **RVA:** `0x1DA0`

VTL1 trustlet base runtime export `iumbase!OpenCurrentExtension` (PDB-verified, arity `0`), delegates to `iumdll!IumOpenCurrentExtension`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: OpenCurrentExtension
```

### `iumbase!OpenSecureSection`

**Kind:** `Vtl1Export` | **Ordinal:** `25` | **RVA:** `0x1DF0`

VTL1 trustlet base runtime export `iumbase!OpenSecureSection` (PDB-verified, arity `1`), delegates to `iumdll!IumOpenSecureSection`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: OpenSecureSection
```

### `iumbase!PostMailbox`

**Kind:** `Vtl1Export` | **Ordinal:** `26` | **RVA:** `0x1E40`

VTL1 trustlet base runtime export `iumbase!PostMailbox` (PDB-verified, arity `0`), delegates to `iumdll!IumPostMailbox`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: PostMailbox
```

### `iumbase!ProtectSecureIo`

**Kind:** `Vtl1Export` | **Ordinal:** `27` | **RVA:** `0x1E90`

VTL1 trustlet base runtime export `iumbase!ProtectSecureIo` (PDB-verified, arity `2`), delegates to `iumdll!IumProtectSecureIo`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: ProtectSecureIo
```

### `iumbase!QuerySecureDeviceInformation`

**Kind:** `Vtl1Export` | **Ordinal:** `28` | **RVA:** `0x1EE0`

VTL1 trustlet base runtime export `iumbase!QuerySecureDeviceInformation` (PDB-verified, arity `3`), delegates to `iumdll!IumQuerySecureDeviceInformation`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: QuerySecureDeviceInformation
```

### `iumbase!SecureProcessUsesAttestedKeys`

**Kind:** `Vtl1Export` | **Ordinal:** `29` | **RVA:** `0x1F40`

VTL1 trustlet base runtime export `iumbase!SecureProcessUsesAttestedKeys` (PDB-verified, arity `0`), delegates to `iumdll!IumEnclaveUsesAttestedKeys`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SecureProcessUsesAttestedKeys
```

### `iumbase!SecureStorageGet`

**Kind:** `Vtl1Export` | **Ordinal:** `30` | **RVA:** `0x1F60`

VTL1 trustlet base runtime export `iumbase!SecureStorageGet` (PDB-verified, arity `0`), delegates to `iumdll!IumSecureStorageGet`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SecureStorageGet
```

### `iumbase!SecureStoragePut`

**Kind:** `Vtl1Export` | **Ordinal:** `31` | **RVA:** `0x1FB0`

VTL1 trustlet base runtime export `iumbase!SecureStoragePut` (PDB-verified, arity `0`), delegates to `iumdll!IumSecureStoragePut`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SecureStoragePut
```

### `iumbase!SetDmaTargetProperties`

**Kind:** `Vtl1Export` | **Ordinal:** `32` | **RVA:** `0x2000`

VTL1 trustlet base runtime export `iumbase!SetDmaTargetProperties` (PDB-verified, arity `2`), delegates to `iumdll!IumSetDmaTargetProperties`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SetDmaTargetProperties
```

### `iumbase!SetPolicyExtension`

**Kind:** `Vtl1Export` | **Ordinal:** `33` | **RVA:** `0x2060`

VTL1 trustlet base runtime export `iumbase!SetPolicyExtension` (PDB-verified, arity `0`), delegates to `iumdll!IumSetPolicyExtension`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: SetPolicyExtension
```

### `iumbase!UnmapSecureIo`

**Kind:** `Vtl1Export` | **Ordinal:** `34` | **RVA:** `0x20A0`

VTL1 trustlet base runtime export `iumbase!UnmapSecureIo` (PDB-verified, arity `0`), delegates to `iumdll!IumUnmapSecureIo`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: UnmapSecureIo
```

### `iumbase!UpdateSecureDeviceState`

**Kind:** `Vtl1Export` | **Ordinal:** `35` | **RVA:** `0x20E0`

VTL1 trustlet base runtime export `iumbase!UpdateSecureDeviceState` (PDB-verified, arity `0`), delegates to `iumdll!IumUpdateSecureDeviceState`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: UpdateSecureDeviceState
```

### `iumbase!VbsVmSysCall`

**Kind:** `Vtl1Export` | **Ordinal:** `36` | **RVA:** `0x2120`

VTL1 trustlet base runtime export `iumbase!VbsVmSysCall` (PDB-verified, arity `5`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: VbsVmSysCall
```

### `iumbase!VerifyEnclaveAttestationReport`

**Kind:** `Vtl1Export` | **Ordinal:** `37` | **RVA:** `0x21C0`

VTL1 trustlet base runtime export `iumbase!VerifyEnclaveAttestationReport` (PDB-verified, arity `3`), delegates to `iumdll!IumCrypto`.


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumbaseExports; // symbol: VerifyEnclaveAttestationReport
```

### `iumcrypt!iumCryptEncodeObject`

**Kind:** `Vtl1Export` | **Ordinal:** `1` | **RVA:** `0x84B0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptencodeobject)

The CryptEncodeObject function encodes a structure of the type indicated by the value of the lpszStructType parameter. The use of CryptEncodeObjectEx is recommended as an API that performs the same function with significant performance improvements. (VTL1 trustlet equivalent of `crypt32!CryptEncodeObject`.)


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
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptExportPublicKeyInfoFromBCryptKeyHandle
```

### `iumcrypt!iumCryptFindOIDInfo`

**Kind:** `Vtl1Export` | **Ordinal:** `4` | **RVA:** `0x8CD0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptfindoidinfo)

The CryptFindOIDInfo function retrieves the first predefined or registered CRYPT_OID_INFO structure that matches a specified key type and key. (VTL1 trustlet equivalent of `crypt32!CryptFindOIDInfo`.)


| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwKeyType` | `std::uint32_t` | `in` | `4/4B` | Specifies the key type to use when finding OID information. This parameter can be one of the following key types. |
| 1 | `pvKey` | `void*` | `in` | `8/4B` | The address of a buffer that contains additional search information. This parameter depends on the value of the dwKeyType parameter. For more information, see the table under dwKeyType . |
| 2 | `dwGroupId` | `std::uint32_t` | `in` | `4/4B` | The group identifier to use when finding OID information. Setting this parameter to zero searches all groups according to the dwKeyType parameter. |

- **Returns:** Returns a pointer to a constant structure of type CRYPT_OID_INFO . The returned pointer must not be freed. When the specified key and group is not found, NULL is returned.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptFindOIDInfo
```

### `iumcrypt!iumCryptMsgClose`

**Kind:** `Vtl1Export` | **Ordinal:** `5` | **RVA:** `0x6B40` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgclose)

The CryptMsgClose function closes a cryptographic message handle. At each call to this function, the reference count on the message is reduced by one. When the reference count reaches zero, the message is fully released. (VTL1 trustlet equivalent of `crypt32!CryptMsgClose`.)


| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of the cryptographic message to be closed. |

- **Returns:** If the function succeeds, the function returns nonzero ( TRUE ). If the function fails, it returns zero ( FALSE ). For extended error information, call GetLastError .
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgClose
```

### `iumcrypt!iumCryptMsgDuplicate`

**Kind:** `Vtl1Export` | **Ordinal:** `6` | **RVA:** `0x6EF0` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsgduplicate)

The CryptMsgDuplicate function duplicates a cryptographic message handle by incrementing its reference count . (VTL1 trustlet equivalent of `crypt32!CryptMsgDuplicate`.)


| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hCryptMsg` | `void*` | `in` | `8/4B` | Handle of the cryptographic message to be duplicated. Duplication is done by incrementing the reference count of the message. A copy of the message is not made. |

- **Returns:** The returned handle is the same as the handle input. A copy of the message is not created. When you have finished using the duplicated message handle, decrease the reference count by calling the CryptMsgClose function.
- **Possible Error / Status Codes:** None observed (`void` / infallible or caller-defined return value).
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kIumcryptExports; // symbol: iumCryptMsgDuplicate
```

### `iumcrypt!iumCryptMsgGetParam`

**Kind:** `Vtl1Export` | **Ordinal:** `7` | **RVA:** `0x6F10` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/wincrypt/nf-wincrypt-cryptmsggetparam)

The CryptMsgGetParam function acquires a message parameter after a cryptographic message has been encoded or decoded. This function is called after the final CryptMsgUpdate call. (VTL1 trustlet equivalent of `crypt32!CryptMsgGetParam`.)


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


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciBuildAttestationReport
```

### `skci!SkciCompareSigningLevels`

**Kind:** `Vtl1Export` | **Ordinal:** `2` | **RVA:** `0x43750`

VTL1 Secure Kernel Code Integrity export `skci!SkciCompareSigningLevels` (PDB symbol `CiCompareSigningLevels`, arity `2`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciCompareSigningLevels
```

### `skci!SkciCreateCodeCatalog`

**Kind:** `Vtl1Export` | **Ordinal:** `3` | **RVA:** `0xE140`

VTL1 Secure Kernel Code Integrity export `skci!SkciCreateCodeCatalog` (PDB symbol `SkciCreateCodeCatalog`, arity `4`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciCreateCodeCatalog
```

### `skci!SkciCreateSecureImage`

**Kind:** `Vtl1Export` | **Ordinal:** `4` | **RVA:** `0xEBE0`

VTL1 Secure Kernel Code Integrity export `skci!SkciCreateSecureImage` (PDB symbol `SkciCreateSecureImage`, arity `6`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciCreateSecureImage
```

### `skci!SkciFinalizeSecureImageHash`

**Kind:** `Vtl1Export` | **Ordinal:** `5` | **RVA:** `0xF290`

VTL1 Secure Kernel Code Integrity export `skci!SkciFinalizeSecureImageHash` (PDB symbol `SkciFinalizeSecureImageHash`, arity `2`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciFinalizeSecureImageHash
```

### `skci!SkciFinishImageValidation`

**Kind:** `Vtl1Export` | **Ordinal:** `6` | **RVA:** `0xF380`

VTL1 Secure Kernel Code Integrity export `skci!SkciFinishImageValidation` (PDB symbol `SkciFinishImageValidation`, arity `10`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciFinishImageValidation
```

### `skci!SkciFreeImageContext`

**Kind:** `Vtl1Export` | **Ordinal:** `7` | **RVA:** `0xF9B0`

VTL1 Secure Kernel Code Integrity export `skci!SkciFreeImageContext` (PDB symbol `SkciFreeImageContext`, arity `1`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciFreeImageContext
```

### `skci!SkciInitialize`

**Kind:** `Vtl1Export` | **Ordinal:** `8` | **RVA:** `0xDD50`

VTL1 Secure Kernel Code Integrity export `skci!SkciInitialize` (PDB symbol `SkciInitialize`, arity `3`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciInitialize
```

### `skci!SkciMatchHotPatch`

**Kind:** `Vtl1Export` | **Ordinal:** `9` | **RVA:** `0xFB00`

VTL1 Secure Kernel Code Integrity export `skci!SkciMatchHotPatch` (PDB symbol `SkciMatchHotPatch`, arity `4`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciMatchHotPatch
```

### `skci!SkciQueryImageAttestationData`

**Kind:** `Vtl1Export` | **Ordinal:** `10` | **RVA:** `0xFB50`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryImageAttestationData` (PDB symbol `SkciQueryImageAttestationData`, arity `5`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryImageAttestationData
```

### `skci!SkciQueryImageAuthorID`

**Kind:** `Vtl1Export` | **Ordinal:** `11` | **RVA:** `0xFCD0`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryImageAuthorID` (PDB symbol `SkciQueryImageAuthorID`, arity `2`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryImageAuthorID
```

### `skci!SkciQueryImageUniqueID`

**Kind:** `Vtl1Export` | **Ordinal:** `12` | **RVA:** `0xFD00`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryImageUniqueID` (PDB symbol `SkciQueryImageUniqueID`, arity `2`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryImageUniqueID
```

### `skci!SkciQueryInformation`

**Kind:** `Vtl1Export` | **Ordinal:** `13` | **RVA:** `0x47B60`

VTL1 Secure Kernel Code Integrity export `skci!SkciQueryInformation` (PDB symbol `SkciQueryInformation`, arity `4`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciQueryInformation
```

### `skci!SkciSetCodeIntegrityPolicy`

**Kind:** `Vtl1Export` | **Ordinal:** `14` | **RVA:** `0x48000`

VTL1 Secure Kernel Code Integrity export `skci!SkciSetCodeIntegrityPolicy` (PDB symbol `SkciSetCodeIntegrityPolicy`, arity `3`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciSetCodeIntegrityPolicy
```

### `skci!SkciTransferVersionResource`

**Kind:** `Vtl1Export` | **Ordinal:** `15` | **RVA:** `0xFE30`

VTL1 Secure Kernel Code Integrity export `skci!SkciTransferVersionResource` (PDB symbol `SkciTransferVersionResource`, arity `7`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciTransferVersionResource
```

### `skci!SkciValidateAmeCertChain`

**Kind:** `Vtl1Export` | **Ordinal:** `16` | **RVA:** `0xE2D0`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateAmeCertChain` (PDB symbol `SkciValidateAmeCertChain`, arity `4`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateAmeCertChain
```

### `skci!SkciValidateCertChain`

**Kind:** `Vtl1Export` | **Ordinal:** `17` | **RVA:** `0xE450`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateCertChain` (PDB symbol `SkciValidateCertChain`, arity `6`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateCertChain
```

### `skci!SkciValidateDynamicCodePages`

**Kind:** `Vtl1Export` | **Ordinal:** `18` | **RVA:** `0x10260`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateDynamicCodePages` (PDB symbol `SkciValidateDynamicCodePages`, arity `4`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateDynamicCodePages
```

### `skci!SkciValidateImageData`

**Kind:** `Vtl1Export` | **Ordinal:** `19` | **RVA:** `0x102B0`

VTL1 Secure Kernel Code Integrity export `skci!SkciValidateImageData` (PDB symbol `SkciValidateImageData`, arity `5`).


- **Returns:** `NTSTATUS / BOOL`.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`
```cpp
// VTL1 trustlet / SKCI catalog reference (`Include/Native/NtIum.h`)
const auto& tbl = CbNt::Native::Ium::kSkciExports; // symbol: SkciValidateImageData
```
