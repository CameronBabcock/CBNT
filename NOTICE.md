# Third-Party Notices

Copyright &copy; 2026 Cameron Babcock (<https://cameronbabcock.net/>).

CBNT does not vendor third-party NT header packs. All headers and modules under `Include/` are generated from PE export tables, Microsoft public symbols, SysWOW64 stack-cleanup tables, and the Windows 11 SDK.

This repository bundles one third-party test framework so `CBNT.sln` builds offline via Visual Studio MSBuild:

## GoogleTest (`ThirdParty/googletest/`)

- **Upstream:** <https://github.com/google/googletest>
- **License:** BSD-3-Clause (see [`ThirdParty/googletest/LICENSE`](ThirdParty/googletest/LICENSE))
- **Copyright:** Copyright 2008, Google Inc. All rights reserved.

## Microsoft Windows References

Windows binaries, public symbols, and the Windows 11 SDK are copyright Microsoft Corporation and are not redistributed here.
