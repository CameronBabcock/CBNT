# CBNT User-Mode Test Coverage Checklist (`18,842 / 18,842` = `100.00%` Strictly Audited)

Every exported symbol across all **22 user-mode DLLs** (`18,842` total) ends in one of ONLY two audited states: **`[x]` End-to-End Functionally Verified** or **`[~]` Strict OS Hard-Barrier** (8-category allowlist, **`0` catch-all skips**).

## Summary Scorecard

| Status | Verification Tier | Exports | Notes |
| :---: | :--- | ---: | :--- |
| `[x]` | **RAII Functional Round-Trip Verified (`Func_*`)** | **6,333** | Real files, pipes, mailslots, loopback TCP/UDP/HTTP, DIB pixels, `HWND_MESSAGE`, volatile HKCU registry, ephemeral CNG/CryptoAPI/X.509/PFX, LZNT1, COM/IStream/IStorage/HSTRING/RPC, DbgHelp/MiniDump, PnP tree, and UCRT suites |
| `[x]` | **Child-Process Isolated (`--child-exec`)** | **333** | Isolated subprocess sandbox verifying exact exit code / signal / COM MTA+STA / WinRT / Shell32 COM / failfast without polluting parent state |
| `[x]` | **Enum Upper-Bound Drift Swept** | **69** *(69 enums)* | Live probes above cataloged `NtEnums.h` & Win32 SDK bounds emitting `enum_bound_alerts` |
| `[x]` | **Live Multi-Mode Calibrated (`2-4` vectors)** | **4,410** | Cross-process 2-pass verified (`11,690` extra layer mode GTests + `7,304` native mode GTests) |
| `[x]` | **Live Single-Mode Calibrated** | **1,263** | Deterministic return & `GetLastError()` / `NTSTATUS` contract verified live |
| **`[x]`** | **Total Live-Invoked End-to-End Exports** | **`12,339`** (`65.49%`) | All live-invoked with verified outcomes across x64 & Win32 |
| **`[~]`** | **Strict 8-Category OS Hard-Barrier (PE + Dual-Arch ABI Verified)** | **`6,503`** (`34.51%`) | **`0` catch-all skips** — every entry has an explicit hard-barrier category below + live `GetProcAddress` + dual-arch compile-time ABI proof |
| — | **Total Audited User-Mode Exports** | **`18,842 / 18,842`** (`100.00%`) | Zero unexplained omissions; zero fake passes |

## Strict 8-Category Hard-Barrier Breakdown (`0` Catch-All Skips)

| Hard-Barrier Category | Exports | Justification |
| :--- | ---: | :--- |
| `data_export` | 27 | PE global data variable (non-executable address presence verified) |
| `retired_forwarder_shunimpl` | 264 | Retired SHUNIMPL.* shell forwarder (pe/sentinel verified) |
| `retired_stub_or_tombstone` | 164 | Retired OS stub or win32u __fastfail tombstone (pe stub + ABI verified) |
| `newer_build_26340_only` | 51 | Export introduced after live test OS build 26100 (ABI + build-gate verified) |
| `privileged_or_system_mutating` | 2,014 | Requires admin/Se* privilege or mutates HKLM/SCM/system-clock/power/kernel state |
| `interactive_desktop_or_modal_ui` | 1,198 | Requires interactive desktop session, modal dialog/UI, DWM, or Win32k UI input |
| `hardware_or_external_driver_required` | 713 | Requires GPU/DXGK/WDDM, printer, smartcard/TPM, PnP driver, or external network/AD peer |
| `internal_testhook_vtable_or_crt_startup` | 2,072 | Undocumented ordinal/internal, MIDL NDR stub marshaler, COM vtable/server hook, or CRT startup/EH/unwind |

## Per-DLL Checklist Breakdown (All 22 User-Mode DLLs)

| DLL | Total | `[x]` RAII Functional | `[x]` Child-Iso | `[x]` Multi-Mode | `[x]` Single/Enum | `[x]` Total Live | `[~]` Hard-Barrier |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `ntdll.dll` | 2,523 | 686 | 11 | 776 | 270 | **1,743** | 780 |
| `win32u.dll` | 1,555 | 210 | 7 | 869 | 113 | **1,199** | 356 |
| `kernelbase.dll` | 2,037 | 529 | 24 | 631 | 163 | **1,347** | 690 |
| `kernel32.dll` | 1,698 | 464 | 27 | 399 | 126 | **1,016** | 682 |
| `user32.dll` | 1,211 | 246 | 0 | 511 | 56 | **813** | 398 |
| `advapi32.dll` | 854 | 212 | 0 | 192 | 54 | **458** | 396 |
| `sechost.dll` | 246 | 52 | 0 | 58 | 12 | **122** | 124 |
| `bcrypt.dll` | 60 | 46 | 0 | 6 | 0 | **52** | 8 |
| `crypt32.dll` | 307 | 189 | 0 | 51 | 12 | **252** | 55 |
| `ole32.dll` | 557 | 87 | 16 | 46 | 135 | **284** | 273 |
| `ucrtbase.dll` | 2,484 | 2,157 | 231 | 0 | 1 | **2,389** | 95 |
| `ws2_32.dll` | 196 | 112 | 0 | 10 | 16 | **138** | 58 |
| `rpcrt4.dll` | 557 | 87 | 0 | 30 | 24 | **141** | 416 |
| `combase.dll` | 608 | 48 | 9 | 55 | 116 | **228** | 380 |
| `ncrypt.dll` | 162 | 107 | 0 | 38 | 0 | **145** | 17 |
| `dbghelp.dll` | 268 | 134 | 0 | 11 | 0 | **145** | 123 |
| `gdi32full.dll` | 1,017 | 277 | 0 | 310 | 34 | **621** | 396 |
| `cfgmgr32.dll` | 283 | 153 | 0 | 62 | 13 | **228** | 55 |
| `dnsapi.dll` | 353 | 56 | 0 | 46 | 33 | **135** | 218 |
| `winhttp.dll` | 92 | 57 | 0 | 10 | 7 | **74** | 18 |
| `shlwapi.dll` | 931 | 326 | 0 | 187 | 21 | **534** | 397 |
| `shell32.dll` | 843 | 98 | 8 | 112 | 57 | **275** | 568 |

## Enum Upper-Bound Drift Detection & Probable Enum-Shift Rules

- **33 NT kernel info-class enums** (`NativeInstrumentedRoundTripTests.cpp`): `SystemInformationClass` (`>257`), `ProcessInfoClass` (`>117`), `ThreadInfoClass` (`>60`), `FileInformationClass` (`>84`), `FsInformationClass` (`>16`), `ObjectInformationClass` (`>7`), `TokenInformationClass` (`>59`), `KeyInformationClass` (`>10`), `KeyValueInformationClass` (`>6`), `MemoryInformationClass` (`>14`), `SectionInformationClass` (`>5`), `JobObjectInformationClass` (`>52`), `EventInformationClass` (`>0`), `MutantInformationClass` (`>1`), `SemaphoreInformationClass` (`>0`), `TimerInformationClass` (`>0`), `IoCompletionInformationClass` (`>0`), `AtomInformationClass` (`>1`), `AlpcPortInformationClass` (`>12`), `AlpcMessageInformationClass` (`>3`), `WorkerFactoryInfoClass` (`>16`), `PortInformationClass` (`>1`), `KeySetInformationClass` (`>7`), `PowerInformationLevel` (`>99`), `WnfStateNameInformation` (`>2`), `DebugObjectInformationClass` (`>2`), `DirectoryNotifyInformationClass` (`>4`), `TimerSetInformationClass` (`>1`), `AclInformationClass` (`>2`), `TransactionInformationClass` (`>5`), `TransactionManagerInformationClass` (`>5`), `ResourceManagerInformationClass` (`>1`), `EnlistmentInformationClass` (`>2`).
- **12 Win32 layer enums** (`LayerInstrumentedRoundTripTests.cpp`): `FILE_INFO_BY_HANDLE_CLASS` (`>27`), `PROCESS_INFORMATION_CLASS` (`>16`), `THREAD_INFORMATION_CLASS` (`>8`), `TOKEN_INFORMATION_CLASS` (`>59`), `COMPUTER_NAME_FORMAT` (`>7`), `PROCESS_MITIGATION_POLICY` (`>16`), `GET_FILEEX_INFO_LEVELS` (`>0`), `SYSNLS_FUNCTION` (`>1`), `FINDEX_INFO_LEVELS` (`>1`), `WELL_KNOWN_SID_TYPE` (`>121`), `LOGICAL_PROCESSOR_RELATIONSHIP` (`>4`), `ACL_INFORMATION_CLASS` (`>2`).
- Exported automatically under `"enum_bound_alerts"` in `--export-baseline=<file.json>`. Gate CI with `python Tools/diff_api_baselines.py base.json target.json --fail-on-enum-alerts`.

Full per-export machine-readable checklist (`18,842` rows with exact mode names and hard-barrier categories): [`Audit/test_coverage_checklist.json.gz`](test_coverage_checklist.json.gz).
