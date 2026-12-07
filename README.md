# CBNT

**Windows NT + Win32 ISO C++23 named modules & header library for instant internals calls** — 100% clean-room generated from first-party Microsoft sources, **100.00% of all live callable exports typed across all 22 user-mode DLLs (`18,561 / 18,561`)**, **100.0% named syscalls, kernel stubs, `ntdll` non-syscalls, internal routines & global variables (`0` `ArgN`, `0` unnamed)**, **Ring -1 Hyper-V hypercalls (`NtHypercalls.h`, `213/221` named + `110` typed TLFS structs)**, **VTL1 `securekernel.exe` secure calls (`NtSecureCalls.h`) & IUM trustlet headers (`NtIum.h`)**, **`ntoskrnl.exe` export catalog (`NtKernelExports.h`) + `_KERNEL_MODE` support (`WindowsKernelNative.h`)**, **real `24H2 -> 26H2` multi-build drift tables & ARM64 SDK parity (`NtBuildDrift.h`)**, macro-free `constexpr` ergonomics (`NtStatusToString`, `HvStatusToString`, `IsNtSuccess`, `MakeUnicodeString`, `IsRetiredForwarder`), formally verified across 7 ABI proof layers (**7,294 dual-arch x64 + Win32 MSVC compiler AST `static_assert`s** + **14,483 dual-arch typed arity/oracle `static_assert`s** + **9,530 PDB layout `static_assert`s** + **150 Ring -1 / VTL1 struct `static_assert`s**), paired with **21,704 automated Google Tests** (including 15/15 Win32 WoW64 parity covering all 20 layer DLLs live), **`vcpkg` overlay & NuGet packaging**, and a complete per-export **Audit Manifest (`Audit/`)** hashing all **34 retail user + kernel + VTL1 + hypervisor PEs**.

- **22,331 cataloged Windows PE exports (`18,842` audited user-mode exports across `22` DLLs + `91` VTL1 IUM/SKCI + `3,398` `ntoskrnl.exe`)** — **`ntdll` (`2,523`)**, **`win32u` (`1,555`)**, and **`20` intermediate DLL layers (`14,764` exports: `14,483 / 14,747` typed = `98.21%` overall, `100.00%` of live callable exports!)** — **`18 / 20` layer DLLs have literally `0` untyped exports**, and all `264` remaining untyped entries are dead Windows shell sentinel forwarders (`263` `SHUNIMPL.*` + `1` retired `shcore.Win32CreateDirectory`)!
- **100.0% named syscalls & canonical RSDS-PDB kernel stubs (`1,991 / 1,991`)** — all **490 NT syscalls** (`2,032 / 2,032` params, **`0` `ArgN`**; 19 ICF aliases resolved to canonical `ntkrnlmp.pdb` `Nt*` stubs), all **1,501 Win32k/DXGK syscalls** (`3,637 / 3,637` params, **`0` `ArgN`**; all 12 `_0` wrapper stubs resolved directly to `dxgkrnl.sys`, `0` `_0` suffixes), and all **46 retired `win32u` failfast tombstones** (`reserved1..reservedN`), with `O(log N)` `constexpr` `FindNtSyscallBySsn()` / `FindWin32kSyscallBySsn()` and `@note Kernel stub:` across every syscall header
- **100.0% named `ntdll.dll` non-syscalls, internals & global variables** — all **1,534 exported non-syscall routines** (`4,034 / 4,034` params, **`0` `ArgN`**, `613` linked to kernel `Nt*` syscall paths), all **2,781 non-exported internal routines** (`NtDllInternals.h`, **`0` `sub_*`/`nullsub_*`**, covering 100% of executable `ntdll.pdb` `S_PUB32` symbols), and all **1,520 global variables** (`NtDllGlobals.h`, **`0` unnamed**: `9` PE exports + `868` non-exported `ntdll.pdb` globals + `643` resolved static & PDB-struct interior fields, plus `1,195` archived `??_C@_*` pooled string literals) — **`0` noisy error-path SSA names** and **`0` Win16 `lp*` Hungarian parameter prefixes** across all headers
- **Ring -1 Hyper-V hypercalls & typed TLFS structs (`NtHypercalls.h`)** — catalogs all **221 active hypercalls** (`306` slots) across `hvix64.exe` (Intel VMX) & `hvax64.exe` (AMD SVM) with **`0` Intel/AMD ABI diffs**, **`213 / 221` (`96.4%`) named** via a 5-binary instruction-level PDB call-site oracle (`winhvr.pdb`: `103` incl. `0x00C2 HvCallDispatchVp`, `ntoskrnl`: `48` incl. `0x00EE HvCallUpdatePerformanceStateCountersForLp` via `EtwTraceHvHypercall`, Microsoft TLFS: `43`, `securekernel`: `12`, `vid.pdb`: `4`, `winhv.pdb`: `3`, plus `8` honest `HvCallSlot_0xXXXX`), **`7` extended `vid.sys` hypercalls (`0x8000`–`0x8006`)**, **`110` typed `HvInput*`/`HvOutput*` structs** locked by **`133` `static_assert` proofs**, `HvStatusCode` + `constexpr HvStatusToString()`, bit-exact `HvCallInputControl`/`HvCallResultValue` codecs, and `O(log N)` binary search
- **VTL1 secure calls, IUM trustlets & SKCI (`NtSecureCalls.h`, `NtIum.h`)** — catalogs all **164 VTL1 `securekernel.exe` secure calls** (`162` `IumInvokeSecureService` switch cases + `2` edge-only IDs; `160` named via `Vsl*`/`Sk*` PDB symbols), **62 / 62 PDB-verified VTL1 syscalls** (`IumpCompactServiceTable`), **`VslSecureCallPacket` (`0x68` B)** + PDB crash structs (`KsecureFaultInformation`, `SkCrashModule`, `SkCrashStackFrame`, **`17` `static_assert`s**), and **`91` VTL1 trustlet / SKCI exports** (`iumdll.dll` `25` syscalls `0x08000000`–`0x08000018`, `25/25` `securekernel.pdb`-verified; `iumbase.dll` `37`; `iumcrypt.dll` `10` with typed `TFn*`; `skci.dll` `19`)
- **Macro-free C++23 ergonomics (`_KERNEL_MODE`-safe & module-exported)** — **`O(log N)` `constexpr NtStatusToString()`** over all **`2,974`** unique official `NTSTATUS` codes (`kNtStatusNames`), `IsNtSuccess`/`IsNtInformational`/`IsNtWarning`/`IsNtError`/`NtStatusSeverity`/`NtStatusFacility`/`NtStatusCodePart`, `HvStatusToString()`, `MakeUnicodeString`/`UnicodeStringToView`/`MakeAnsiString`/`AnsiStringToView`/`MakeObjectAttributes` (zero `const_cast`), `UniqueNtHandle` RAII wrapper, and `IsRetiredForwarder()`
- **Kernel-mode (`_KERNEL_MODE`), `ntoskrnl.exe` catalog & multi-build drift (`58` native headers)** — `WindowsKernelNative.h` + zero-`<Windows.h>` `_KERNEL_MODE` POD fallbacks in `NtCommon.h` (compile-verified via `Validate_Native_KernelMode.cpp`), **`NtKernelExports.h`** (`3,398` `ntoskrnl.exe` exports: `3,320` functions, `78` data, `3,325` PDB-verified, `+11/-0` vs `26100`), **`NtBuildDrift.h`** (real `24H2 10.0.26100.6584 -> 26H2 10.0.26340.10032` SSN/export drift + honest ARM64 SDK COFF `.lib` parity: `18,262 / 18,273` = `99.94%` across `18` SDK libs, zero fabricated ARM64 runtime SSNs), **`128`** official `enum class` types (`NtEnums.h`), **`1,547`** layout-verified x64 structures with **`9,530` compile-time `sizeof`/`offsetof` `static_assert` proofs**, `2,974` `NTSTATUS` codes (`NtStatusCodes.h`), and `212` `constexpr` NT flags (`NtConstants.h`)
- **25 composable ISO C++23 named modules** (`import cbnt;`) with **zero Win32 preprocessor macro leakage** — verified live via `modules.Tests.exe` across Native, ergonomics, Ring -1, VTL1, IUM, kernel, drift, and all 20 layer DLL modules
- **Header-only drop-in mode + `vcpkg` overlay & NuGet** — `#include <CBNT.h>`, `<Native/WindowsNative.h>`, `<Native/WindowsKernelNative.h>`, `<Layers/WindowsLayers.h>`, `ports/cbnt/` (`--overlay-ports=ports`), and `Packaging/cbnt.nuspec` — no `.lib` linking required
- **100% genuine clean-room provenance (`0` third-party headers)** — built exclusively from official Windows 11 SDK `10.0.26100.0` (`um/`, `shared/`, `ucrt/`), MSVC `14.52`, `MicrosoftDocs/win32`, **50 RSDS-matched Build `10.0.26340.10032` Microsoft public PDB TPI/IPI streams** + Hyper-V driver PDBs (`winhvr`, `winhv`, `vid`, `vmbus`, `vmbkmclr`, `hvservice`) + **34 SysWOW64 binary/PDB stack oracles**, **x86 COFF `.lib` import records**, `KiArgumentTable`/`W32pArgumentTable`, `wow64.pdb` thunks, and strict Rule-0 anonymous-parameter SSA taint & binary body invariants
- **Per-function & per-parameter Audit Manifest** — see [`Audit/AUDIT_REPORT.md`](Audit/AUDIT_REPORT.md), [`Audit/cbnt_audit_summary.json`](Audit/cbnt_audit_summary.json), and [`Audit/cbnt_audit_manifest.json.gz`](Audit/cbnt_audit_manifest.json.gz) covering all `18,842 / 18,842` user-mode exports with **34 retail PE SHA-256 hashes** & **50 PDB RSDS GUIDs**
- **7-layer formal ABI verification** — `0` SysWOW64 `ret imm16` mismatches, `0` `w*.pdb` `S_PUB32` mismatches (`3,479` checked), `0` Win11 SDK x86 `.lib` mismatches (`10,304` checked; 3 verified retail-diff exemptions), `0` kernel `KiArgumentTable`/`W32pArgumentTable` mismatches, **`7,294` dual-arch MSVC C++23 compiler AST `static_assert`s** across **all 20 layer DLLs + `ntdll`** (`Tests/layers/SdkAbiProofTests.cpp` compiled on both x64 and Win32: `4,760` Win32 SDK + `451` UCRT `decltype(&::Sym)`, `516` cross-DLL forwarders, `1,060` `_o_*` aliases, `490` `Nt==Zw`, `17` native `Etw*`), **`14,483` dual-arch arity/oracle `static_assert`s** (`LayerCoexistenceAndAbiTests.cpp`), raw x64 PE `.text` `XMM0..3` float ABI verification, and `0` binary body deref/write/width invariant violations
- **Opt-in self-updating GTests** — strict fail-on-drift by default; pass `--update-tests` (or `--update-dry-run` / `CBNT_UPDATE_TESTS=1` / `python Tools\update_gtest_baselines.py --rebuild`) to automatically detect and atomically patch drifted contract rows when Windows updates shift behavior
- **Native Visual Studio MSBuild solution (`CBNT.sln`, 19 projects)** — zero `CMakeLists.txt`, bundled GoogleTest
- **Companion interactive call-graph & reference site:** <https://windows.cameronbabcock.net/>

> **Reference Baseline:** Windows 11 Build `10.0.26340.10032` (26H2, x64) | **Live-Calibrated Host:** Windows `10.0.26100.6584` (x64 & Win32/WoW64)
>
> **Minimum Toolset:** MSVC `/std:c++latest /W4 /WX /permissive-` — verified on **Visual Studio 2026 (`v145` / MSVC `14.52+`)** with **Windows 11 SDK `10.0.26100.0`**.

---

## Quick Start

### Option 1 — ISO C++23 Named Modules *(Recommended)*

Add a `<ProjectReference>` to `Projects\CBNT.Modules\CBNT.Modules.vcxproj` (or set `<CbNtEnableModules>true</CbNtEnableModules>` and import `Build\CBNT.Consume.props`):

```cpp
import cbnt; // All 18,842 user-mode exports + Ring -1, VTL1, IUM, ntoskrnl & drift — zero macro leakage!

#include <array>
#include <cstdint>

void Example()
{
    // Live OS build info via ntdll!RtlGetVersion (no ntdll.lib needed)
    const auto os = CbNt::Native::QueryLiveOsBuildInfo();

    // Undocumented intermediate layer helper (kernelbase!BaseGetNamedObjectDirectory)
    void* namedObjDir = nullptr;
    if (const auto st = CbNt::Layers::KernelBase::InvokeBaseGetNamedObjectDirectory(&namedObjDir);
        st.has_value() && *st >= 0)
    {
        // Note: process-global cached handle; do NOT close.
    }

    // Ring -1 Hyper-V hypercall codec & catalog lookup (compile-time verified)
    constexpr auto ctl = CbNt::Native::HvCallInputControl::Make(0x0011U, true, 0U, 0U);
    const auto* hv = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByName("HvCallMapVpStatePage");
    static_cast<void>(ctl);
    static_cast<void>(hv);

    // Standard Win32 / CNG call with std::expected error reporting
    std::array<std::uint8_t, 32U> entropy{};
    static_cast<void>(CbNt::Layers::BCrypt::InvokeBCryptGenRandom(nullptr, entropy.data(), 32U, 2U));
}
```

Or import individual DLL modules to keep translation units minimal (**25 modules** total):

| Umbrella / Core | Core 10 Layer Modules | Extended 10 Layer Modules |
| --- | --- | --- |
| `cbnt` *(all 22 DLLs)* | `cbnt.kernelbase`, `cbnt.kernel32`, `cbnt.user32`, `cbnt.advapi32`, `cbnt.sechost` | `cbnt.rpcrt4`, `cbnt.combase`, `cbnt.ncrypt`, `cbnt.dbghelp`, `cbnt.gdi32full` |
| `cbnt.core`, `cbnt.native`, `cbnt.layers.core`, `cbnt.layers` | `cbnt.bcrypt`, `cbnt.crypt32`, `cbnt.ole32`, `cbnt.ucrtbase`, `cbnt.ws2_32` | `cbnt.cfgmgr32`, `cbnt.dnsapi`, `cbnt.winhttp`, `cbnt.shlwapi`, `cbnt.shell32` |

### Option 2 — Header-Only Library (Zero Build Step)

Import `Build\CBNT.Consume.props` (or add `Include\` to `AdditionalIncludeDirectories`):

```cpp
#include <Native/WindowsNative.h>        // 100% ntdll (2,523) + win32u (1,555) + Ring -1 / VTL1 / IUM / drift
#include <Native/WindowsKernelNative.h>  // _KERNEL_MODE-safe types, enums, status codes, hypercalls & ntoskrnl catalog
#include <Layers/WindowsLayers.h>        // 100% of 20 above-ntdll DLLs (14,764 exports)
#include <CBNT.h>                        // Curated high-level wrappers
```

`Include\Native\` is also **standalone-relocatable** — add `Include\Native\` directly to your include path and `#include <WindowsNative.h>`.

### Option 3 — `vcpkg` Overlay Port or NuGet Package

```bat
REM Install headers, C++23 module interfaces & audit manifest via vcpkg local overlay
vcpkg install cbnt --overlay-ports=path\to\CBNT\ports

REM Or pack a native MSBuild NuGet package
nuget pack Packaging\cbnt.nuspec
```

*(Note: `ports/cbnt/portfile.cmake` is strictly a vcpkg file-copy overlay; CBNT builds natively via Visual Studio MSBuild `CBNT.sln` with zero `CMakeLists.txt`.)*

---

## Design & ABI Safety Guarantees

- **Zero unverified signature guesses:** Every `__stdcall`/`__fastcall` above-`ntdll` signature is checked against the 32-bit SysWOW64 binary stack-cleanup oracle (**`34`** system DLL oracles), `w*.pdb` `S_PUB32` decorated symbols (`3,479` checked, **`0`** mismatches), and Win11 SDK x86 COFF `.lib`s (`10,304` checked, **`0`** mismatches, with 3 verified retail-diff exemptions: `user32!EditWndProc`, `ole32!PropVariantChangeType`, and `dnsapi!DnsConnectionDeletePolicyEntriesPrivate` [`ret 8` on retail Win11 vs legacy `@16` in `.lib`]; **`12,069`** oracle-verified, **`0`** SDK mismatches). Bare x86 `ret` (`0xC3`) without PDB `_Name@0` is classified as ambiguous so `__cdecl` CRT exports are never misclassified as 0-arg `__stdcall`.
- **Exact compiler AST & alias ABI:** `Tests/layers/SdkAbiProofTests.cpp` enforces **`7,294` compile-time `static_assert(AbiCompatibleFn<...>)` proofs** across **all 20 layer DLLs + `ntdll`** directly against Microsoft's own Windows 11 SDK & UCRT compiler AST (`4,760` Win32 SDK + `451` UCRT `decltype(&::Sym)`, `516` cross-DLL forwarders, `1,060` OneCore `_o_*` aliases, `490` native `Nt==Zw`, `17` native `Etw*`) on **both `x64` and `Win32`**, paired with **`14,483` dual-arch `FnTraits` arity/oracle proofs** in `LayerCoexistenceAndAbiTests.cpp`. **`100.00%` of live callable exports across all 20 layer DLLs (`14,483 / 14,483`) are typed** (`18/20` DLLs have `0` untyped); the only `264` untyped entries are intentionally absent retired shell sentinel forwarders (`263` `SHUNIMPL.*` + `1` `shcore.Win32CreateDirectory`, detectable via `CbNt::Layers::IsRetiredForwarder`).
- **Strong Windows handle types:** Preserves distinct `<Windows.h>` `DECLARE_HANDLE` types (`HWND`, `HKEY`, `SC_HANDLE`, `HDC`, `HMENU`, `DPI_AWARENESS_CONTEXT`, DDE handles, etc.) instead of interchangeable `void*`.
- **Lock-free cached dynamic resolution:** Uses `std::expected`, pins loaded system modules with `GET_MODULE_HANDLE_EX_FLAG_PIN`, and preserves the caller's `GetLastError()` across lazy resolution (`ScopedLastErrorPreserve`).
- **`O(log N)` `constexpr` catalog lookup:** All 20 `kExports` arrays are sorted lexicographically by `(name, ordinal)` for compile-time & runtime binary search via `CbNt::Layers::FindExportByName`.
- **Strict C++23 hygiene:** Compiles clean under `/std:c++latest /W4 /WX /permissive-`, with zero `reinterpret_cast`, zero `const_cast` (`std::bit_cast` throughout), west-`const` (`const char*`), zero tabs, and zero reserved ISO C++ `__` wrapper identifiers (`[lex.name]/3.1`).

---

## Export Coverage (`18,842` Audited User-Mode Exports / `22` DLLs + `3,489` Kernel/VTL1)

| Layer | DLL | Total Exports | Typed Wrappers | Notes |
| --- | --- | ---: | ---: | --- |
| Native | `ntdll.dll` | 2,523 | 100.0% | Incl. `490` NT/Zw syscalls, `Rtl*`, `Ldr*`, `Wnf*`, `Tp*`, `Alpc*`, `Ordinal_8`, `9` data exports |
| Native | `win32u.dll` | 1,555 | 100.0% | `1,501` Win32k/DXGK syscalls, `7` `ABI_Get_*`, `46` retired tombstones, `1` data export |
| Core Layer | `kernelbase.dll` | 2,037 | 2,035 / 2,035 (**100.0%**) | `1,990` semantic + `45` guarded oracle slot, `2` data, **`0` untyped** |
| Core Layer | `kernel32.dll` | 1,698 | 1,698 / 1,698 (**100.0%**) | `1,656` semantic + `42` guarded oracle slot, **`0` untyped** |
| Core Layer | `user32.dll` | 1,211 | 1,209 / 1,209 (**100.0%**) | `1,150` semantic + `59` guarded oracle slot, `2` data, **`0` untyped** |
| Core Layer | `advapi32.dll` | 854 | 854 / 854 (**100.0%**) | `827` semantic + `27` guarded oracle slot, **`0` untyped** |
| Core Layer | `sechost.dll` | 246 | 246 / 246 (**100.0%**) | `239` semantic + `7` guarded oracle slot, **`0` untyped** |
| Core Layer | `bcrypt.dll` | 60 | 60 / 60 (**100.0%**) | `59` semantic + `1` guarded oracle slot, **`0` untyped** |
| Core Layer | `crypt32.dll` | 307 | 307 / 307 (**100.0%**) | `301` semantic + `6` guarded oracle slot, **`0` untyped** |
| Core Layer | `ole32.dll` | 557 | 557 / 557 (**100.0%**) | `547` semantic + `10` guarded oracle slot, **`0` untyped** |
| Core Layer | `ucrtbase.dll` | 2,484 | 2,481 / 2,481 (**100.0%**) | `2,481` semantic (`0` slot, **`0` untyped** — incl. `CrtComplex`), `3` data |
| Core Layer | `ws2_32.dll` | 196 | 196 / 196 (**100.0%**) | `191` semantic + `5` guarded oracle slot, **`0` untyped** |
| Extended Layer | `rpcrt4.dll` | 557 | 549 / 549 (**100.0%**) | `539` semantic + `10` guarded oracle slot, `8` data, **`0` untyped** |
| Extended Layer | `combase.dll` | 608 | 607 / 607 (**100.0%**) | `592` semantic + `15` guarded oracle slot, `1` data (`#183`), **`0` untyped** |
| Extended Layer | `ncrypt.dll` | 162 | 162 / 162 (**100.0%**) | `139` semantic + `23` guarded oracle slot, **`0` untyped** |
| Extended Layer | `dbghelp.dll` | 268 | 268 / 268 (**100.0%**) | `240` semantic + `28` guarded oracle slot, **`0` untyped** |
| Extended Layer | `gdi32full.dll` | 1,017 | 1,017 / 1,017 (**100.0%**) | `872` semantic + `145` guarded oracle slot, **`0` untyped** |
| Extended Layer | `cfgmgr32.dll` | 283 | 283 / 283 (**100.0%**) | `279` semantic + `4` guarded oracle slot, **`0` untyped** |
| Extended Layer | `dnsapi.dll` | 353 | 352 / 352 (**100.0%**) | `209` semantic + `143` guarded oracle slot (`12` `__fastcall`), `1` data, **`0` untyped** |
| Extended Layer | `winhttp.dll` | 92 | 92 / 92 (**100.0%**) | `85` semantic + `7` guarded oracle slot, **`0` untyped** |
| Extended Layer | `shlwapi.dll` | 931 | 807 / 807 live *(86.7% raw)* | `749` semantic + `58` guarded oracle slot, `124` retired `SHUNIMPL.*` |
| Extended Layer | `shell32.dll` | 843 | 703 / 703 live *(83.4% raw)* | `641` semantic + `62` guarded oracle slot, `140` retired (`139` `SHUNIMPL.*` + `1` `shcore`) |
| **User-Mode Total** | **22 DLLs** | **18,842** | **14,483 / 14,483 live** *(100.0% live; 98.21% raw)* + **4,078** *(native)* | **18/20 DLLs `0` untyped**; `13,786` semantic + `697` slot (`core 10`: `565 -> 202`), `17` data, `264` retired sentinels, `794` forwarders |
| VTL1 / IUM / SKCI | `iumdll`, `iumbase`, `iumcrypt`, `skci` | 91 | Catalog + `IumCrypt` `TFn*` | `25` VTL1 trustlet SSNs `0x08000000`–`0x08000018` (`25/25` `securekernel.pdb`-verified) |
| Kernel | `ntoskrnl.exe` | 3,398 | Export Catalog | `3,320` functions + `78` data, `3,325` PDB-verified (`+11/-0` vs `26100`) |
| **Grand Total** | **27 PE Binaries** | **22,331** | — | Plus `221` + `7` Ring -1 hypercalls, `164` VTL1 secure calls & `62` VTL1 syscalls |

---

## Build, Test & Cross-Version Baseline Diffing

Open **`CBNT.sln`** in Visual Studio 2026 (`Release | x64` or `Debug | x64`, `Ctrl+Shift+B`), or run from command line:

```bat
REM Build all 19 native MSBuild projects (x64)
MSBuild CBNT.sln /p:Configuration=Release /p:Platform=x64 /m

REM Verify Win32 (x86) compilation
MSBuild Tests\layers\layers.Tests.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
MSBuild Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj /p:Configuration=Release /p:Platform=Win32 /m

REM Run 3-tier automated test suites & export live OS snapshots
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=light --strict-no-skip
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=deep --strict-no-skip
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --gtest_brief=1 --export-baseline=layers_live.json
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=light --export-baseline=native_live.json
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --gtest_brief=1
Artifacts\Binaries\x64\Release\modules.Tests.exe

REM Diff captured JSON snapshots across Windows builds (pure Python stdlib)
python Tools\diff_api_baselines.py native_live.json --vs-ref-26340
python Tools\diff_api_baselines.py layers_win11_24h2.json layers_win11_26h2.json --fail-on-regressions

REM Opt-in auto-update when a Windows update introduces behavioral differences
REM (strict fail-on-drift remains the default unless explicitly requested!)
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --update-dry-run
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --update-tests
python Tools\update_gtest_baselines.py --dry-run
python Tools\update_gtest_baselines.py --rebuild
```

### Clean-Room Provenance Breakdown (Zero Third-Party NT Headers)

| Surface | Count | Official Win11 SDK | Microsoft PDB TPI/IPI | Binary / Kernel / Wow64 Inference | Manual Binary Audit | SysWOW64 / `sa` Mismatches | Third-Party Headers |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| NT syscalls (`KiServiceTable`) | **490** | `16` | `1` + `490/490` `ntkrnlmp.pdb` stubs (`19` ICF resolved) | `462` (`185` wow64+kernel, `277` kernel) — **100.0% named (`2,032/2,032`, `0` `ArgN`)** | `11` | **0** | **0** |
| `ntdll.dll` exports | **2,523** | `218` (`57` SDK + `161` UCRT/VCRT) | `82` (`LF_FUNC_ID`) | `1,092` (+ `980` Nt/Zw + `9` data) — **100.0% named (`4,034/4,034`, `0` `ArgN`, `613` kernel paths)** | `142` | **0** | **0** |
| `ntdll.dll` internal routines (`NtDllInternals.h`) | **2,781** | — | `2,357` `ntdll.pdb` `S_PUB32` (`100%` of `4,917` exec symbols) | `424` FPO/module symbols + `2` `.text` byte-verified `_RetPad` tails — **100.0% named (`0` `sub_*`/`nullsub_*`)** | — | — | **0** |
| `ntdll.dll` global variables (`NtDllGlobals.h`) | **1,520** | `9` PE exports + SDK GUID DB | `876` non-string `ntdll.pdb` globals (`+1,195` `??_C@` strings) | `643` resolved static & PDB-struct interior fields (`168` interior, `26` `UNICODE_STRING`, `16` SIMD, `3` TLG) — **100.0% named (`0` unnamed)** | — | — | **0** |
| Win32k/DXGK syscalls (`W32pServiceTable`) | **1,501** | `546` (`d3dkmthk`/`WinUser`/`wingdi`) | `1,501/1,501` PDB/export stubs (`12` `_0` resolved) + C++ PDB | `898` (`wow64win` + C++ callers + body roles) — **100.0% named (`3,637/3,637`, `0` `ArgN`)** | `57` | **0** | **0** |
| Hyper-V Ring -1 hypercalls (`NtHypercalls.h`) | **221** + **7** ext | `43` Microsoft TLFS + **`110` structs (`133` asserts)** | `170` 5-binary PDB callers (`103` `winhvr`, `48` `ntoskrnl`, `12` `securekernel`, `4` `vid`, `3` `winhv`) | `8` honest `HvCallSlot_0xXXXX` (`hvix64` & `hvax64`, **`0` Intel/AMD diffs**) | — | **0** | **0** |
| VTL1 secure calls + syscalls (`NtSecureCalls.h`) | **164** + **62** | — | `160` `Vsl*`/`Sk*` PDB + `62/62` `securekernel.pdb` (`17` struct asserts) | `4` empty uncalled `IumInvokeSecureService` cases | — | **0** | **0** |
| VTL1 IUM trustlet / SKCI (`NtIum.h`) | **91** | `10` `IumCrypt` 1:1 `wincrypt` | `25/25` `iumdll` SSNs + `37` `iumbase` + `10` `iumcrypt` + `18/19` `skci` | `1` unexported-PDB `skci` PE export | — | **0** | **0** |
| `ntoskrnl.exe` exports (`NtKernelExports.h`) | **3,398** | — | `3,325` `ntkrnlmp.pdb` verified (`3,320` func, `78` data) | `73` PE export directory entries (`+11/-0` vs `26100`) | — | — | **0** |
| Above-NTDLL 20 DLL layers | **14,764** | `8,171` SDK/UCRT (`+967` `_o_*`) | `490` (`LF_FUNC_ID` + C++ PDB) | `4,557` (cross-DLL / decomp / forwarder / oracle slot) + `17` data + `264` retired sentinels | `298` | **0** | **0** |
| `NtStatusCodes.h` + `NtConstants.h` | **3,186** | `2,974` status + `212` `constexpr` flags | — | — | — | — | **0** |
| `NtEnums.h` + Struct Headers (`5` files) | **128** enums / **1,547** structs | Official WinSDK enums | **`50` RSDS PDBs** (`441` in `NtInfoStructs.h`, `1,002` in `NtRuntimeStructs.h` — **`9,530` asserts**) | `1` (`DebugObjectInformationClass` binary audit) | — | — | **0** |

### Honest Live Test Accounting (Windows `10.0.26100.6584`, x64)

CBNT never hides unexecuted or cross-build-drifted checks behind silent green passes — excluded exports verify live PE presence and compile-time ABI assertions, then call `GTEST_SKIP()`. On OS builds other than the calibrated baseline (`26100`), behavioral differences are recorded under `"behavioral_drifts"` in `--export-baseline` JSON and reported via `GTEST_SKIP()` (or hard failures with `--strict-cross-build`).

| Suite | Registered GTests | Live-Invoked PASS | Honest `GTEST_SKIP()` | Failed |
| --- | ---: | ---: | ---: | ---: |
| `native.Tests.exe --mode=all` | **10,922** | **8,660** | **2,262** | **0** |
| `layers.Tests.exe --mode=all` | **10,735** | **2,574** (`15` Tier 1 + `1,070` Tier 3 + `1,489` Tier 2) | **8,161** (`8,130` PE/ABI-only + `31` Build-26340) | **0** |
| `modules.Tests.exe` | **3** | **3** | **0** | **0** |
| 12 curated `<dll>.Tests.exe` | **44** | **44** | **0** | **0** |
| **Total (15 executables)** | **21,704** | **11,281** | **10,423** | **0** |

`Win32` (`Release|Win32`) also compiles cleanly (`0` errors/warnings, including all **`7,294`** x86 compiler AST proofs in `SdkAbiProofTests.cpp` and all **`14,483`** arity proofs in `LayerCoexistenceAndAbiTests.cpp`) and passes **`15/15` (`100%`)** WoW64 live `Light_*` tests across **all 20 layer DLLs** (`rc=0`, `0` failures).

---

## Repository Layout

```text
CBNT/
├── CBNT.sln                      # 19-project native Visual Studio MSBuild solution (zero CMakeLists.txt)
├── Directory.Build.{props,targets}
├── Build/                        # Shared MSBuild sheets + CBNT.Consume.props
├── Include/
│   ├── CBNT.h                    # Top-level curated umbrella header
│   ├── CBNT/Common.h             # Core macros, std::expected helpers, RAII resolvers
│   ├── Native/                   # 58 standalone-relocatable headers (ntdll, win32u, internals, globals, hypercalls, secure calls, IUM, ntoskrnl, drift, _KERNEL_MODE)
│   ├── Layers/                   # 20 intermediate DLL headers (14,764 exports) + LayerCommon.h + WindowsLayers.h
│   ├── Modules/                  # 25 ISO C++23 named module interfaces (cbnt*.ixx)
│   └── <dll>.h                   # 12 curated per-DLL wrapper headers
├── Projects/                     # CBNT.Modules, CBNT.Headers, CBNT.HeaderValidation (incl. _KERNEL_MODE check)
├── Tests/                        # native/, layers/, modules/, Common/, + 12 <dll>/ GTest suites
├── ThirdParty/googletest/        # Bundled GoogleTest (BSD-3-Clause, native MSBuild)
├── ports/cbnt/                   # vcpkg header & C++23 module source overlay (vcpkg.json + portfile.cmake)
├── Packaging/cbnt.nuspec         # Native MSBuild NuGet package specification
├── Tools/
│   ├── diff_api_baselines.py     # Pure-stdlib cross-version baseline differ
│   └── update_gtest_baselines.py # Opt-in GTest auto-updater, report generator & MSBuild verifier
├── Audit/
│   ├── AUDIT_REPORT.md           # Full clean-room provenance & 7-layer formal verification report
│   ├── cbnt_audit_summary.json   # Summary counts, 34 PE SHA-256 hashes & 50 PDB RSDS GUIDs
│   └── cbnt_audit_manifest.json.gz # Complete 18,842-export per-parameter evidence ledger
└── Documentation/SDK_Guide.md    # Extended consumption guide & tradeoffs
```

## Documentation & Policies

- [Documentation/SDK_Guide.md](Documentation/SDK_Guide.md) — Detailed per-DLL breakdown, consumption patterns, cross-build drift modes, and honest tradeoffs
- [CONTRIBUTING.md](CONTRIBUTING.md) — Coding standards, MSBuild policy, and verification checklist
- [SECURITY.md](SECURITY.md) — Responsible disclosure and MSRC coordination
- [NOTICE.md](NOTICE.md) — Third-party notices (bundled GoogleTest BSD-3-Clause)
- Interactive Explorer: <https://windows.cameronbabcock.net/>

Copyright &copy; 2026 [Cameron Babcock](https://cameronbabcock.net/). See [NOTICE.md](NOTICE.md) for third-party license attribution.
