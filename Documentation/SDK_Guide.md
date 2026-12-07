# CBNT SDK Guide & Tradeoffs

## Motivation

Standard Windows SDK headers (`<Windows.h>` / `<winternl.h>`) expose only a documented subset of the OS, inject thousands of legacy preprocessor macros (`min`, `max`, `CreateFile`, `GetObject`, `STATUS_*`), assume static import linkage, and provide **no automated per-Windows-version behavioral test oracle**.

**CBNT** (`CbNt::Native` + `CbNt::Layers`) is an independent, self-contained C++23 SDK built with **zero third-party NT header dependencies**:

1. **Automated per-version verification & baseline diffing.** Every release baseline is checked against PE export tables, Microsoft public PDB symbols, a 32-bit SysWOW64 binary stack-cleanup oracle (**`34`** system DLLs, **`0`** SDK mismatches), Win11 SDK x86 `.lib` import tables (`10,298` checked, `0` mismatches), and live Google Tests exporting machine-readable `cbnt.baseline.v1` JSON snapshots.
2. **Full intermediate stack above `ntdll.dll`.** Covers **100% of `ntdll.dll` (`2,523`) + `win32u.dll` (`1,555`)** plus **100% of `20` intermediate user-mode DLLs (`14,764` exports)** — with **all 10 core layer DLLs at `100.00%` typed (`9,643 / 9,643`, `0` untyped!)**, plus Ring -1 Hyper-V hypercalls (`221` + `7` extended, `62` typed TLFS structs), VTL1 secure calls (`164` + `62` syscalls), VTL1 IUM/SKCI (`91`), `ntoskrnl.exe` (`3,398`), `_KERNEL_MODE` support, `24H2 -> 26H2` multi-build drift, and `794` cross-DLL forwarder chains.
3. **ISO C++23 named modules & strong handle typing.** Exports **18,842** audited user-mode symbols (plus Ring -1 / VTL1 / kernel / drift catalogs) across **25** `.ixx` modules (`import cbnt;`) with zero Win32 macro leakage, lock-free cached dynamic resolution (`GET_MODULE_HANDLE_EX_FLAG_PIN` + `ScopedLastErrorPreserve`), `O(log N)` `constexpr` binary search over sorted `kExports`, and distinct `<Windows.h>` `DECLARE_HANDLE` types (`HWND`, `HKEY`, `SC_HANDLE`, `HDC`, `DPI_AWARENESS_CONTEXT`, DDE handles).

---

## Per-DLL Above-NTDLL Typed Breakdown (`Include/Layers/`)

| Module | Total | Callable | Typed | Semantic | Oracle Slot | Data | Untyped | Tier 2 Live Contracts |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `kernelbase.dll` | 2,037 | 2,035 | **2,035** *(100%)* | 1,990 | 45 | 2 | **0** | 356 |
| `kernel32.dll` | 1,698 | 1,698 | **1,698** *(100%)* | 1,656 | 42 | 0 | **0** | 203 |
| `user32.dll` | 1,211 | 1,209 | **1,209** *(100%)* | 1,150 | 59 | 2 | **0** | 178 |
| `advapi32.dll` | 854 | 854 | **854** *(100%)* | 827 | 27 | 0 | **0** | 76 |
| `sechost.dll` | 246 | 246 | **246** *(100%)* | 239 | 7 | 0 | **0** | 24 |
| `bcrypt.dll` | 60 | 60 | **60** *(100%)* | 59 | 1 | 0 | **0** | 7 |
| `crypt32.dll` | 307 | 307 | **307** *(100%)* | 301 | 6 | 0 | **0** | 28 |
| `ole32.dll` | 557 | 557 | **557** *(100%)* | 547 | 10 | 0 | **0** | 35 |
| `ucrtbase.dll` | 2,484 | 2,481 | **2,481** *(100%)* | 2,481 | 0 | 3 | **0** | 555 |
| `ws2_32.dll` | 196 | 196 | **196** *(100%)* | 191 | 5 | 0 | **0** | 27 |
| *Core 10 Subtotal* | *9,650* | *9,643* | ***9,643*** *(100.0%)* | *9,441* | *202* | *7* | ***0*** | *1,489* |
| `rpcrt4.dll` | 557 | 549 | **549** *(100%)* | 539 | 10 | 8 | **0** | — |
| `combase.dll` | 608 | 607 | **607** *(100%)* | 592 | 15 | 1 | **0** | — |
| `ncrypt.dll` | 162 | 162 | **162** *(100%)* | 139 | 23 | 0 | **0** | — |
| `dbghelp.dll` | 268 | 268 | **268** *(100%)* | 240 | 28 | 0 | **0** | — |
| `gdi32full.dll` | 1,017 | 1,017 | **1,017** *(100%)* | 872 | 145 | 0 | **0** | — |
| `cfgmgr32.dll` | 283 | 283 | **283** *(100%)* | 279 | 4 | 0 | **0** | — |
| `dnsapi.dll` | 353 | 352 | **352** *(100%)* | 209 | 143 | 1 | **0** | — |
| `winhttp.dll` | 92 | 92 | **92** *(100%)* | 85 | 7 | 0 | **0** | — |
| `shlwapi.dll` | 931 | 931 | **807** *(100% live)* | 749 | 58 | 0 | 124 *(retired)* | — |
| `shell32.dll` | 843 | 843 | **703** *(100% live)* | 641 | 62 | 0 | 140 *(retired)* | — |
| **Total (20 DLLs)** | **14,764** | **14,747** | **14,483** *(100.0% live; 98.21% raw)* | **13,786** | **697** | **17** | **264** *(all retired)* | **1,489** |

> The 10 extended layer DLLs intentionally live strictly under `Include/Layers/<Dll>Exports.h` (and `import cbnt.<dll>;`) with no top-level `Include/<dll>.h` shim, so they never shadow official Windows SDK headers such as `<shlwapi.h>`, `<winhttp.h>`, `<dbghelp.h>`, `<ncrypt.h>`, or `<cfgmgr32.h>`.

---

## Honest Tradeoffs & Current Boundaries

- **Zero unverified ABI guesses:** Bare x86 `ret` (`0xC3`) without a PDB `_Name@0` decoration is classified as `ambiguous_ret0` so `__cdecl` CRT functions (`wprintf`, `exit`, `time`, `__wgetmainargs`, etc.) are never misclassified as 0-arg `__stdcall`. OneCore `_o_*` UCRT aliases strictly inherit verified official `<base>` prototypes (`0` mismatches). Wide-parameter and by-value-struct exports (`BuildIoRingReadFile`, `_cabs`, `WinHttpCreateProxyList`, `CM_*_Driver*` 64-bit `callbackContext`) keep exact ABI. **`100.00%` of live callable exports (`14,483 / 14,483`) across all 20 layer DLLs are typed** (`18/20` DLLs have `0` untyped); only Microsoft's `264` intentionally unimplemented retired shell sentinel forwarders (`263` `SHUNIMPL.*` + `1` `shcore.Win32CreateDirectory`, matched by `IsRetiredForwarder`) remain untyped.
- **Semantic vs. guarded oracle slot-count wrappers:** Across all 20 layer DLLs, **`13,786` (`95.19%` of live callable)** wrappers have full semantic parameter types and **`697` (`4.81%`)** are guarded SysWOW64 / `w*.pdb` `S_PUB32` / SDK `.lib` oracle slot-count wrappers (cut from `565 -> 202` on the core 10 DLLs, `-64.2%`, and `912 -> 697` across all 20, `-23.6%`). Check `CbNt::Layers::IsSemanticTypedSource(desc.abiSource)` at compile time or runtime.
- **ARM64 honesty:** `NtBuildDrift.h` records verified Windows 11 SDK `10.0.26100.0` ARM64 COFF `.lib` import parity (**`18,262 / 18,273` = `99.94%`** across `18` SDK libs) without fabricating ARM64 runtime syscall numbers.
- **Live-invoked vs. PE/ABI-verified tests:** All 20 layer DLLs (`14,764` exports) are resolved AND invoked live on Windows `26100` (both x64 and Win32/WoW64). Of the `10,735` tests in `layers.Tests.exe`, **`2,574`** execute live API calls (`15` Tier 1 incl. `Light_FormalAbiProofs` + `ExtendedTenDllsLiveTypedSmoke` + `1,070` Tier 3 + `1,489` Tier 2 core-10 deterministic contracts), while **`8,161`** (`8,130` side-effecting/stateful + `31` Build-26340-only) verify live PE export resolution and compile-time ABI assertions before calling `GTEST_SKIP()`.
- **Cross-build drift reporting:** When executed on a Windows build other than the calibrated baseline (`26100`), matching calls pass normally, while differing return values or `GetLastError()` codes are logged under `"behavioral_drifts"` in `--export-baseline` JSON and reported via honest `GTEST_SKIP()` (or hard failures with `--strict-cross-build`).
- **`Win32` (x86) status:** `Tests\layers\layers.Tests.vcxproj` and `Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj` compile clean under `Release|Win32` (`/std:c++latest /W4 /WX`, including all **`7,294`** x86 AST `static_assert`s in `SdkAbiProofTests.cpp` and all **`14,483`** arity proofs in `LayerCoexistenceAndAbiTests.cpp`). Typed `Light_*` tests run live under WoW64 across **all 20 layer DLLs** (`15/15` pass, `rc=0`, `0` failures); raw-slot Tier 2 per-function contracts are x64-calibrated and honestly call `GTEST_SKIP()` on non-x64 targets.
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
REM Capture on two Windows builds (no repo checkout needed on target hosts — just copy the .exe)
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
