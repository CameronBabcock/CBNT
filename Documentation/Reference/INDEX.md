# CBNT Bottom-Up Function Reference Index (`10.0.26340.10032`)

Every single one of the **`25,566`** classified hypercalls, VTL1 secure calls/syscalls, Ring 0 kernel exports, Tier 1 user/kernel syscalls, Tier 2 `ntdll.dll` exports & internal routines, and Tier 3 intermediate layer exports across **all 28 domains across 27 PE binaries** is documented bottom-up from hardware/kernel boundaries upward (`65,369` parameters documented, `8,891` cross-linked to official Microsoft Learn articles, **`0`** third-party headers).

Each entry provides: plain-English end-goal summary, exact boundary transition path (e.g., direct `syscall` vs legacy `int 0x2e` via `KUSER_SHARED_DATA.SystemCall` at `0x7FFE0308`), internal modes/branches derived from Build `10.0.26340.10032` control flow, kernel object/privilege/lock notes, direct callees & syscall reach, corpus caller counts, per-parameter MSDN-style factual table (direction, type, x64/x86 ABI widths, nullability), return semantics, all direct + bottom-up propagated + live `RtlNtStatusToDosError`-mapped + documented error/status codes, and a C++23 CBNT usage example.

Use `python Tools/cbnt_doc.py <SymbolName>` (or `<dll>!<SymbolName>`) for instant CLI lookup.

| Tier | Domain | Reference | Entries | Params | Official Learn Links | MD Size |
| :--- | :--- | :--- | ---: | ---: | ---: | ---: |
| Ring -1 | `hypercalls` | [`hypercalls.md`](hypercalls.md) | **228** | 506 | 0 | 0.49 MB |
| VTL1 | `vtl1_secure_calls` | [`vtl1_secure_calls.md`](vtl1_secure_calls.md) | **226** | 164 | 0 | 0.31 MB |
| VTL1 IUM | `vtl1_ium` | [`vtl1_ium.md`](vtl1_ium.md) | **91** | 282 | 10 | 0.12 MB |
| Ring 0 | `ntoskrnl` | [`ntoskrnl.md`](ntoskrnl.md) | **3,398** | 3,851 | 1,350 | 4.08 MB |
| Tier 1 (NT) | `nt_syscalls` | [`nt_syscalls.md`](nt_syscalls.md) | **980** | 4,064 | 236 | 3.29 MB |
| Tier 1 (Win32k) | `win32u` | [`win32u.md`](win32u.md) | **1,555** | 3,755 | 156 | 3.63 MB |
| Tier 2 (`ntdll`) | `ntdll_exports` | [`ntdll_exports.md`](ntdll_exports.md) | **1,543** | 4,033 | 272 | 2.73 MB |
| Tier 2 (`ntdll` int.) | `ntdll_internals` | [`ntdll_internals.md`](ntdll_internals.md) | **2,781** | 6,744 | 0 | 4.81 MB |
| Tier 3 (Layer) | `ucrtbase` | [`layers/ucrtbase.md`](layers/ucrtbase.md) | **2,484** | 5,052 | 6 | 3.49 MB |
| Tier 3 (Layer) | `kernelbase` | [`layers/kernelbase.md`](layers/kernelbase.md) | **2,037** | 5,969 | 1,318 | 4.60 MB |
| Tier 3 (Layer) | `sechost` | [`layers/sechost.md`](layers/sechost.md) | **246** | 906 | 124 | 0.62 MB |
| Tier 3 (Layer) | `kernel32` | [`layers/kernel32.md`](layers/kernel32.md) | **1,698** | 4,931 | 1,197 | 3.76 MB |
| Tier 3 (Layer) | `advapi32` | [`layers/advapi32.md`](layers/advapi32.md) | **854** | 3,449 | 577 | 2.05 MB |
| Tier 3 (Layer) | `bcrypt` | [`layers/bcrypt.md`](layers/bcrypt.md) | **60** | 289 | 55 | 0.16 MB |
| Tier 3 (Layer) | `ncrypt` | [`layers/ncrypt.md`](layers/ncrypt.md) | **162** | 830 | 125 | 0.42 MB |
| Tier 3 (Layer) | `crypt32` | [`layers/crypt32.md`](layers/crypt32.md) | **307** | 1,235 | 235 | 0.81 MB |
| Tier 3 (Layer) | `gdi32full` | [`layers/gdi32full.md`](layers/gdi32full.md) | **1,017** | 3,305 | 394 | 1.76 MB |
| Tier 3 (Layer) | `user32` | [`layers/user32.md`](layers/user32.md) | **1,211** | 3,065 | 735 | 2.27 MB |
| Tier 3 (Layer) | `ws2_32` | [`layers/ws2_32.md`](layers/ws2_32.md) | **196** | 687 | 159 | 0.51 MB |
| Tier 3 (Layer) | `dnsapi` | [`layers/dnsapi.md`](layers/dnsapi.md) | **353** | 932 | 48 | 0.63 MB |
| Tier 3 (Layer) | `rpcrt4` | [`layers/rpcrt4.md`](layers/rpcrt4.md) | **557** | 1,445 | 268 | 0.94 MB |
| Tier 3 (Layer) | `combase` | [`layers/combase.md`](layers/combase.md) | **608** | 1,266 | 189 | 1.03 MB |
| Tier 3 (Layer) | `ole32` | [`layers/ole32.md`](layers/ole32.md) | **557** | 1,377 | 237 | 0.97 MB |
| Tier 3 (Layer) | `winhttp` | [`layers/winhttp.md`](layers/winhttp.md) | **92** | 309 | 40 | 0.21 MB |
| Tier 3 (Layer) | `cfgmgr32` | [`layers/cfgmgr32.md`](layers/cfgmgr32.md) | **283** | 1,222 | 133 | 0.64 MB |
| Tier 3 (Layer) | `dbghelp` | [`layers/dbghelp.md`](layers/dbghelp.md) | **268** | 1,111 | 197 | 0.60 MB |
| Tier 3 (Layer) | `shlwapi` | [`layers/shlwapi.md`](layers/shlwapi.md) | **931** | 2,509 | 536 | 1.71 MB |
| Tier 3 (Layer) | `shell32` | [`layers/shell32.md`](layers/shell32.md) | **843** | 2,081 | 294 | 1.41 MB |
| **Total** | **28 domains** | — | **`25,566`** | **`65,369`** | **`8,891`** | **48.04 MB** |
