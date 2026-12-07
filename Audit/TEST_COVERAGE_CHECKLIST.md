# CBNT User-Mode Test Coverage Checklist (`18,842 / 18,842` = `100.00%` Accounted)

Every single exported symbol across all **22 user-mode DLLs** (`18,842` total) is tracked below with **zero unexplained omissions** and **zero silent fake green passes**.

## Summary Scorecard

| Checklist Status | Verification Tier | Exports | Notes |
| :---: | :--- | ---: | :--- |
| `[x]` | **RAII Round-Trip Byte/Value Verified** | **394** | Real temp files, pipes, sockets, DIB pixels, `HWND_MESSAGE`, volatile HKCU registry, SHA-256/AES-GCM, LZNT1, COM/HSTRING/RPC, exact output verification & teardown |
| `[x]` | **Child-Process Isolated Exit/Abort/FailFast** | **14** | Executed via `--child-exec=<spec>` subprocess sandbox verifying exact exit code / `0xC0000602` failfast |
| `[x]` | **Enum Upper-Bound Drift Swept** | **22** *(22 enums)* | Live probes above cataloged `NtEnums.h` & Win32 SDK bounds emitting `enum_bound_alerts` |
| `[x]` | **Live Multi-Mode Calibrated (`2-4` vectors)** | **2,700** | Forward Pass 1 + reversed fresh-process Pass 2 (`0` handle leaks, `<15 ms`, `+` **`4,913`** extra mode GTests in `LayerMultiModeTests.cpp`) |
| `[x]` | **Live Single-Mode Calibrated** | **3,858** | Deterministic return & `GetLastError()` / `NTSTATUS` contract verified live |
| `[x]` | **Data / Retired Forwarder / Tombstone Verified** | **336** | `27` data exports + `264` `RetiredForwarder` (`SHUNIMPL.*`) + `45` remaining `win32u` failfast tombstones |
| `[~]` | **Live PE Presence + Dual-Arch ABI Guarded** | **11,540** | Verified live `GetProcAddress` + `FnTraits` / `SdkAbiProofTests` static_asserts; honest `GTEST_SKIP()` with exact per-export reason (`SEH`/`HLEAK`/`PTR`/`NONDET`/side-effect/OS-state) |
| — | **Total Actively Tracked Exports** | **`18,842 / 18,842`** (`100.00%`) | **`6,966`** unique exports live-invoked + **`4,913`** extra multi-mode calls |

## Per-DLL Checklist Breakdown

| DLL | Total | `[x]` Round-Trip | `[x]` Child-Iso | `[x]` Multi-Mode | `[x]` Single-Live | `[x]` Data/Retired | `[~]` PE+ABI Guarded |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `ntdll.dll` | 2,523 | 212 | 3 | 0 | 919 | 9 | 1,380 |
| `win32u.dll` | 1,555 | 17 | 1 | 0 | 573 | 46 | 918 |
| `kernelbase.dll` | 2,037 | 39 | 1 | 590 | 345 | 2 | 1,060 |
| `kernel32.dll` | 1,698 | 9 | 3 | 352 | 291 | 0 | 1,043 |
| `user32.dll` | 1,211 | 11 | 0 | 343 | 223 | 2 | 632 |
| `advapi32.dll` | 854 | 10 | 0 | 148 | 174 | 0 | 522 |
| `sechost.dll` | 246 | 1 | 0 | 48 | 48 | 0 | 149 |
| `bcrypt.dll` | 60 | 9 | 0 | 8 | 8 | 0 | 35 |
| `crypt32.dll` | 307 | 7 | 0 | 31 | 72 | 0 | 197 |
| `ole32.dll` | 557 | 3 | 0 | 31 | 186 | 0 | 337 |
| `ucrtbase.dll` | 2,484 | 14 | 6 | 514 | 339 | 3 | 1,608 |
| `ws2_32.dll` | 196 | 19 | 0 | 17 | 26 | 0 | 134 |
| `rpcrt4.dll` | 557 | 8 | 0 | 6 | 45 | 8 | 490 |
| `combase.dll` | 608 | 7 | 0 | 13 | 141 | 1 | 446 |
| `ncrypt.dll` | 162 | 5 | 0 | 13 | 41 | 0 | 103 |
| `dbghelp.dll` | 268 | 2 | 0 | 13 | 15 | 0 | 238 |
| `gdi32full.dll` | 1,017 | 5 | 0 | 136 | 121 | 0 | 755 |
| `cfgmgr32.dll` | 283 | 3 | 0 | 119 | 50 | 0 | 111 |
| `dnsapi.dll` | 353 | 2 | 0 | 16 | 69 | 1 | 265 |
| `winhttp.dll` | 92 | 4 | 0 | 18 | 23 | 0 | 47 |
| `shlwapi.dll` | 931 | 5 | 0 | 219 | 65 | 124 | 518 |
| `shell32.dll` | 843 | 2 | 0 | 65 | 84 | 140 | 552 |

## Enum Upper-Bound Drift Detection & Probable Enum-Shift Rules

- **17 NT kernel info-class enums** (`NativeInstrumentedRoundTripTests.cpp`): `SystemInformationClass` (`>257`), `ProcessInfoClass` (`>117`), `ThreadInfoClass` (`>60`), `FileInformationClass` (`>84`), `FsInformationClass` (`>16`), `ObjectInformationClass` (`>7`), `TokenInformationClass` (`>59`), `KeyInformationClass` (`>10`), `KeyValueInformationClass` (`>6`), `MemoryInformationClass` (`>14`), `SectionInformationClass` (`>5`), `JobObjectInformationClass` (`>52`), `EventInformationClass` (`>0`), `MutantInformationClass` (`>1`), `SemaphoreInformationClass` (`>0`), `TimerInformationClass` (`>0`), `IoCompletionInformationClass` (`>0`).
- **5 Win32 layer enums** (`LayerInstrumentedRoundTripTests.cpp`): `FILE_INFO_BY_HANDLE_CLASS` (`>27`), `PROCESS_INFORMATION_CLASS` (`>16`), `THREAD_INFORMATION_CLASS` (`>8`), `TOKEN_INFORMATION_CLASS` (`>59`), `COMPUTER_NAME_FORMAT` (`>7`).
- Exported automatically under `"enum_bound_alerts"` in `--export-baseline=<file.json>`. Cross-build status drifts involving info-class / length / parameter errors automatically set `"probable_enum_shift": true`.
- Gate CI or upgrade checks with `python Tools/diff_api_baselines.py base.json target.json --fail-on-enum-alerts`.

Full per-export machine-readable checklist (`18,842` rows with exact mode names and guard reasons): [`Audit/test_coverage_checklist.json.gz`](test_coverage_checklist.json.gz).
