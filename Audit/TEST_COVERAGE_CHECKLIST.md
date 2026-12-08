# CBNT User-Mode Test Coverage Checklist

Every exported symbol across all **22 user-mode DLLs** (`18,842` total) ends in one of ONLY two audited states: **`[x]` End-to-End Functionally Verified** or **`[~]` Strict OS Hard-Barrier** (8-category allowlist, **`0` catch-all skips**).

## Summary Scorecard

| Status | Verification Tier | Exports | Notes |
| :---: | :--- | ---: | :--- |
| `[x]` | **RAII Functional Round-Trip Verified (`Func_*`)** | **4,385** | Real files, pipes, mailslots, loopback TCP/UDP/HTTP, DIB pixels, `HWND_MESSAGE`, volatile HKCU registry, ephemeral CNG/CryptoAPI/X.509/PFX, LZNT1, COM/IStream/IStorage/HSTRING/RPC, DbgHelp/MiniDump, PnP tree, and UCRT suites |
| `[x]` | **Child-Process Isolated (`--child-exec`)** | **61** | Isolated subprocess sandbox verifying exact exit code / signal / COM MTA+STA / WinRT / Shell32 COM / failfast without polluting parent state |
| `[x]` | **Enum Upper-Bound Drift Swept** | **69** *(69 enums)* | Live probes above cataloged `NtEnums.h` & Win32 SDK bounds emitting `enum_bound_alerts` |
| `[x]` | **Live Multi-Mode Calibrated (`2-4` vectors)** | **5,416** | Cross-process 2-pass verified (`11,690` extra layer mode GTests + `7,304` native mode GTests) |
| `[x]` | **Live Single-Mode Calibrated** | **1,482** | Deterministic return & `GetLastError()` / `NTSTATUS` contract verified live |
| **`[x]`** | **Total Live-Invoked End-to-End Exports** | **`11,344`** (`60.21%`) | All live-invoked with verified outcomes across x64 & Win32 |
| **`[~]`** | **Strict 8-Category OS Hard-Barrier (PE + Dual-Arch ABI Verified)** | **`7,498`** (`39.79%`) | **`0` catch-all skips** — every entry has an explicit hard-barrier category below + live `GetProcAddress` + dual-arch compile-time ABI proof |
| — | **Total Audited User-Mode Exports** | **`18,842 / 18,842`** (`100.00%`) | Zero unexplained omissions; zero fake passes |

## Strict 8-Category Hard-Barrier Breakdown (`0` Catch-All Skips)

| Hard-Barrier Category | Exports | Justification |
| :--- | ---: | :--- |
| `data_export` | 27 | PE global data variable (non-executable address presence verified) |
| `retired_forwarder_shunimpl` | 264 | Retired SHUNIMPL.* shell forwarder (pe/sentinel verified) |
| `retired_stub_or_tombstone` | 164 | Retired OS stub or win32u __fastfail tombstone (pe stub + ABI verified) |
| `newer_build_26340_only` | 44 | Export introduced after live test OS build 26100 (ABI + build-gate verified) |
| `privileged_or_system_mutating` | 2,461 | Requires admin/Se* privilege or mutates HKLM/SCM/system-clock/power/kernel state |
| `interactive_desktop_or_modal_ui` | 1,605 | Requires interactive desktop session, modal dialog/UI, DWM, or Win32k UI input |
| `hardware_or_external_driver_required` | 1,126 | Requires GPU/DXGK/WDDM, printer, smartcard/TPM, PnP driver, or external network/AD peer |
| `internal_testhook_vtable_or_crt_startup` | 1,807 | Undocumented ordinal/internal, MIDL NDR stub marshaler, COM vtable/server hook, or CRT startup/EH/unwind |

## Per-DLL Checklist Breakdown (All 22 User-Mode DLLs)

| DLL | Total | `[x]` RAII Functional | `[x]` Child-Iso | `[x]` Multi-Mode | `[x]` Single/Enum | `[x]` Total Live | `[~]` Hard-Barrier |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `ntdll.dll` | 2,523 | 464 | 6 | 914 | 293 | **1,677** | 846 |
| `win32u.dll` | 1,555 | 79 | 7 | 963 | 126 | **1,175** | 380 |
| `kernelbase.dll` | 2,037 | 322 | 2 | 683 | 193 | **1,200** | 837 |
| `kernel32.dll` | 1,698 | 253 | 4 | 456 | 156 | **869** | 829 |
| `user32.dll` | 1,211 | 167 | 0 | 546 | 63 | **776** | 435 |
| `advapi32.dll` | 854 | 94 | 0 | 246 | 69 | **409** | 445 |
| `sechost.dll` | 246 | 13 | 0 | 87 | 14 | **114** | 132 |
| `bcrypt.dll` | 60 | 40 | 0 | 10 | 2 | **52** | 8 |
| `crypt32.dll` | 307 | 44 | 0 | 118 | 20 | **182** | 125 |
| `ole32.dll` | 557 | 41 | 16 | 58 | 147 | **262** | 295 |
| `ucrtbase.dll` | 2,484 | 2,278 | 9 | 9 | 2 | **2,298** | 186 |
| `ws2_32.dll` | 196 | 72 | 0 | 14 | 21 | **107** | 89 |
| `rpcrt4.dll` | 557 | 42 | 0 | 34 | 32 | **108** | 449 |
| `combase.dll` | 608 | 40 | 9 | 60 | 116 | **225** | 383 |
| `ncrypt.dll` | 162 | 17 | 0 | 92 | 7 | **116** | 46 |
| `dbghelp.dll` | 268 | 27 | 0 | 25 | 3 | **55** | 213 |
| `gdi32full.dll` | 1,017 | 165 | 0 | 362 | 58 | **585** | 432 |
| `cfgmgr32.dll` | 283 | 32 | 0 | 164 | 14 | **210** | 73 |
| `dnsapi.dll` | 353 | 16 | 0 | 63 | 39 | **118** | 235 |
| `winhttp.dll` | 92 | 21 | 0 | 22 | 11 | **54** | 38 |
| `shlwapi.dll` | 931 | 125 | 0 | 344 | 32 | **501** | 430 |
| `shell32.dll` | 843 | 33 | 8 | 146 | 64 | **251** | 592 |

## Enum Upper-Bound Drift Detection

`Tests/Common/EnumDriftDetector.h` probes **69 OS info-class enums** (`45` NT kernel enums in `NativeInstrumentedRoundTripTests.cpp` + `24` Win32 enums in `LayerInstrumentedRoundTripTests.cpp`) immediately above their cataloged bounds. Newly accepted enum values on future Windows builds are emitted under `"enum_bound_alerts"` in `--export-baseline=<file.json>` and can be gated via `python Tools/diff_api_baselines.py base.json target.json --fail-on-enum-alerts`.

Full per-export machine-readable checklist (`18,842` rows): [`Audit/test_coverage_checklist.json.gz`](test_coverage_checklist.json.gz).
