# Third-Party Notices

Copyright &copy; 2026 Cameron Babcock (<https://cameronbabcock.net/>).

**CBNT** ships **zero** third-party NT header packages. All C++23 native and intermediate DLL headers and named modules (`Include/Native/`, `Include/Layers/`, `Include/Modules/`) are generated independently from PE export tables, Microsoft public PDB symbols, SysWOW64 binary stack-cleanup oracles, and the official Windows 11 SDK.

This repository bundles one third-party test framework so `CBNT.sln` builds completely offline using native Visual Studio MSBuild without CMake or NuGet:

## GoogleTest (`ThirdParty/googletest/`)

- **Upstream:** <https://github.com/google/googletest>
- **License:** BSD-3-Clause (full text in [`ThirdParty/googletest/LICENSE`](ThirdParty/googletest/LICENSE))
- **Copyright:** Copyright 2008, Google Inc. All rights reserved.

## Microsoft Windows References

- Windows operating system binaries, public symbols, and the Windows 11 SDK are copyright Microsoft Corporation and are not redistributed in this repository.
