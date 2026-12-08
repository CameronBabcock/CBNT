# CBNT

**Windows NT + Win32 ISO C++23 named modules & header library for instant internals calls** â€” 100% clean-room generated from first-party Microsoft sources, **100.00% semantic typed across all 22 user-mode DLLs (`14,483 / 14,483` callable layer exports with `0` slot wrappers & `0` untyped + `4,078` native exports)**, **100.00% named parameters across all 22 user-mode DLLs (`51,673 / 51,673`, `0` `argN`/`paramN`, `0` anonymous)**, **100.0% named syscalls, kernel stubs, `ntdll` non-syscalls, internal routines (`2,779/2,781` PDB-verified + 2 `c3` pads) & global variables (`0` unnamed)**, **Ring -1 Hyper-V hypercalls (`NtHypercalls.h`, `218/221` named + `314` payload structs = `100.0%` coverage, `337` asserts)**, **VTL1 `securekernel.exe` secure calls (`NtSecureCalls.h`, `161/161` active implemented named + 3 retired stubs) & IUM trustlet headers (`NtIum.h`, `91/91` PDB-verified)**, **`ntoskrnl.exe` export catalog (`NtKernelExports.h`, `3,392/3,398` PDB-verified) + `_KERNEL_MODE` support (`WindowsKernelNative.h`)**, **real `24H2 -> 26H2` multi-build drift tables & ARM64 SDK parity (`NtBuildDrift.h`)**, **100.00% bottom-up clean-room reference documentation for ALL `25,566` classified functions (`65,370` parameters, `8,653` official Microsoft Learn links, `25,566 / 25,566` [100.00%] with execution modes & error classifications, `0` mangled symbols, `276/276` cross-DLL MSVC `/Zs`-verified C++23 examples, `Documentation/Reference/` + `Audit/FunctionDocs/` + `Tools/cbnt_doc.py`)**, macro-free `constexpr` ergonomics (`NtStatusToString`, `HvStatusToString`, `IsNtSuccess`, `MakeUnicodeString`, `IsRetiredForwarder`), formally verified across 7 ABI proof layers (**`8,833` dual-arch x64 + Win32 MSVC compiler AST `static_assert`s** + **`14,483` dual-arch typed arity/oracle `static_assert`s** + **`9,818` PDB layout `static_assert`s across all 5/5 struct headers** + **`354` Ring -1 / VTL1 struct `static_assert`s**, catching **`58` real ABI defects**), paired with **`45,892` automated Google Tests (`35,438` live-invoked PASS across ALL 22 user-mode DLLs + `4,385` RAII end-to-end functionally verified exports + `61` subprocess `--child-exec` isolated probes + `69` live OS enum upper-bound drift sweeps + `73/73` Win32 WoW64 parity [`34` light + `39` functional])**, **`18,842 / 18,842` (`100.00%`) Test Coverage Checklist (`Audit/TEST_COVERAGE_CHECKLIST.md`, `11,344` unique live-invoked exports [`60.21%`], `7,498` strict 8-category OS hard barriers, `0` catch-all skips)**, **`vcpkg` overlay & NuGet packaging**, and a complete per-export **Audit Manifest (`Audit/`)** hashing all **34 retail user + kernel + VTL1 + hypervisor PEs**.

- **22,331 cataloged Windows PE exports (`18,842` audited user-mode exports across `22` DLLs + `91` VTL1 IUM/SKCI + `3,398` `ntoskrnl.exe`)** â€” **`ntdll` (`2,523`)**, **`win32u` (`1,555`)**, and **`20` intermediate DLL layers (`14,764` exports: `14,483 / 14,483` callable = `100.00%` semantic typed â€” `14,353` active semantic + `130` `RetiredStubOracleVerified`, **`0` guarded oracle slot wrappers** [`697 -> 0`], **`0` untyped** across **ALL 20/20 DLLs**!)**; all `264` dead Windows shell sentinel forwarders (`263` `SHUNIMPL.*` + `1` retired `shcore.Win32CreateDirectory`) are cleanly classified as `ExportKind::RetiredForwarder` (`AbiSource::RetiredForwarder`)
- **100.00% named parameters across ALL 22 user-mode DLLs (`51,673 / 51,673`)** â€” `0` `argN`/`paramN`, `0` anonymous parameters, **`0` Win16 `lp*` prefixes across ALL `78` native & layer headers** (`903 -> 0`, locked by `test_zero_win16_lp_prefixes()`) across `490` NT syscalls (`2,032`), `1,534` `ntdll` non-syscalls (`4,034`), `1,501` Win32k/DXGK syscalls (`3,637`), and all `14,483` typed wrappers across the 20 intermediate layer DLLs (`41,970`, up from `70.13%`)
- **100.0% named syscalls & canonical RSDS-PDB kernel stubs (`1,991 / 1,991`)** â€” all **490 NT syscalls** (`19` ICF aliases resolved to canonical `ntkrnlmp.pdb` `Nt*` stubs), all **1,501 Win32k/DXGK syscalls** (`12` `_0` wrapper stubs resolved directly to `dxgkrnl.sys`, `0` `_0` suffixes), and all **46 retired `win32u` failfast tombstones** (`reserved1..reservedN`), with `O(log N)` `constexpr` `FindNtSyscallBySsn()` / `FindWin32kSyscallBySsn()` and `@note Kernel stub:` across every syscall header
- **100.0% named `ntdll.dll` non-syscalls, internals & global variables** â€” all **1,534 exported non-syscall routines** (`613` linked to kernel `Nt*` syscall paths), all **2,781 non-exported internal routines** (`NtDllInternals.h`, **`2,779 / 2,781` PDB-verified** [`100.00%` of real routines via `S_PUB32` + DBI module `S_LPROC32`/`S_GPROC32` streams, up from `84.8%`], only `2` 1-byte `c3` tail pads after `RtlFailFast2`/`RtlFailFast3`, **`0` `sub_*`/`nullsub_*`**), and all **1,520 global variables** (`NtDllGlobals.h`, **`0` unnamed**: `9` PE exports + `868` non-exported `ntdll.pdb` globals + `643` resolved static & PDB-struct interior fields, plus `1,195` archived `??_C@_*` pooled string literals)
- **Ring -1 Hyper-V hypercalls & 100% payload coverage (`NtHypercalls.h`)** â€” catalogs all **221 active hypercalls** (`306` slots) across `hvix64.exe` (Intel VMX) & `hvax64.exe` (AMD SVM) with **`0` Intel/AMD ABI diffs**, **`218 / 221` (`98.6%`; `100.0%` of first-party published/called) named** (`+0x00E5 HvCallGetVpSetFromMda`, `+0x0106 HvCallMemoryMappedIoRead`, `+0x0107 HvCallMemoryMappedIoWrite`, `+0x010A HvCallSetPartitionPropertyEx`, `+0x010F HvCallDisableHypEx`; `3` unpublished slots kept honestly as `HvCallSlot_0x009E/0x00F5/0x00FF`), **`7` extended `vid.sys` hypercalls (`0x8000`â€“`0x8006`)**, **`314` unique `HvInput*`/`HvOutput*` payload structs** (`117` field-typed + `197` dispatch-table width-locked opaque = **`221/221 = 100.00%` coverage**, locked by **`337` `static_assert` proofs**), `HvStatusCode` + `constexpr HvStatusToString()`, bit-exact `HvCallInputControl`/`HvCallResultValue` codecs, and `O(log N)` binary search
- **VTL1 secure calls, IUM trustlets & SKCI (`NtSecureCalls.h`, `NtIum.h`)** â€” catalogs all **164 VTL1 `securekernel.exe` secure calls** (`161 / 161 = 100.00%` of active implemented calls named, incl. `0x000E SecureCallGetSecureContext`, + `3` binary-verified 2-instruction retired stubs: `0x0036` `STATUS_NOT_SUPPORTED`, `0x0051`/`0x0052` `STATUS_NOT_IMPLEMENTED`), **62 / 62 PDB-verified VTL1 syscalls** (`IumpCompactServiceTable`), **`VslSecureCallPacket` (`0x68` B)** + PDB crash structs (**`17` `static_assert`s**), and **`91 / 91` (`100.00%` PDB-verified!) VTL1 trustlet / SKCI exports** (`iumdll.dll` `25` syscalls `0x08000000`â€“`0x08000018`, `iumbase.dll` `37`, `iumcrypt.dll` `10` with typed `TFn*`, `skci.dll` `19` with `0` missing arities)
- **Macro-free C++23 ergonomics (`_KERNEL_MODE`-safe & module-exported)** â€” **`O(log N)` `constexpr NtStatusToString()`** over all **`2,974`** unique official `NTSTATUS` codes (`kNtStatusNames`), `IsNtSuccess`/`IsNtInformational`/`IsNtWarning`/`IsNtError`/`NtStatusSeverity`/`NtStatusFacility`/`NtStatusCodePart`, `HvStatusToString()`, `MakeUnicodeString`/`UnicodeStringToView`/`MakeAnsiString`/`AnsiStringToView`/`MakeObjectAttributes` (zero `const_cast`), `UniqueNtHandle` RAII wrapper, and `IsRetiredForwarder()`
- **Kernel-mode (`_KERNEL_MODE`), `ntoskrnl.exe` catalog & multi-build drift (`60` native files)** â€” `WindowsKernelNative.h` + zero-`<Windows.h>` `_KERNEL_MODE` POD fallbacks in `NtCommon.h` (compile-verified via `Validate_Native_KernelMode.cpp`), **`NtKernelExports.h`** (`3,398` `ntoskrnl.exe` exports: `3,320` functions, `78` data, **`3,392 / 3,398` = `99.82%` PDB-verified [`100.00%` of symbol-bearing exports; `+67` ICF/def aliases, only `6` stripped Microsoft ClipSP/SPP licensing exports]**, `+11/-0` vs `26100`), **`NtBuildDrift.h`** (real `24H2 10.0.26100.6584 -> 26H2 10.0.26340.10032` SSN/export drift + honest ARM64 SDK COFF `.lib` parity: `18,262 / 18,273` = `99.94%` across `18` SDK libs â€” all 11 diffs are x64-only hardware/CET/XSAVE/ARM64EC/SEH APIs), **`128`** official `enum class` types (`NtEnums.h`), **`1,547`** layout-verified x64 structures across **all 5/5 struct headers** (incl. `287` new asserts in `NtKernelStructs.h`) with **`9,818` compile-time `sizeof`/`offsetof` `static_assert` proofs**, `2,974` `NTSTATUS` codes (`NtStatusCodes.h`), and `212` `constexpr` NT flags (`NtConstants.h`)
- **25 composable ISO C++23 named modules** (`import cbnt;`) with **zero Win32 preprocessor macro leakage** â€” verified live via `modules.Tests.exe` across Native, ergonomics, Ring -1, VTL1, IUM, kernel, drift, and all 20 layer DLL modules
- **Header-only drop-in mode + `vcpkg` overlay & NuGet** â€” `#include <CBNT.h>`, `<Native/WindowsNative.h>`, `<Native/WindowsKernelNative.h>`, `<Layers/WindowsLayers.h>`, `ports/cbnt/` (`--overlay-ports=ports`), and `Packaging/cbnt.nuspec` â€” no `.lib` linking required
- **100% genuine clean-room provenance (`0` third-party headers)** â€” built exclusively from official Windows 11 SDK `10.0.26100.0` (`um/`, `shared/`, `ucrt/`), MSVC `14.52`, `MicrosoftDocs/win32`, **50 RSDS-matched Build `10.0.26340.10032` Microsoft public PDB TPI/IPI & DBI module streams** + Hyper-V driver PDBs + **34 SysWOW64 binary/PDB stack oracles**, **x86 COFF `.lib` import records**, `KiArgumentTable`/`W32pArgumentTable`, `wow64.pdb` thunks, and strict Rule-0 anonymous-parameter SSA taint & binary body invariants
- **Per-function & per-parameter Audit Manifest** â€” see [`Audit/AUDIT_REPORT.md`](Audit/AUDIT_REPORT.md), [`Audit/cbnt_audit_summary.json`](Audit/cbnt_audit_summary.json), and [`Audit/cbnt_audit_manifest.json.gz`](Audit/cbnt_audit_manifest.json.gz) covering all `18,842 / 18,842` user-mode exports with **34 retail PE SHA-256 hashes** & **50 PDB RSDS GUIDs**
- **7-layer formal ABI verification** â€” `0` SysWOW64 `ret imm16` mismatches, `0` `w*.pdb` `S_PUB32` mismatches (`3,479` checked), `0` Win11 SDK x86 `.lib` mismatches (`10,304` checked; 3 verified retail-diff exemptions), `0` kernel `KiArgumentTable`/`W32pArgumentTable` mismatches, **`8,833` dual-arch MSVC C++23 compiler AST `static_assert`s** across **all 20 layer DLLs + `ntdll`** (`Tests/layers/SdkAbiProofTests.cpp`, zero skipped, compiled on both x64 and Win32: `6,299` Win32 SDK + `451` UCRT `decltype(&::Sym)`, `516` cross-DLL forwarders, `1,060` `_o_*` aliases, `490` `Nt==Zw`, `17` native `Etw*` â€” catching **58 real ABI defects in `v0.5.0`** incl. `crypt32!CryptImportPKCS8` by-value `CryptPkcs8ImportParams`, `win32u!NtGdiAddEmbFontToDC[1]`, 24 `ntdll` x64 pointer-truncation/signature bugs [incl. `RtlTimeFieldsToTime` 16-bit `USHORT` truncation, `RtlSecondsSince1970ToTime`, `RtlIntegerToUnicodeString`, `LdrLoadDll`, `RtlNormalizeString`], and 34 `VOID -> NTSTATUS` returns [incl. `RtlStringFromGUID`]!), **`14,483` dual-arch arity/oracle `static_assert`s** (`LayerCoexistenceAndAbiTests.cpp`), raw x64 PE `.text` `XMM0..3` float ABI verification, and `0` binary body deref/write/width invariant violations
- **100.00% bottom-up clean-room function reference (`25,566` functions / `65,370` parameters / `8,653` Microsoft Learn links / `25,566` [100.00%] with execution modes & error classifications / `0` mangled symbols)** â€” browse [`Documentation/Reference/INDEX.md`](Documentation/Reference/INDEX.md) (`29` domain/DLL Markdown files ordered bottom-up from Ring -1 hypercalls [`228`], VTL1 secure calls [`226`] & IUM [`91`], `ntoskrnl` [`3,398`], NT syscalls [`980` `Nt*`/`Zw*`], `win32u` [`1,555`], `ntdll` exports [`1,543`] & internals [`2,781`], up through all 20 intermediate DLLs [`14,764`]) or query offline with `python Tools\cbnt_doc.py ReadFile` / `ntdll!LdrLoadDll` (`Audit/FunctionDocs/*.json.gz`). Every entry covers plain-English end-goal summary, internal execution modes & boundary transitions (including `KUSER_SHARED_DATA.SystemCall` `0x7FFE0308` bit 0 direct `syscall` vs `int 0x2e` dispatch on syscall stubs, plus API-Set/IAT-thunk/tail-jump/VTL1 binary resolution), per-parameter MSDN-style tables, return semantics, concrete symbolic error codes (`NTSTATUS` / Win32 / `HRESULT` / `CR_*` / `WIL`) or explicit non-failing classifications, and MSVC `/Zs`-verified C++23 examples (`276/276` cross-DLL compile proof) backed strictly by official `MicrosoftDocs/sdk-api`, `MicrosoftDocs/windows-driver-docs-ddi`, `MicrosoftDocs/win32`, and clean-room binary analysis
- **End-to-end RAII functional suites (`--mode=functional`), subsystem fixture bank & strict 8-category hard-barrier checklist** â€” reusable RAII test fixtures (`Tests/Common/TestFixtures.h`, `Tests/Common/SubsystemFixtures.h`: temp dirs/files, anon/named pipes, mailslots, sync primitives, jobs, IOCP, tokens, security descriptors, read-only SCM, loopback TCP/UDP/HTTP servers, 32-bpp DIB/GDI, `HWND_MESSAGE`, menus/accels/icons, volatile HKCU registry, extensible `--child-exec` subprocess workers) power **45 dedicated end-to-end functional GTests** (`39` `layers.Tests` + `6` `native.Tests` across all 22 user-mode DLLs, verifying exact output bytes, pixels, ciphertexts, X.509/PFX certs, HTTP/TCP/UDP payloads, COM `IStream`/`IStorage`/`HSTRING`, `DbgHelp` PE/MiniDump `"MDMP"`, PnP tree, and UCRT app/OneCore dual state). Live `EnumDriftDetector` (`Tests/Common/EnumDriftDetector.h`) sweeps **`69` NT + Win32 info-class enums** (`45` NT + `24` Win32). Full per-export tracking in [`Audit/TEST_COVERAGE_CHECKLIST.md`](Audit/TEST_COVERAGE_CHECKLIST.md): **`11,344 / 18,842` (`60.21%`)** unique live-invoked exports (`4,385` RAII functional + `61` child-isolated + multi/single calibrated) and **`7,498`** strictly audited into the 8 OS hard-barrier categories (**`0` catch-all skips**).
- **Opt-in self-updating GTests** â€” strict fail-on-drift by default; pass `--update-tests` (or `--update-dry-run` / `CBNT_UPDATE_TESTS=1` / `python Tools\update_gtest_baselines.py --rebuild`) to automatically detect and atomically patch drifted contract rows when Windows updates shift behavior
- **Native Visual Studio MSBuild solution (`CBNT.sln`, 19 projects)** â€” zero `CMakeLists.txt`, bundled GoogleTest
- **Companion interactive call-graph & reference site:** <https://windows.cameronbabcock.net/>

> **Reference Baseline:** Windows 11 Build `10.0.26340.10032` (26H2, x64) | **Live-Calibrated Host:** Windows `10.0.26100.6584` (x64 & Win32/WoW64)
>
> **Minimum Toolset:** MSVC `/std:c++latest /W4 /WX /permissive-` â€” verified on **Visual Studio 2026 (`v145` / MSVC `14.52+`)** with **Windows 11 SDK `10.0.26100.0`**.

---

## Quick Start

### Option 1 â€” ISO C++23 Named Modules *(Recommended)*

Add a `<ProjectReference>` to `Projects\CBNT.Modules\CBNT.Modules.vcxproj` (or set `<CbNtEnableModules>true</CbNtEnableModules>` and import `Build\CBNT.Consume.props`):

```cpp
import cbnt; // All 18,842 user-mode exports + Ring -1, VTL1, IUM, ntoskrnl & drift â€” zero macro leakage!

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

### Option 2 â€” Header-Only Library (Zero Build Step)

Import `Build\CBNT.Consume.props` (or add `Include\` to `AdditionalIncludeDirectories`):

```cpp
#include <Native/WindowsNative.h>        // 100% ntdll (2,523) + win32u (1,555) + Ring -1 / VTL1 / IUM / drift
#include <Native/WindowsKernelNative.h>  // _KERNEL_MODE-safe types, enums, status codes, hypercalls & ntoskrnl catalog
#include <Layers/WindowsLayers.h>        // 100% of 20 above-ntdll DLLs (14,764 exports)
#include <CBNT.h>                        // Curated high-level wrappers
```

`Include\Native\` is also **standalone-relocatable** â€” add `Include\Native\` directly to your include path and `#include <WindowsNative.h>`.

### Option 3 â€” `vcpkg` Overlay Port or NuGet Package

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
- **Exact compiler AST & alias ABI:** `Tests/layers/SdkAbiProofTests.cpp` enforces **`8,833` compile-time `static_assert(AbiCompatibleFn<...>)` proofs** across **all 20 layer DLLs + `ntdll`** directly against Microsoft's own Windows 11 SDK & UCRT compiler AST (`6,299` Win32 SDK + `451` UCRT `decltype(&::Sym)`, `516` cross-DLL forwarders, `1,060` OneCore `_o_*` aliases, `490` native `Nt==Zw`, `17` native `Etw*`, zero skipped) on **both `x64` and `Win32`**, paired with **`14,483` dual-arch `FnTraits` arity/oracle proofs** in `LayerCoexistenceAndAbiTests.cpp`. **`100.00%` of callable exports across ALL 20/20 layer DLLs (`14,483 / 14,483`) are semantically typed (`0` slot wrappers, `0` untyped!)**; the `264` retired Windows shell sentinel forwarders (`263` `SHUNIMPL.*` + `1` `shcore.Win32CreateDirectory`) are explicitly tagged `ExportKind::RetiredForwarder` (matched by `CbNt::Layers::IsRetiredForwarder`).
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
| Core Layer | `kernelbase.dll` | 2,037 | 2,035 / 2,035 (**100.0%**) | `2,027` active semantic + `8` retired stub, **`0` slot**, `2` data, **`0` untyped** |
| Core Layer | `kernel32.dll` | 1,698 | 1,698 / 1,698 (**100.0%**) | `1,695` active semantic + `3` retired stub, **`0` slot**, **`0` untyped** |
| Core Layer | `user32.dll` | 1,211 | 1,209 / 1,209 (**100.0%**) | `1,208` active semantic + `1` retired stub, **`0` slot**, `2` data, **`0` untyped** |
| Core Layer | `advapi32.dll` | 854 | 854 / 854 (**100.0%**) | `854` semantic, **`0` slot**, **`0` untyped** |
| Core Layer | `sechost.dll` | 246 | 246 / 246 (**100.0%**) | `246` semantic, **`0` slot**, **`0` untyped** |
| Core Layer | `bcrypt.dll` | 60 | 60 / 60 (**100.0%**) | `60` semantic, **`0` slot**, **`0` untyped** |
| Core Layer | `crypt32.dll` | 307 | 307 / 307 (**100.0%**) | `307` semantic, **`0` slot**, **`0` untyped** |
| Core Layer | `ole32.dll` | 557 | 557 / 557 (**100.0%**) | `557` semantic (incl. `VariantValue`), **`0` slot**, **`0` untyped** |
| Core Layer | `ucrtbase.dll` | 2,484 | 2,481 / 2,481 (**100.0%**) | `2,481` semantic (incl. `CrtComplex`), **`0` slot**, `3` data, **`0` untyped** |
| Core Layer | `ws2_32.dll` | 196 | 196 / 196 (**100.0%**) | `196` semantic, **`0` slot**, **`0` untyped** |
| Extended Layer | `rpcrt4.dll` | 557 | 549 / 549 (**100.0%**) | `549` semantic, **`0` slot**, `8` data, **`0` untyped** |
| Extended Layer | `combase.dll` | 608 | 607 / 607 (**100.0%**) | `607` semantic, **`0` slot**, `1` data (`#183`), **`0` untyped** |
| Extended Layer | `ncrypt.dll` | 162 | 162 / 162 (**100.0%**) | `162` semantic, **`0` slot**, **`0` untyped** |
| Extended Layer | `dbghelp.dll` | 268 | 268 / 268 (**100.0%**) | `268` semantic, **`0` slot**, **`0` untyped** |
| Extended Layer | `gdi32full.dll` | 1,017 | 1,017 / 1,017 (**100.0%**) | `1,017` semantic, **`0` slot**, **`0` untyped** |
| Extended Layer | `cfgmgr32.dll` | 283 | 283 / 283 (**100.0%**) | `283` semantic, **`0` slot**, **`0` untyped** |
| Extended Layer | `dnsapi.dll` | 353 | 352 / 352 (**100.0%**) | `235` active semantic + `117` 26H2 TLG retired stubs (incl. `HostAddrEntry20`), **`0` slot**, `1` data, **`0` untyped** |
| Extended Layer | `winhttp.dll` | 92 | 92 / 92 (**100.0%**) | `92` semantic, **`0` slot**, **`0` untyped** |
| Extended Layer | `shlwapi.dll` | 931 | 807 / 807 (**100.0%**) | `807` semantic, **`0` slot**, `124` `RetiredForwarder` (`SHUNIMPL.*`), **`0` untyped** |
| Extended Layer | `shell32.dll` | 843 | 703 / 703 (**100.0%**) | `702` active semantic + `1` retired stub, **`0` slot**, `140` `RetiredForwarder` (`139` `SHUNIMPL.*` + `1` `shcore`), **`0` untyped** |
| **User-Mode Total** | **22 DLLs** | **18,842** | **14,483 / 14,483** (**100.00%**) + **4,078** *(native)* | **20/20 DLLs `0` untyped & `0` slot wrappers!** `14,353` active semantic + `130` retired stubs, `17` data, `264` `RetiredForwarder`, `791` active forwarders |
| VTL1 / IUM / SKCI | `iumdll`, `iumbase`, `iumcrypt`, `skci` | 91 | **91 / 91 PDB-verified** + `IumCrypt` `TFn*` | `25` VTL1 trustlet SSNs `0x08000000`â€“`0x08000018`, `37` `iumbase`, `10` `iumcrypt`, `19` `skci` (`0` missing arities) |
| Kernel | `ntoskrnl.exe` | 3,398 | Export Catalog | `3,320` functions + `78` data, **`3,392 / 3,398` (`99.82%`) PDB-verified** (`100%` of symbol-bearing; `6` stripped licensing, `+11/-0` vs `26100`) |
| **Grand Total** | **27 PE Binaries** | **22,331** | â€” | Plus `221` + `7` Ring -1 hypercalls, `164` VTL1 secure calls & `62` VTL1 syscalls |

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
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=deep
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --gtest_brief=1 --export-baseline=layers_live.json
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=light --export-baseline=native_live.json
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --gtest_brief=1
Artifacts\Binaries\x64\Release\modules.Tests.exe

REM Query the 25,566-entry bottom-up clean-room function reference offline
python Tools\cbnt_doc.py --stats
python Tools\cbnt_doc.py kernelbase!ReadFile
python Tools\cbnt_doc.py ntdll!NtReadFile
python Tools\cbnt_doc.py --search "overlapped" --limit 10

REM Diff captured JSON snapshots across Windows builds (with enum upper-bound drift gate!)
python Tools\diff_api_baselines.py native_live.json --vs-ref-26340
python Tools\diff_api_baselines.py layers_win11_24h2.json layers_win11_26h2.json --fail-on-regressions --fail-on-enum-alerts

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
| NT syscalls (`KiServiceTable`) | **490** | `16` | `1` + `490/490` `ntkrnlmp.pdb` stubs (`19` ICF resolved) | `462` (`185` wow64+kernel, `277` kernel) â€” **100.0% named (`2,032/2,032`, `0` `ArgN`)** | `11` | **0** | **0** |
| `ntdll.dll` exports | **2,523** | `218` (`57` SDK + `161` UCRT/VCRT) | `82` (`LF_FUNC_ID`) | `1,092` (+ `980` Nt/Zw + `9` data) â€” **100.0% named (`4,034/4,034`, `0` `ArgN`, `613` kernel paths)** | `142` | **0** | **0** |
| `ntdll.dll` internal routines (`NtDllInternals.h`) | **2,781** | â€” | **`2,779`** `ntdll.pdb` (`2,357` `S_PUB32` + `422` DBI `S_LPROC32`) | `2` `.text` byte-verified 1-byte `c3` `_RetPad` tails â€” **100.0% named (`0` `sub_*`/`nullsub_*`)** | â€” | â€” | **0** |
| `ntdll.dll` global variables (`NtDllGlobals.h`) | **1,520** | `9` PE exports + SDK GUID DB | `876` non-string `ntdll.pdb` globals (`+1,195` `??_C@` strings) | `643` resolved static & PDB-struct interior fields (`168` interior, `26` `UNICODE_STRING`, `16` SIMD, `3` TLG) â€” **100.0% named (`0` unnamed)** | â€” | â€” | **0** |
| Win32k/DXGK syscalls (`W32pServiceTable`) | **1,501** | `546` (`d3dkmthk`/`WinUser`/`wingdi`) | `1,501/1,501` PDB/export stubs (`12` `_0` resolved) + C++ PDB | `898` (`wow64win` + C++ callers + body roles) â€” **100.0% named (`3,637/3,637`, `0` `ArgN`)** | `57` | **0** | **0** |
| Hyper-V Ring -1 hypercalls (`NtHypercalls.h`) | **221** + **7** ext | `48` Microsoft TLFS + **`314` structs (`337` asserts, 100% coverage)** | `170` 5-binary PDB callers (`103` `winhvr`, `48` `ntoskrnl`, `12` `securekernel`, `4` `vid`, `3` `winhv`) | `3` unpublished `HvCallSlot_0x009E/0x00F5/0x00FF` (`hvix64` & `hvax64`, **`0` Intel/AMD diffs**) | â€” | **0** | **0** |
| VTL1 secure calls + syscalls (`NtSecureCalls.h`) | **164** + **62** | â€” | **`161/161`** active `Vsl*`/`Sk*` PDB + `62/62` `securekernel.pdb` (`17` struct asserts) | `3` 2-instruction retired stubs (`0x0036`, `0x0051`, `0x0052`) | â€” | **0** | **0** |
| VTL1 IUM trustlet / SKCI (`NtIum.h`) | **91** | `10` `IumCrypt` 1:1 `wincrypt` | **`91/91`** (`25` `iumdll` SSNs + `37` `iumbase` + `10` `iumcrypt` + `19` `skci`) | **`0` missing PDB / `0` missing arities** | â€” | **0** | **0** |
| `ntoskrnl.exe` exports (`NtKernelExports.h`) | **3,398** | â€” | **`3,392`** `ntkrnlmp.pdb` verified (`+67` ICF/def aliases; `3,320` func, `78` data) | `6` stripped Microsoft ClipSP/SPP licensing exports (`+11/-0` vs `26100`) | â€” | â€” | **0** |
| Above-NTDLL 20 DLL layers | **14,764** | `8,244` SDK/UCRT (`+967` `_o_*`) | `491` (`LF_FUNC_ID` + C++ PDB) | `4,243` (cross-DLL / decomp / forwarder / `130` retired stubs; **`0` slot**) + `17` data + `264` `RetiredForwarder` â€” **100.0% named (`41,970/41,970`)** | `538` | **0** | **0** |
| `NtStatusCodes.h` + `NtConstants.h` | **3,186** | `2,974` status + `212` `constexpr` flags | â€” | â€” | â€” | â€” | **0** |
| `NtEnums.h` + Struct Headers (`5` files) | **128** enums / **1,547** structs | Official WinSDK enums | **`50` RSDS PDBs** (`5/5` headers incl. `287` in `NtKernelStructs.h` â€” **`9,818` asserts**) | `1` (`DebugObjectInformationClass` binary audit) | â€” | â€” | **0** |

### Honest Live Test Accounting (Windows `10.0.26100.6584`, x64)

CBNT never hides unexecuted or cross-build-drifted checks behind silent green passes â€” excluded exports verify live PE presence and compile-time ABI assertions, then call `GTEST_SKIP()`. On OS builds other than the calibrated baseline (`26100`), behavioral differences are recorded under `"behavioral_drifts"` in `--export-baseline` JSON and reported via `GTEST_SKIP()` (or hard failures with `--strict-cross-build`).

| Suite | Registered GTests | Live-Invoked PASS | Honest `GTEST_SKIP()` | Failed |
| --- | ---: | ---: | ---: | ---: |
| `native.Tests.exe --mode=all` | **18,248** | **15,982** *(incl. `6` `Func_*` NtDll+Win32u suites + 15 round-trip/child + 45 NT enum sweeps + `7,304` modes)* | **2,266** | **0** |
| `layers.Tests.exe --mode=all` | **27,597** | **19,409** (`34` Tier 1 + **`39` Tier 1B `Func_*` all-20-DLL RAII suites** + `1,070` Tier 3 + `6,576` Tier 2 + `11,690` Tier 2B modes) | **8,188** (`8,146` strict hard-barrier + `42` Build-26340; `0` catch-all skips) | **0** |
| `modules.Tests.exe` | **3** | **3** | **0** | **0** |
| 12 curated `<dll>.Tests.exe` | **44** | **44** | **0** | **0** |
| **Total (15 executables)** | **45,892** | **35,438** *(`11,344` unique live exports [`60.21%`]; `4,446` RAII+child functional)* | **10,454** | **0** |

`Win32` (`Release|Win32`) also compiles cleanly (`0` errors/warnings, including all **`8,833`** x86 compiler AST proofs in `SdkAbiProofTests.cpp` and all **`14,483`** arity proofs in `LayerCoexistenceAndAbiTests.cpp`) and passes **`73/73` (`100%`)** WoW64 live tests (**`34/34` `Light_*` + `39/39` `Func_*`** across **all 20 layer DLLs**, `rc=0`, `0` skipped, `0` failures). Both `native.Tests.exe --mode=all` (`18,248` tests, `15/15` shuffle seeds) and `layers.Tests.exe --mode=all` (`27,597` tests, `25/25` shuffle seeds + full `CBNT_HEAP_AUDIT=1` `HeapValidate` audit) are verified **100% order-independent** (`0` failures across normal order and random `--gtest_shuffle` seeds). See [`Audit/TEST_COVERAGE_CHECKLIST.md`](Audit/TEST_COVERAGE_CHECKLIST.md) for the complete `18,842 / 18,842` strict hard-barrier checklist (`0` catch-all skips).

---

## Repository Layout

```text
CBNT/
â”œâ”€â”€ CBNT.sln                      # 19-project native Visual Studio MSBuild solution (zero CMakeLists.txt)
â”œâ”€â”€ Directory.Build.{props,targets}
â”œâ”€â”€ Build/                        # Shared MSBuild sheets + CBNT.Consume.props
â”œâ”€â”€ Include/
â”‚   â”œâ”€â”€ CBNT.h                    # Top-level curated umbrella header
â”‚   â”œâ”€â”€ CBNT/Common.h             # Core macros, std::expected helpers, RAII resolvers
â”‚   â”œâ”€â”€ Native/                   # 60 standalone-relocatable headers (ntdll, win32u, internals, globals, hypercalls, secure calls, IUM, ntoskrnl, drift, _KERNEL_MODE)
â”‚   â”œâ”€â”€ Layers/                   # 20 intermediate DLL headers (14,764 exports) + LayerCommon.h + WindowsLayers.h
â”‚   â”œâ”€â”€ Modules/                  # 25 ISO C++23 named module interfaces (cbnt*.ixx)
â”‚   â””â”€â”€ <dll>.h                   # 12 curated per-DLL wrapper headers
â”œâ”€â”€ Projects/                     # CBNT.Modules, CBNT.Headers, CBNT.HeaderValidation (incl. _KERNEL_MODE check)
â”œâ”€â”€ Tests/                        # native/, layers/, modules/, Common/, + 12 <dll>/ GTest suites
â”œâ”€â”€ ThirdParty/googletest/        # Bundled GoogleTest (BSD-3-Clause, native MSBuild)
â”œâ”€â”€ ports/cbnt/                   # vcpkg header & C++23 module source overlay (vcpkg.json + portfile.cmake)
â”œâ”€â”€ Packaging/cbnt.nuspec         # Native MSBuild NuGet package specification
â”œâ”€â”€ Tools/
â”‚   â”œâ”€â”€ cbnt_doc.py               # Zero-dep CLI reference viewer for all 25,566 documented functions
â”‚   â”œâ”€â”€ diff_api_baselines.py     # Pure-stdlib cross-version baseline & enum-drift differ
â”‚   â””â”€â”€ update_gtest_baselines.py # Opt-in GTest auto-updater, report generator & MSBuild verifier
â”œâ”€â”€ Audit/
â”‚   â”œâ”€â”€ AUDIT_REPORT.md           # Full clean-room provenance & 7-layer formal verification report
â”‚   â”œâ”€â”€ TEST_COVERAGE_CHECKLIST.md # Complete 18,842/18,842 (100.00%) user-mode test checklist
â”‚   â”œâ”€â”€ test_coverage_checklist.json.gz # Machine-readable per-export coverage & tier ledger
â”‚   â”œâ”€â”€ cbnt_audit_summary.json   # Summary counts, 34 PE SHA-256 hashes & 50 PDB RSDS GUIDs
â”‚   â”œâ”€â”€ cbnt_audit_manifest.json.gz # Complete 18,842-export per-parameter evidence ledger
â”‚   â””â”€â”€ FunctionDocs/             # Machine-readable gzipped JSON reference corpus (25,566 entries)
â””â”€â”€ Documentation/
    â”œâ”€â”€ SDK_Guide.md              # Extended consumption guide & tradeoffs
    â””â”€â”€ Reference/                # 29 bottom-up Markdown references (INDEX.md + 28 domain/DLL docs)
```

## Documentation & Policies

- [Documentation/SDK_Guide.md](Documentation/SDK_Guide.md) â€” Detailed per-DLL breakdown, consumption patterns, cross-build drift modes, and honest tradeoffs
- [CONTRIBUTING.md](CONTRIBUTING.md) â€” Coding standards, MSBuild policy, and verification checklist
- [SECURITY.md](SECURITY.md) â€” Responsible disclosure and MSRC coordination
- [NOTICE.md](NOTICE.md) â€” Third-party notices (bundled GoogleTest BSD-3-Clause)
- Interactive Explorer: <https://windows.cameronbabcock.net/>

Copyright &copy; 2026 [Cameron Babcock](https://cameronbabcock.net/). See [NOTICE.md](NOTICE.md) for third-party license attribution.
