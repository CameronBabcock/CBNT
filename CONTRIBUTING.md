# Contributing to CBNT

Thank you for helping keep **CBNT** accurate, strictly typed, and empirically verified across Windows builds.

## Repository Policies

1. **Native Visual Studio MSBuild only** â€” `.sln`, `.vcxproj`, `.vcxproj.filters`, `.props`, and `.targets`. Do **not** add `CMakeLists.txt`, Ninja files, or external build generators.
2. **Minimum C++23 toolset** â€” MSVC `/std:c++latest /W4 /WX /permissive-` (verified on Visual Studio 2026 / MSVC `14.52+` with Windows 11 SDK `10.0.26100.0`).
3. **Zero third-party NT header drops** â€” Do not vendor external NT header packs or proprietary binary/disassembly artifacts.
4. **Line endings** â€” Enforced via [`.gitattributes`](.gitattributes) (CRLF for MSBuild/Visual Studio XML & `.sln`; LF for C++, modules, Python, Markdown, YAML).

## C++23 Coding Standards

- Allman braces, 4-space indentation, **zero tabs** (see [`.clang-format`](.clang-format)).
- Left-aligned pointers (`void* ptr`, not `void *ptr`).
- Always brace single-line `if` / `for` / `while` bodies.
- **Zero `reinterpret_cast` and zero `const_cast`** â€” use `std::bit_cast` and explicit west-`const` types (`const char*`).
- **Zero reserved ISO C++ identifiers** containing `__` in `TFn*` / `Resolve*` / `Invoke*` wrapper names (`[lex.name]/3.1`).
- Strip legacy Win16 Hungarian `LP`/`lp`/`lpsz`/`lpcb`/`lpdw`/`lpfn`/`lpv` prefixes from parameter names.
- Document public APIs with `///` Doxygen comments (`@file`, `@brief`, `@param`).
- **Honest test accounting** â€” never mark an unexecuted or cross-build-drifted check green; call `GTEST_SKIP()` with a clear reason (or fail under `--strict-no-skip` / `--strict-cross-build`).

## ABI Safety Requirements

- Every `__stdcall` above-`ntdll` signature must match its 32-bit SysWOW64 binary stack-cleanup byte count (`ret imm16` / PDB `_Name@N`). Bare x86 `ret` (`0xC3`) without `_Name@0` is ambiguous and must not be assumed 0-arg `__stdcall`.
- OneCore `_o_*` UCRT aliases must strictly match the official verified prototype of their base export.
- Unverified new-build stubs or ambiguous wide-parameter signatures must remain untyped (`Resolve*` raw address only) rather than guessing parameter counts.

## Verification Checklist

```bat
MSBuild CBNT.sln /p:Configuration=Release /p:Platform=x64 /m
MSBuild Tests\layers\layers.Tests.vcxproj /p:Configuration=Release /p:Platform=Win32 /m
MSBuild Projects\CBNT.HeaderValidation\CBNT.HeaderValidation.vcxproj /p:Configuration=Release /p:Platform=Win32 /m

Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=light --strict-no-skip
Artifacts\Binaries\x64\Release\layers.Tests.exe --mode=deep --strict-no-skip
Artifacts\Binaries\x64\Release\native.Tests.exe --mode=light
Artifacts\Binaries\x64\Release\modules.Tests.exe
```
