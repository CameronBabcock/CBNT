# CBNT SDK Guide

## Why CBNT Exists

The standard Windows SDK (`<Windows.h>` and `<winternl.h>`) covers only a documented subset of user-mode exports, pulls in thousands of preprocessor macros (`min`, `max`, `CreateFile`, `GetObject`), assumes static `.lib` linkage, and provides no cross-version behavioral test harness.

CBNT addresses those gaps with:

1. **Dynamic typed bindings** for `ntdll.dll`, `win32u.dll`, and 20 core user-mode DLLs, plus catalogs for Ring -1 Hyper-V hypercalls, VTL1 secure calls, IUM trustlets, and `ntoskrnl.exe` exports.
2. **ISO C++23 named modules** (`import cbnt;`) that keep Win32 macros out of your translation units while preserving distinct handle types (`HWND`, `HKEY`, `SC_HANDLE`, `HDC`, `DPI_AWARENESS_CONTEXT`).
3. **Compile-time and live verification** against Windows 11 SDK headers, Microsoft public PDBs, SysWOW64 stack-cleanup tables, and live GoogleTest suites that export JSON snapshots for cross-build diffing.

---

## Export Coverage by DLL

### Native, Kernel & Virtualization (`Include/Native/`)

| Surface | Header | Entries | Notes |
| --- | --- | ---: | --- |
| `ntdll.dll` exports | `NtDll*.h` | 2,523 | 490 NT/Zw syscalls, `Rtl*`, `Ldr*`, `Wnf*`, `Tp*`, `Alpc*`, 9 data exports |
| `ntdll.dll` internals & globals | `NtDllInternals.h`, `NtDllGlobals.h` | 2,781 / 1,520 | PDB-resolved internal routines and globals |
| `win32u.dll` exports | `Win32u*.h` | 1,555 | 1,501 Win32k/DXGK syscalls, 46 retired stubs, 7 `ABI_Get_*`, 1 data export |
| Hyper-V hypercalls (Ring -1) | `NtHypercalls.h` | 221 + 7 ext | 218 named + 3 unnamed slots, 314 payload structs, `HvStatusToString()` |
| VTL1 secure calls & IUM | `NtSecureCalls.h`, `NtIum.h` | 164 + 62 + 91 | `securekernel.exe`, `iumdll`, `iumbase`, `iumcrypt`, `skci` |
| `ntoskrnl.exe` exports | `NtKernelExports.h` | 3,398 | 3,320 functions, 78 data exports (`_KERNEL_MODE`-safe) |

### User-Mode DLL Layers (`Include/Layers/`)

All 14,483 callable exports across all 20 DLLs have typed wrappers (`14,353` active semantic + `130` retired stubs); the remaining 281 exports are `17` data symbols and `264` retired `SHUNIMPL.*` / `shcore` forwarders (`ExportKind::RetiredForwarder`).

| DLL | Total | Callable | Data | Retired Fwd | Live Calibrated Modes |
| --- | ---: | ---: | ---: | ---: | ---: |
| `kernelbase.dll` | 2,037 | 2,035 | 2 | 0 | 2,919 |
| `kernel32.dll` | 1,698 | 1,698 | 0 | 0 | 1,971 |
| `user32.dll` | 1,211 | 1,209 | 2 | 0 | 2,100 |
| `advapi32.dll` | 854 | 854 | 0 | 0 | 1,116 |
| `sechost.dll` | 246 | 246 | 0 | 0 | 344 |
| `bcrypt.dll` | 60 | 60 | 0 | 0 | 128 |
| `crypt32.dll` | 307 | 307 | 0 | 0 | 544 |
| `ole32.dll` | 557 | 557 | 0 | 0 | 385 |
| `ucrtbase.dll` | 2,484 | 2,481 | 3 | 0 | 2,985 |
| `ws2_32.dll` | 196 | 196 | 0 | 0 | 93 |
| `rpcrt4.dll` | 557 | 549 | 8 | 0 | 187 |
| `combase.dll` | 608 | 607 | 1 | 0 | 369 |
| `ncrypt.dll` | 162 | 162 | 0 | 0 | 352 |
| `dbghelp.dll` | 268 | 268 | 0 | 0 | 113 |
| `gdi32full.dll` | 1,017 | 1,017 | 0 | 0 | 1,558 |
| `cfgmgr32.dll` | 283 | 283 | 0 | 0 | 712 |
| `dnsapi.dll` | 353 | 352 | 1 | 0 | 311 |
| `winhttp.dll` | 92 | 92 | 0 | 0 | 100 |
| `shlwapi.dll` | 931 | 807 | 0 | 124 | 1,427 |
| `shell32.dll` | 843 | 703 | 0 | 140 | 552 |
| **Total (20 DLLs)** | **14,764** | **14,483** | **17** | **264** | **18,266** |

> The 10 extended DLLs (`rpcrt4` through `shell32`) live under `Include/Layers/<Dll>Exports.h` and `import cbnt.<dll>;` with no top-level `Include/<dll>.h` shim, avoiding header name collisions with the Windows SDK (`<shlwapi.h>`, `<winhttp.h>`, `<dbghelp.h>`, `<ncrypt.h>`, `<cfgmgr32.h>`).

---

## Integration & Usage

### MSBuild Property Sheet (`Build\CBNT.Consume.props`)

Import `Build\CBNT.Consume.props` **after** `Microsoft.Cpp.props` in any consumer `.vcxproj`:

```xml
<PropertyGroup>
  <CbNtEnableModules>true</CbNtEnableModules> <!-- optional: adds ProjectReference to CBNT.Modules -->
</PropertyGroup>
<Import Project="path\to\CBNT\Build\CBNT.Consume.props" />
```

### Error Handling & Calling Conventions

Every wrapper returns `std::expected<TRet, CbNt::LoadError>` (`CbNt::Layers`) or `std::expected<TRet, CbNt::Native::NativeError>` (`CbNt::Native`):

- `Resolve<Name>()` resolves and caches the typed function pointer `TFn<Name>` atomically. Missing exports on older Windows builds return an error instead of failing at loader startup.
- `Invoke<Name>(args...)` calls `Resolve<Name>()` and forwards arguments with the exact calling convention (`CBNT_NTAPI`, `CBNT_WINAPI`, `CBNT_FASTCALL`, or `__cdecl` for CRT and variadic exports).
- `ScopedLastErrorPreserve` keeps lazy DLL/export resolution from overwriting a caller's `GetLastError()`.
- `CbNt::Layers::FindExportByName` and `FindNtSyscallBySsn` / `FindWin32kSyscallBySsn` provide `O(log N)` `constexpr` lookup.

### Kernel-Mode (`_KERNEL_MODE`) & Macro Coexistence

- Include `<Native/WindowsKernelNative.h>` in driver translation units where `_KERNEL_MODE` is defined; `NtCommon.h` provides POD fallbacks without pulling in `<Windows.h>`.
- When mixing CBNT headers with legacy Windows headers in the same translation unit, `NtMacroGuardPush.inc` and `NtMacroGuardPop.inc` automatically save and restore colliding macros around `namespace CbNt::Native`.

---

## Verification, Boundaries & Tradeoffs

- **Compile-time ABI proofs:** `Tests/layers/SdkAbiProofTests.cpp` checks 8,833 `static_assert(AbiCompatibleFn<...>)` declarations against the Windows 11 SDK and UCRT headers on both x64 and Win32, alongside 14,483 `FnTraits` arity checks in `LayerCoexistenceAndAbiTests.cpp` and 9,818 PDB struct layout assertions across `Include/Native/`.
- **Live test boundaries:** Across all 18,842 audited user-mode exports on Build 26100, `18,417` (`97.74%`, `100.00%` of every callable non-destructive Build-26100 export across all 22 DLLs — including all `27` PE data exports, `5` present `win32u` `ABI_Get_*` accessors, and all `175` Build-26100 retired stubs/tombstones) are executed live in C++23 functional Google Tests (`499` `Func_*`/`FuncMulti_*` tests [`383` `layers.Tests` + `116` `native.Tests`] covering `15,297` RAII multi-mode functional and `3,120` subprocess-isolated `--child-exec` exports; `15,355` `positive_verified` + `3,062` explicitly justified negative-only boundary exports, `0` Tier-2-only exports, `0` single-mode parameterized exports, strict outcome assertions, and zero bare non-void `.has_value()` checks). Zero regex/pattern auto-bucketing and zero catch-all skips remain; only `425` strictly audited per-symbol `[~]` entries (`264` dead `SHUNIMPL` forwarders, `77` Build-26340-only exports absent on Build 26100, and `84` explicitly allowlisted destructive or non-C-ABI symbols) call `GTEST_SKIP()` after PE and ABI verification. See [`Audit/TEST_COVERAGE_CHECKLIST.md`](../Audit/TEST_COVERAGE_CHECKLIST.md).
- **Win32 (x86 / WoW64):** `layers.Tests.vcxproj` and `CBNT.HeaderValidation.vcxproj` compile clean on `Release|Win32` and pass all `417` live WoW64 tests (`34` `Light_*` + `383` `Func_*`/`FuncMulti_*`) with zero skips. Raw-slot Tier 2 per-function tables are x64-calibrated and skip cleanly on Win32.
- **ARM64 scope:** `NtBuildDrift.h` records verified Windows 11 SDK ARM64 COFF `.lib` import parity (`18,262 / 18,273`, with 11 x64-only hardware/CET/SEH diffs) without guessing ARM64 runtime syscall numbers.

---

## Cross-Version Baseline Diffing & Updates

Default test runs fail strictly on behavioral drift. On a Windows build other than `10.0.26100.6584`, differences are recorded under `"behavioral_drifts"` and enum probes above cataloged bounds are recorded under `"enum_bound_alerts"` in `--export-baseline` JSON.

```bat
REM Capture live snapshots (copy just the .exe to any Windows machine)
native.Tests.exe --mode=light --export-baseline=native_26100.json
layers.Tests.exe --mode=all --gtest_brief=1 --export-baseline=layers_26100.json

REM Compare against embedded Build 10.0.26340.10032 reference or between two builds
python Tools\diff_api_baselines.py native_26100.json --vs-ref-26340
python Tools\diff_api_baselines.py layers_24h2.json layers_26h2.json --fail-on-regressions --fail-on-enum-alerts

REM Opt-in expectation updater when a Windows update shifts documented behavior
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --update-dry-run
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --update-tests
python Tools\update_gtest_baselines.py --rebuild
```
