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
| `advapi32.dll` | 854 | 854 | **854** *(100%)* | 810 | 44 | 0 | **0** | 76 |
| `sechost.dll` | 246 | 246 | **246** *(100%)* | 236 | 10 | 0 | **0** | 24 |
| `bcrypt.dll` | 60 | 60 | **60** *(100%)* | 59 | 1 | 0 | **0** | 7 |
| `crypt32.dll` | 307 | 307 | **307** *(100%)* | 298 | 9 | 0 | **0** | 28 |
| `ole32.dll` | 557 | 557 | **557** *(100%)* | 547 | 10 | 0 | **0** | 35 |
| `ucrtbase.dll` | 2,484 | 2,481 | **2,481** *(100%)* | 2,481 | 0 | 3 | **0** | 555 |
| `ws2_32.dll` | 196 | 196 | **196** *(100%)* | 191 | 5 | 0 | **0** | 27 |
| *Core 10 Subtotal* | *9,650* | *9,643* | ***9,643*** *(100.0%)* | *9,418* | *225* | *7* | ***0*** | *1,489* |
| `rpcrt4.dll` | 557 | 549 | 537 *(97.8%)* | 446 | 91 | 8 | 12 | — |
| `combase.dll` | 608 | 608 | 531 *(87.3%)* | 516 | 15 | 0 | 77 | — |
| `ncrypt.dll` | 162 | 162 | **162** *(100%)* | 133 | 29 | 0 | **0** | — |
| `dbghelp.dll` | 268 | 268 | 264 *(98.5%)* | 235 | 29 | 0 | 4 | — |
| `gdi32full.dll` | 1,017 | 1,017 | 1,002 *(98.5%)* | 840 | 162 | 0 | 15 | — |
| `cfgmgr32.dll` | 283 | 283 | 274 *(96.8%)* | 188 | 86 | 0 | 9 | — |
| `dnsapi.dll` | 353 | 352 | **352** *(100%)* | 205 | 147 | 1 | **0** | — |
| `winhttp.dll` | 92 | 92 | 91 *(98.9%)* | 83 | 8 | 0 | 1 | — |
| `shlwapi.dll` | 931 | 931 | 790 *(84.9%)* | 732 | 58 | 0 | 141 | — |
| `shell32.dll` | 843 | 843 | 689 *(81.7%)* | 627 | 62 | 0 | 154 | — |
| **Total (20 DLLs)** | **14,764** | **14,748** | **14,335** *(97.20%)* | **13,423** | **912** | **16** | **413** | **1,489** |

> The 10 extended layer DLLs intentionally live strictly under `Include/Layers/<Dll>Exports.h` (and `import cbnt.<dll>;`) with no top-level `Include/<dll>.h` shim, so they never shadow official Windows SDK headers such as `<shlwapi.h>`, `<winhttp.h>`, `<dbghelp.h>`, `<ncrypt.h>`, or `<cfgmgr32.h>`.

---

## Honest Tradeoffs & Current Boundaries

- **Zero unverified ABI guesses:** Bare x86 `ret` (`0xC3`) without a PDB `_Name@0` decoration is classified as `ambiguous_ret0` so `__cdecl` CRT functions (`wprintf`, `exit`, `time`, `__wgetmainargs`, etc.) are never misclassified as 0-arg `__stdcall`. OneCore `_o_*` UCRT aliases strictly inherit verified official `<base>` prototypes (`0` mismatches). Wide-parameter and by-value-struct exports (`BuildIoRingReadFile` with `IoRingHandleRef` and `IoRingBufferRef`, `_cabs` with `CrtComplex`) keep exact value-struct ABI. All 10 core layer DLLs have **`0` untyped exports**; `413` exports in the 10 extended DLLs (including `263` obsolete `SHUNIMPL.*` ordinal forwarders in `shlwapi`/`shell32` and `1` retired `shcore.Win32CreateDirectory` forwarder) stay honestly `untyped` (still resolvable by raw address via `Resolve*`).
- **Semantic vs. guarded oracle slot-count wrappers:** Across all 20 layer DLLs, **`13,423` (`91.02%`)** wrappers have full semantic parameter types and **`912` (`6.18%`)** are guarded SysWOW64 / `w*.pdb` `S_PUB32` / SDK `.lib` oracle slot-count wrappers (cut from `565 -> 225` on the core 10 DLLs, `-60.2%`). Check `CbNt::Layers::IsSemanticTypedSource(desc.abiSource)` at compile time or runtime.
- **ARM64 honesty:** `NtBuildDrift.h` records verified Windows 11 SDK `10.0.26100.0` ARM64 COFF `.lib` import parity (**`18,262 / 18,273` = `99.94%`** across `18` SDK libs) without fabricating ARM64 runtime syscall numbers.
- **Live-invoked vs. PE/ABI-verified tests:** All 20 layer DLLs (`14,764` exports) are resolved live on Windows `26100` in `Light_LayerCatalog.AllCurrentBuildExportsResolveLive` (explicitly accounting for `263` `SHUNIMPL.*` and `1` retired `shcore.Win32CreateDirectory` sentinel forwarders). Of the `10,734` tests in `layers.Tests.exe`, **`2,573`** execute live API calls (`14` Tier 1 incl. `Light_FormalAbiProofs` + `1,070` Tier 3 + `1,489` Tier 2 core-10 deterministic contracts), while **`8,161`** (`8,130` side-effecting/stateful + `31` Build-26340-only) verify live PE export resolution and compile-time ABI assertions before calling `GTEST_SKIP()`.
- **Cross-build drift reporting:** When executed on a Windows build other than the calibrated baseline (`26100`), matching calls pass normally, while differing return values or `GetLastError()` codes are logged under `"behavioral_drifts"` in `--export-baseline` JSON and reported via honest `GTEST_SKIP()` (or hard failures with `--strict-cross-build`).
- **`Win32` (x86) status:** `Tests\layers\layers.Tests.vcxproj` and `Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj` compile clean under `Release|Win32` (`/std:c++latest /W4 /WX`, including all `5,261` x86 AST `static_assert`s in `SdkAbiProofTests.cpp`). Typed `Light_*` tests run live under WoW64 (`14/14` pass, `rc=0`, `0` failures); raw-slot Tier 2 per-function contracts are x64-calibrated and honestly call `GTEST_SKIP()` on non-x64 targets.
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
