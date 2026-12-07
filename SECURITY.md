# Security Policy

## Scope

**CBNT** provides typed C++23 bindings, module interfaces, and live ABI verification tests for Windows user-mode APIs. It does not ship exploit payloads, kernel drivers, or proprietary Microsoft binaries.

## Reporting Issues in CBNT

If you find an ABI mismatch (e.g., stack-cleanup or calling-convention error), incorrect parameter direction/size annotation, or accidental inclusion of non-public material:

- Open a private GitHub Security Advisory on <https://github.com/CameronBabcock/CBNT/security/advisories> (or contact Cameron Babcock directly) with the Windows build number, architecture (`x64`/`Win32`/`ARM64`), export name, and minimal reproducer.

## Reporting Vulnerabilities in Windows

If testing with CBNT uncovers an unpatched vulnerability in Microsoft Windows:

- **Do not** disclose zero-day exploit details in public issues or pull requests.
- Follow coordinated vulnerability disclosure with the **Microsoft Security Response Center (MSRC)**: <https://msrc.microsoft.com/report/vulnerability>.
