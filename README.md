# CBNT

**CBNT** is a C++23 header and named-module library for calling Windows NT and Win32 APIs dynamically without static `.lib` linking or `<Windows.h>` macro collisions.

It provides typed bindings for `ntdll.dll`, `win32u.dll`, 20 core Windows user-mode DLLs, Hyper-V hypercalls, VTL1 secure calls, and `ntoskrnl.exe` exports, paired with offline function reference docs and live Google Tests.

- **Companion reference & call-graph browser:** <https://windows.cameronbabcock.net/>
- The current x64 and Win32 traces use Windows 11 build 10.0.26340.10032. The PE comparison baseline is 10.0.26100.6584.
- **Toolset:** Visual Studio 2026 (`v145` / MSVC `14.52+`, `/std:c++latest /W4 /WX /permissive-`) with Windows 11 SDK `10.0.26100.0`

## Quick Start

### C++23 Named Modules (Recommended)

Reference `Projects\CBNT.Modules\CBNT.Modules.vcxproj` (or set `<CbNtEnableModules>true</CbNtEnableModules>` and import `Build\CBNT.Consume.props`):

```cpp
import cbnt; // Or import per-DLL modules like cbnt.native, cbnt.kernelbase, cbnt.bcrypt

#include <array>
#include <cstdint>

void Example()
{
    // Query live OS version via ntdll!RtlGetVersion
    const auto os = CbNt::Native::QueryLiveOsBuildInfo();

    // Call Win32 / CNG APIs with std::expected error handling and no .lib linkage
    std::array<std::uint8_t, 32U> entropy{};
    static_cast<void>(CbNt::Layers::BCrypt::InvokeBCryptGenRandom(nullptr, entropy.data(), 32U, 2U));

    // Look up Hyper-V hypercalls at compile time or runtime
    const auto* hv = CbNt::Native::Builds::Win11_26340_10032::FindHypercallByName("HvCallMapVpStatePage");
    static_cast<void>(os);
    static_cast<void>(hv);
}
```

### Header-Only

Import `Build\CBNT.Consume.props` or add `Include\` to your include directories:

```cpp
#include <Native/WindowsNative.h>       // ntdll, win32u, hypercalls, VTL1, build drift
#include <Native/WindowsKernelNative.h> // _KERNEL_MODE-safe types, enums, status codes, ntoskrnl catalog
#include <Layers/WindowsLayers.h>       // 20 intermediate user-mode DLLs
#include <CBNT.h>                       // Curated high-level wrappers
```

`Include\Native\` is standalone-relocatable: add it directly to an include path and `#include <WindowsNative.h>`.

### Packaging (`vcpkg` & NuGet)

```bat
vcpkg install cbnt --overlay-ports=path\to\CBNT\ports
nuget pack Packaging\cbnt.nuspec
```

## What's Included

| Component | Location | Scope |
| --- | --- | --- |
| Native user-mode | `Include/Native/` | `ntdll.dll` (2,523 exports, 2,781 internals, 1,520 globals), `win32u.dll` (1,555 exports), 1,547 layout-checked structs, 128 enums, 2,974 `NTSTATUS` codes |
| User-mode DLL layers | `Include/Layers/` | 20 DLLs (14,764 exports): `kernelbase`, `kernel32`, `user32`, `advapi32`, `sechost`, `bcrypt`, `crypt32`, `ole32`, `ucrtbase`, `ws2_32`, `rpcrt4`, `combase`, `ncrypt`, `dbghelp`, `gdi32full`, `cfgmgr32`, `dnsapi`, `winhttp`, `shlwapi`, `shell32` |
| Kernel, Hyper-V & VTL1 | `Include/Native/` | `ntoskrnl.exe` (3,398 exports), Ring -1 hypercalls (`NtHypercalls.h`), VTL1 secure calls & IUM (`NtSecureCalls.h`, `NtIum.h`), `_KERNEL_MODE` support (`WindowsKernelNative.h`), 24H2-to-26H2 drift (`NtBuildDrift.h`) |
| C++23 named modules | `Include/Modules/` | 25 `.ixx` modules (`cbnt`, `cbnt.core`, `cbnt.native`, `cbnt.layers`, `cbnt.layers.core`, plus 20 per-DLL modules) |
| Offline function reference | `Documentation/Reference/` | 25,566 reference entries across 28 domains, searchable via `Tools/cbnt_doc.py` |
| Automated tests | `Tests/` | Compile-time MSVC ABI proofs (x64 & Win32), live per-export tests, RAII functional suites, and enum drift checks |

### Core Design Choices

- **Typed dynamic resolution:** Every binding returns `std::expected`, caches resolved pointers atomically, pins loaded system DLLs, and preserves `GetLastError()` across lazy loads.
- **No macro leakage:** Modules export C++ types, `constexpr` constants, and strong Windows handles (`HWND`, `HKEY`, `SC_HANDLE`, `HDC`) without leaking `<Windows.h>` preprocessor macros.
- **Verified against Microsoft sources:** Signatures and struct layouts are validated against the Windows 11 SDK, Microsoft public PDBs, SysWOW64 stack-cleanup tables, and compile-time `static_assert` checks on both x64 and Win32.
- Across 18,842 exports in 22 DLLs, all 18,417 eligible exports (100%) are live-traced and backed by reviewed functional contracts (14,046 positive-verified, 10,593 negative-boundary-verified, 551 buffer-sizing-verified, 1,510 flags/enum-matrix-verified, 3,256 optional-parameter-verified, and 4,183 explicitly justified negative-only; 0 calibration-only), with 425 explicit hard barriers. See the [checklist](Audit/TEST_COVERAGE_CHECKLIST.md).

## Build & Test

Open `CBNT.sln` in Visual Studio 2026, or build and test from a Developer Command Prompt:

```bat
REM Build all x64 projects
MSBuild CBNT.sln /p:Configuration=Release /p:Platform=x64 /m

REM Build Win32 (x86) tests and header validation
MSBuild Tests\layers\layers.Tests.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
MSBuild Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj /p:Configuration=Release /p:Platform=Win32 /m

REM Run test suites
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=light --strict-no-skip
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=functional --strict-no-skip
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=all --gtest_brief=1
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=all --gtest_brief=1
Artifacts\Binaries\x64\Release\modules.Tests.exe
```

## Offline Docs & Baseline Tools

```bat
REM Look up function summaries, parameters, error codes, and C++23 examples offline
python Tools\cbnt_doc.py kernelbase!ReadFile
python Tools\cbnt_doc.py ntdll!NtReadFile
python Tools\cbnt_doc.py --search "overlapped" --limit 10

REM Export a live OS snapshot and diff across Windows builds
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=light --export-baseline=native_live.json
python Tools\diff_api_baselines.py native_live.json --vs-ref-26340

REM Preview or apply baseline updates when a new Windows update changes behavior
python Tools\update_gtest_baselines.py --dry-run
python Tools\update_gtest_baselines.py --rebuild
```

## Repository Layout

```text
CBNT/
├── CBNT.sln                 # Visual Studio MSBuild solution (20 projects)
├── Build/                   # Shared MSBuild props/targets and CBNT.Consume.props
├── Include/
│   ├── CBNT.h               # Top-level curated umbrella header
│   ├── Native/              # ntdll, win32u, kernel, hypercall, VTL1, and drift headers
│   ├── Layers/              # 20 user-mode DLL headers and WindowsLayers.h
│   └── Modules/             # 25 C++23 named modules (cbnt*.ixx)
├── Projects/                # Module build, header target, and compile-time validation
├── Tests/                   # GoogleTest suites (native, layers, modules, per-DLL)
├── ThirdParty/googletest/   # Bundled GoogleTest (BSD-3-Clause)
├── Tools/                   # Offline docs CLI, baseline differ, and baseline updater
├── Audit/                   # Provenance report, test coverage checklist, and manifests
├── Documentation/           # SDK guide and 28-domain function reference
├── Packaging/               # NuGet nuspec
└── ports/cbnt/              # vcpkg overlay port
```

## Further Reading

- [Documentation/SDK_Guide.md](Documentation/SDK_Guide.md) — Per-DLL breakdown, MSBuild integration, calling conventions, and known boundaries
- [Documentation/Reference/INDEX.md](Documentation/Reference/INDEX.md) — Full bottom-up function reference index
- [Audit/AUDIT_REPORT.md](Audit/AUDIT_REPORT.md) — Source provenance, binary hashes, and ABI verification details
- [Audit/TEST_COVERAGE_CHECKLIST.md](Audit/TEST_COVERAGE_CHECKLIST.md) — Export-by-export test coverage ledger (18,842 exports)
- [CONTRIBUTING.md](CONTRIBUTING.md) · [SECURITY.md](SECURITY.md) · [NOTICE.md](NOTICE.md)

Copyright &copy; 2026 [Cameron Babcock](https://cameronbabcock.net/). See [NOTICE.md](NOTICE.md) for third-party notices.
