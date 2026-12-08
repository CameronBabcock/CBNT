# Security Policy

## Scope

CBNT provides typed C++23 bindings, module interfaces, and live ABI tests for Windows APIs. It does not ship exploit payloads, kernel drivers, or proprietary Microsoft binaries.

## Reporting Issues in CBNT

To report an ABI mismatch, incorrect parameter annotation, or accidental inclusion of non-public material, open a private GitHub Security Advisory at <https://github.com/CameronBabcock/CBNT/security/advisories> with the Windows build number, architecture (`x64`/`Win32`/`ARM64`), export name, and a minimal reproducer.

## Reporting Vulnerabilities in Windows

If testing with CBNT reveals an unpatched vulnerability in Microsoft Windows, do not post details in public issues or pull requests. Report it directly through the Microsoft Security Response Center (MSRC): <https://msrc.microsoft.com/report/vulnerability>.
