# CBNT SDK Guide & Tradeoffs

## Motivation

Standard Windows SDK headers (`<Windows.h>` / `<winternl.h>`) expose only a documented subset of the OS, inject thousands of legacy preprocessor macros (`min`, `max`, `CreateFile`, `GetObject`, `STATUS_*`), assume static import linkage, and provide **no automated per-Windows-version behavioral test oracle**.

**CBNT** (`CbNt::Native` + `CbNt::Layers`) is an independent, self-contained C++23 SDK built with **zero third-party NT header dependencies**:

1. **Automated per-version verification & baseline diffing.** Every release baseline is checked against PE export tables, Microsoft public PDB symbols, a 32-bit SysWOW64 binary stack-cleanup oracle (**`34`** system DLLs, **`0`** SDK mismatches), Win11 SDK x86 `.lib` import tables (`10,304` checked, `0` mismatches), and live Google Tests exporting machine-readable `cbnt.baseline.v1` JSON snapshots.
2. **Full intermediate stack above `ntdll.dll`.** Covers **100% of `ntdll.dll` (`2,523`) + `win32u.dll` (`1,555`)** plus **100% of `20` intermediate user-mode DLLs (`14,764` exports)** â€” with **ALL 20/20 layer DLLs at `100.00%` semantic typed (`14,483 / 14,483`, `0` slot wrappers, `0` untyped, `51,673/51,673` named parameters!)**, plus Ring -1 Hyper-V hypercalls (`218/221` + `7` extended, `314` payload structs = `100%` coverage), VTL1 secure calls (`161/161` active + `3` retired stubs + `62` syscalls), VTL1 IUM/SKCI (`91/91` PDB-verified), `ntoskrnl.exe` (`3,398`, `3,392` PDB-verified), `_KERNEL_MODE` support, `24H2 -> 26H2` multi-build drift, and `791` active cross-DLL forwarder chains.
3. **ISO C++23 named modules & strong handle typing.** Exports **18,842** audited user-mode symbols (plus Ring -1 / VTL1 / kernel / drift catalogs) across **25** `.ixx` modules (`import cbnt;`) with zero Win32 macro leakage, lock-free cached dynamic resolution (`GET_MODULE_HANDLE_EX_FLAG_PIN` + `ScopedLastErrorPreserve`), `O(log N)` `constexpr` binary search over sorted `kExports`, and distinct `<Windows.h>` `DECLARE_HANDLE` types (`HWND`, `HKEY`, `SC_HANDLE`, `HDC`, `DPI_AWARENESS_CONTEXT`, DDE handles).

---

## Per-DLL Above-NTDLL Typed Breakdown (`Include/Layers/`)

| Module | Total | Callable | Typed | Active Semantic | Retired Stub | Slot | Data | Retired Fwd | Untyped | Tier 2 Primary | Tier 2B Extra Modes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `kernelbase.dll` | 2,037 | 2,035 | **2,035** *(100%)* | 2,027 | 8 | **0** | 2 | 0 | **0** | 1,032 | +1,887 |
| `kernel32.dll` | 1,698 | 1,698 | **1,698** *(100%)* | 1,695 | 3 | **0** | 0 | 0 | **0** | 724 | +1,247 |
| `user32.dll` | 1,211 | 1,209 | **1,209** *(100%)* | 1,208 | 1 | **0** | 2 | 0 | **0** | 727 | +1,373 |
| `advapi32.dll` | 854 | 854 | **854** *(100%)* | 854 | 0 | **0** | 0 | 0 | **0** | 381 | +735 |
| `sechost.dll` | 246 | 246 | **246** *(100%)* | 246 | 0 | **0** | 0 | 0 | **0** | 112 | +232 |
| `bcrypt.dll` | 60 | 60 | **60** *(100%)* | 60 | 0 | **0** | 0 | 0 | **0** | 38 | +90 |
| `crypt32.dll` | 307 | 307 | **307** *(100%)* | 307 | 0 | **0** | 0 | 0 | **0** | 168 | +376 |
| `ole32.dll` | 557 | 557 | **557** *(100%)* | 557 | 0 | **0** | 0 | 0 | **0** | 227 | +158 |
| `ucrtbase.dll` | 2,484 | 2,481 | **2,481** *(100%)* | 2,481 | 0 | **0** | 3 | 0 | **0** | 1,056 | +1,929 |
| `ws2_32.dll` | 196 | 196 | **196** *(100%)* | 196 | 0 | **0** | 0 | 0 | **0** | 48 | +45 |
| *Core 10 Subtotal* | *9,650* | *9,643* | ***9,643*** *(100.0%)* | *9,631* | *12* | ***0*** | *7* | *0* | ***0*** | *4,513* | *+8,072* |
| `rpcrt4.dll` | 557 | 549 | **549** *(100%)* | 549 | 0 | **0** | 8 | 0 | **0** | 87 | +100 |
| `combase.dll` | 608 | 607 | **607** *(100%)* | 607 | 0 | **0** | 1 | 0 | **0** | 197 | +172 |
| `ncrypt.dll` | 162 | 162 | **162** *(100%)* | 162 | 0 | **0** | 0 | 0 | **0** | 106 | +246 |
| `dbghelp.dll` | 268 | 268 | **268** *(100%)* | 268 | 0 | **0** | 0 | 0 | **0** | 37 | +76 |
| `gdi32full.dll` | 1,017 | 1,017 | **1,017** *(100%)* | 1,017 | 0 | **0** | 0 | 0 | **0** | 559 | +999 |
| `cfgmgr32.dll` | 283 | 283 | **283** *(100%)* | 283 | 0 | **0** | 0 | 0 | **0** | 207 | +505 |
| `dnsapi.dll` | 353 | 352 | **352** *(100%)* | 235 | 117 | **0** | 1 | 0 | **0** | 113 | +198 |
| `winhttp.dll` | 92 | 92 | **92** *(100%)* | 92 | 0 | **0** | 0 | 0 | **0** | 38 | +62 |
| `shlwapi.dll` | 931 | 807 | **807** *(100%)* | 807 | 0 | **0** | 0 | 124 | **0** | 488 | +939 |
| `shell32.dll` | 843 | 703 | **703** *(100%)* | 702 | 1 | **0** | 0 | 140 | **0** | 231 | +321 |
| **Total (20 DLLs)** | **14,764** | **14,483** | **14,483** *(100.00%)* | **14,353** | **130** | **0** | **17** | **264** | **0** | **6,576** | **+11,690** *(18,266 total)* |

> The 10 extended layer DLLs intentionally live strictly under `Include/Layers/<Dll>Exports.h` (and `import cbnt.<dll>;`) with no top-level `Include/<dll>.h` shim, so they never shadow official Windows SDK headers such as `<shlwapi.h>`, `<winhttp.h>`, `<dbghelp.h>`, `<ncrypt.h>`, or `<cfgmgr32.h>`.

---

## Honest Tradeoffs & Current Boundaries

- **Zero unverified ABI guesses:** Bare x86 `ret` (`0xC3`) without a PDB `_Name@0` decoration is classified as `ambiguous_ret0` so `__cdecl` CRT functions (`wprintf`, `exit`, `time`, `__wgetmainargs`, etc.) are never misclassified as 0-arg `__stdcall`. OneCore `_o_*` UCRT aliases strictly inherit verified official `<base>` prototypes (`0` mismatches). Wide-parameter and by-value-struct exports (`CryptImportPKCS8` (`CryptPkcs8ImportParams`), `VariantValue`, `HostAddrEntry20`, `BuildIoRingReadFile`, `_cabs`, `EnterMoveSizeLoop` `POINT`, `WinHttpCreateProxyList`, `CM_*_Driver*`) keep exact dual-arch ABI. **`100.00%` of callable exports (`14,483 / 14,483`) across ALL 20/20 layer DLLs are semantically typed (`0` untyped!)**; Microsoft's `264` intentionally absent retired shell sentinel forwarders (`263` `SHUNIMPL.*` + `1` `shcore.Win32CreateDirectory`) are explicitly typed as `ExportKind::RetiredForwarder` (matched by `IsRetiredForwarder`).
- **Zero guarded oracle slot-count wrappers:** All `697` former slot wrappers across all 20 DLLs were promoted to exact semantic signatures (`14,353` active semantic + `130` `AbiSource::RetiredStubOracleVerified` [incl. `117` 26H2 `dnsapi.dll` ETW TraceLogging tombstone stubs], **`0` slot wrappers**). Check `CbNt::Layers::IsSemanticTypedSource(desc.abiSource)` at compile time or runtime.
- **ARM64 honesty:** `NtBuildDrift.h` records verified Windows 11 SDK `10.0.26100.0` ARM64 COFF `.lib` import parity (**`18,262 / 18,273` = `99.94%`** across `18` SDK libs â€” all 11 diffs are genuine x64-only hardware/CET/XSAVE/ARM64EC/SEH APIs) without fabricating ARM64 runtime syscall numbers.
- **Live-invoked vs. strict hard-barrier tests:** All 22 user-mode DLLs (`18,842` exports) have dedicated per-function, multi-mode, and end-to-end RAII functional (`Func_*`) GTests verified **100% order-independent** under `--gtest_shuffle` (`25/25` layers + `15/15` native) and `CBNT_HEAP_AUDIT=1` on Windows `10.0.26100.6584`. Of the **`27,597`** tests in `layers.Tests.exe`, **`19,409`** execute live API calls (`34` Tier 1 + **`39` Tier 1B `Func_*` RAII & child-isolated suites across all 20 DLLs** + `1,070` Tier 3 + `6,576` Tier 2 + `11,690` Tier 2B modes), while **`8,188`** (`8,146` strict hard-barrier + `42` newer-build; `0` catch-all skips) verify live PE export resolution and compile-time ABI assertions before calling `GTEST_SKIP()`. `native.Tests.exe` registers **`18,248`** tests (**`15,982`** live PASS incl. **`6` `Func_*` NtDll+Win32u suites** + `7,304` `ntdll`/`win32u` modes + `45` NT enum sweeps). Every user-mode export (`18,842 / 18,842`, **`11,344` unique live-invoked [`60.21%`]**, `7,498` strict 8-category OS hard barriers, `0` catch-all skips) is accounted for in [`Audit/TEST_COVERAGE_CHECKLIST.md`](../Audit/TEST_COVERAGE_CHECKLIST.md).
- **Cross-build & enum upper-bound drift reporting:** When executed on a Windows build/UBR other than the calibrated baseline (`10.0.26100.6584`), matching calls pass normally, while differing return values or `GetLastError()` codes are logged under `"behavioral_drifts"` (tagging `"probable_enum_shift"` on `STATUS_INVALID_INFO_CLASS` / `ERROR_INVALID_PARAMETER` changes!) and live enum sweeps across **`69` NT + Win32 enums** (`45` NT + `24` Win32) log newly accepted upper-bound values under `"enum_bound_alerts"` in `--export-baseline` JSON (gateable via `python Tools\diff_api_baselines.py --fail-on-enum-alerts` and `--fail-on-probable-enum-shifts`).
- **`Win32` (x86) status:** `Tests\layers\layers.Tests.vcxproj` and `Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj` compile clean under `Release|Win32` (`/std:c++latest /W4 /WX`, including all **`8,833`** x86 AST `static_assert`s in `SdkAbiProofTests.cpp` and all **`14,483`** arity proofs in `LayerCoexistenceAndAbiTests.cpp`). Both `Light_*` (`34/34`) and `Func_*` (`39/39`) run live under WoW64 across **all 20 layer DLLs** (**`73/73` pass**, `rc=0`, `0` skipped, `0` failures); raw-slot Tier 2 per-function contracts are x64-calibrated and honestly call `GTEST_SKIP()` on non-x64 targets.
- **Kernel-mode (`_KERNEL_MODE`) guard:** Include `<Native/WindowsKernelNative.h>` in driver translation units (where `_KERNEL_MODE` is defined). `NtCommon.h` provides self-contained POD fallbacks without pulling in `<Windows.h>`.
- **Minimum toolset:** Requires Visual Studio 2026 (`v145` / MSVC `14.52+`) with `/std:c++latest` and Windows 11 SDK `10.0.26100.0`.
- **Macro coexistence:** `Include/Native/NtMacroGuardPush.inc` and `NtMacroGuardPop.inc` automatically guard `namespace CbNt::Native` with `#pragma push_macro` / `#undef` / `#pragma pop_macro` when consumers include legacy Windows macro headers in the same translation unit.

---

## Consumption Details

### MSBuild Property Sheet (`Build\CBNT.Consume.props`)

Import `Build\CBNT.Consume.props` **after** `Microsoft.Cpp.props` in any consumer `.vcxproj`:

```xml
<PropertyGroup>
  <CbNtEnableModules>true</CbNtEnableModules> <!-- optional: adds ProjectReference to CBNT.Modules -->
</PropertyGroup>
<Import Project="path\to\CBNT\Build\CBNT.Consume.props" />
```

### Direct Error Handling & Calling Conventions

Every wrapper returns `std::expected<TRet, CbNt::LoadError>` (for `CbNt::Layers`) or `std::expected<TRet, CbNt::Native::NativeError>` (for `CbNt::Native`):

- `Resolve<Name>()` resolves & caches the typed function pointer `TFn<Name>` atomically (returning an error instead of crashing if an export is absent on an older OS build).
- `Invoke<Name>(args...)` calls `Resolve<Name>()` and forwards directly with the exact calling convention (`CBNT_NTAPI`, `CBNT_WINAPI`, `CBNT_FASTCALL`, or `__cdecl` for CRT and variadic exports like `wsprintfW` and `wprintf`).
- `ScopedLastErrorPreserve` ensures lazy `GetModuleHandleExW` / `LoadLibraryExW` / `GetProcAddress` never clobbers a caller's prior `GetLastError()`.

### Cross-Version Baseline Diffing

```bat
REM Capture on two Windows builds (no repo checkout needed on target hosts â€” just copy the .exe)
native.Tests.exe --mode=light --export-baseline=native_26100.json
layers.Tests.exe --mode=all --gtest_brief=1 --export-baseline=layers_26100.json

REM Compare against embedded Build 10.0.26340.10032 reference or between two live captures
python Tools\diff_api_baselines.py native_26100.json --vs-ref-26340
python Tools\diff_api_baselines.py native_26100.json native_26340.json --fail-on-regressions
python Tools\diff_api_baselines.py layers_26100.json layers_26340.json --json-out diff.json
```

### Automatic Opt-In GTest Expectation Updates

Default runs are **strict fail-on-drift** (CI never masks regressions). When calibrating against a new Windows Insider/cumulative update, either binary can atomically patch drifted rows in place (preserving exact EOLs and formatting whitespace):

```bat
REM Preview exact row diffs without modifying any source file
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --update-dry-run --export-diffs=native_diffs.json
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --update-dry-run --export-diffs=layers_diffs.json

REM Patch drifted descriptor rows directly in Tests/native/ and Tests/layers/
REM (or set CBNT_UPDATE_TESTS=1 in the environment)
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --update-tests
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --update-tests

REM End-to-end helper: detect diffs, update .cpp tables (+ optional --update-ssn),
REM write Markdown diff report, rebuild via MSBuild, and re-verify strictly
python Tools\update_gtest_baselines.py --rebuild
python Tools\update_gtest_baselines.py --check-only
```
