# Contributing to CBNT

## Build & Repository Rules

1. **Native Visual Studio MSBuild only** — `.sln`, `.vcxproj`, `.vcxproj.filters`, `.props`, and `.targets`. Do not add `CMakeLists.txt` or external build generators.
2. **Minimum C++23 toolset** — MSVC `/std:c++latest /W4 /WX /permissive-` (Visual Studio 2026 / MSVC `14.52+` with Windows 11 SDK `10.0.26100.0`).
3. **First-party sources only** — Do not vendor third-party NT header packs or proprietary binary/disassembly dumps.
4. **Line endings** — Enforced via [`.gitattributes`](.gitattributes) (CRLF for MSBuild/Visual Studio files; LF for C++, modules, Python, Markdown, and YAML).

## C++23 Coding Standards

- Allman braces, 4-space indentation, no tabs (see [`.clang-format`](.clang-format)).
- Left-aligned pointers (`void* ptr`), west-`const` (`const char*`), and braced `if` / `for` / `while` bodies.
- Avoid `reinterpret_cast` and `const_cast` (use `std::bit_cast` and properly const-qualified types).
- Avoid reserved ISO C++ identifiers containing `__` in `TFn*` / `Resolve*` / `Invoke*` wrapper names.
- Omit legacy Win16 Hungarian `lp*` prefixes on parameter names.
- Never mask unexecuted or drifted tests as passes; call `GTEST_SKIP()` with an explicit reason (or fail under `--strict-no-skip` / `--strict-cross-build`).

## ABI Verification Rules

- Every `__stdcall` layer signature must match its 32-bit SysWOW64 stack-cleanup width (`ret imm16` or PDB `_Name@N`). Bare x86 `ret` (`0xC3`) without `_Name@0` is ambiguous and must not be assumed 0-arg `__stdcall`.
- OneCore `_o_*` UCRT aliases must match the verified prototype of their base export.
- Leave unverified or ambiguous signatures untyped (`Resolve*` raw address only) rather than guessing arity.

## Pre-PR Verification

```bat
MSBuild CBNT.sln /p:Configuration=Release /p:Platform=x64 /m
MSBuild Tests\layers\layers.Tests.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
MSBuild Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj /p:Configuration=Release /p:Platform=Win32 /m

Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=light --strict-no-skip
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=functional --strict-no-skip
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=light
Artifacts\Binaries\x64\Release\modules.Tests.exe
```
