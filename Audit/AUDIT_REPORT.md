# CBNT Provenance & ABI Verification Report

- **Reference Windows Build:** `10.0.26340.10032` (Windows 11 26H2, x64 + WoW64 x86 ABI)
- **Third-Party NT Header Dependencies:** `0`
- **Cataloged Exports:** `18,842` user-mode (22 DLLs) + `91` VTL1 IUM/SKCI + `3,398` `ntoskrnl.exe` (`22,331` total)

## 1. Source Inventory

All declarations, parameter names, types, enum values, structure layouts, status codes, and constants trace to first-party Microsoft artifacts (with per-parameter evidence chains stored in `cbnt_audit_manifest.json.gz`):

1. **Windows 11 SDK `10.0.26100.0`** (`um/`, `shared/`, `ucrt/`) and **MSVC `14.52.37025`** (`vcruntime` headers).
2. **Microsoft Learn Win32 & WDK documentation** (cross-checked against binary ABI oracles).
3. **50 RSDS-matched Microsoft public PDBs** (x64 TPI/IPI structs, enums, and `LF_FUNC_ID` prototypes, plus 5 WoW64 `w*.pdb` `S_PUB32` symbol tables).
4. **Windows 11 SDK & MSVC x86 COFF import libraries** (`49,015` records / `30,183` unique decorated symbols).
5. **Windows kernel service tables & SysWOW64 stack oracles** (`KiServiceTable` / `KiArgumentTable`, `W32pServiceTable` / `W32pArgumentTable`, and x86 `ret imm16` stack-cleanup widths).
6. **Binary control-flow & type-invariant analysis** across 103 retail system DLLs (checking register/stack widths, pointer dereferences, write targets, `wow64.pdb` thunks, and kernel `ObReferenceObjectByHandle*` / `ProbeForRead` / `ProbeForWrite` invariants).

## 2. Coverage Summary

| Surface | Count | Verified | Notes |
| :--- | ---: | ---: | --- |
| NT syscalls (`KiServiceTable`) | 490 fns / 2,032 params | 100.0% | Canonical `ntkrnlmp.pdb` stubs, all parameters named |
| `ntdll.dll` non-syscall exports | 1,534 fns / 4,034 params | 100.0% | 613 mapped to kernel syscall paths |
| `ntdll.dll` internal routines (`NtDllInternals.h`) | 2,781 routines | 100.0% | 2,779 PDB symbols + 2 tail `ret` pads |
| `ntdll.dll` globals (`NtDllGlobals.h`) | 1,520 globals | 100.0% | 9 PE exports, 868 PDB globals, 643 resolved static/field refs |
| Win32k / DXGK syscalls (`W32pServiceTable`) | 1,501 fns / 3,637 params | 100.0% | PDB/export stubs verified, all parameters named |
| Hyper-V Ring -1 hypercalls (`NtHypercalls.h`) | 221 active + 7 ext | 218 named + 3 unnamed slots | `hvix64.exe` & `hvax64.exe` parity, 314 payload structs (337 asserts) |
| VTL1 secure calls & syscalls (`NtSecureCalls.h`) | 164 secure + 62 VTL1 | 161 active + 3 retired / 62 VTL1 | `securekernel.exe`, 17 struct layout asserts |
| VTL1 IUM & SKCI (`NtIum.h`) | 91 exports | 100.0% | `iumdll` (25 SSNs), `iumbase` (37), `iumcrypt` (10), `skci` (19) |
| Ring 0 `ntoskrnl.exe` (`NtKernelExports.h`) | 3,398 exports | 3,392 PDB-verified | 3,320 functions + 78 data (6 stripped licensing symbols) |
| 20 user-mode layer DLLs (callable exports) | 14,483 exports / 41,970 params | 100.0% | 14,353 active semantic + 130 retired stubs (+ 17 data, 264 retired forwarders) |
| PDB `enum class` types (`NtEnums.h`) | 128 enums | 100.0% | Official SDK & PDB enums |
| Layout-verified x64 structs (5 headers) | 1,547 structs | 9,818 `static_assert`s | Verified against PDB TPI offsets and sizes |
| `NTSTATUS` & NT flags (`NtStatusCodes.h`, `NtConstants.h`) | 3,186 entries | 100.0% | 2,974 status codes + 212 `constexpr` flags |

## 3. Seven-Layer ABI Verification Matrix

| Layer | Verification Mechanism | Mismatches |
| :--- | :--- | ---: |
| **L1 — x86 Stack & Linker Oracles** | SysWOW64 `ret imm16`, 5 `w*.pdb` `S_PUB32` tables (`75,189` symbols), Win11 SDK x86 `.lib` (`49,015` records) | **0** |
| **L2 — Kernel Service Tables** | `KiArgumentTable` (490 NT), `W32pArgumentTable` (1,501 Win32k), PE stub SSN decoding | **0** |
| **L3 — MSVC C++23 Compiler AST** | `SdkAbiProofTests.cpp`: `8,833` dual-arch x64 + Win32 `static_assert` proofs (`6,750` Win32/UCRT SDK, `516` forwarders, `1,060` `_o_*` aliases, `490` `Nt==Zw`, `17` `Etw*`) | **0** |
| **L4 — PDB TPI Struct Layout** | `9,818` compile-time `sizeof`/`offsetof` `static_assert`s plus independent MSF 7.0 validation | **0** |
| **L5 — Binary Memory Invariants** | Pointer dereference, write target, minimum width, `const` correctness, and x64 `XMM` float ABI checks | **0** *(note 1)* |
| **L6 — Live GoogleTest Execution** | 15 x64 test suites + Win32 WoW64 suite (`45,892` registered tests, order-independent under `--gtest_shuffle` and `CBNT_HEAP_AUDIT=1`) | **0** |
| **L7 — Provenance Gate** | Automated verification enforcing zero third-party NT headers and zero lab/internal leakage | **0** |

> *(note 1)* `RtlVirtualUnwind[2]` and `RtlVirtualUnwind2[2]` intentionally declare `DWORD64 ControlPc` to match official `um/winnt.h`.

## 4. Notable ABI Corrections Validated by Oracles

- **Calling-convention & stack-width fixes (`w*.pdb`):** Corrected `RtlDebugPrintTimes`, `RtlInitializeSidEx` (variadic `__cdecl`), `RtlRaiseException`, `RtlRaiseStatus`, `RtlUserThreadStart`, `KiUserApcDispatcher`, `RtlCopyMemoryNonTemporal`, `NtSetCompositionSurfaceFlipAwayFence`, `ucrtbase!_CxxThrowException`, and `__fastcall` internal helpers (`BaseThreadInitThunk`, `GetCPHashNode`, `InternalLcidToName`, `KernelbasePostInit`).
- **Dual-architecture `size_t` / pointer widths (`Win32` + `x64`):** Resolved 106 UCRT `__cdecl` `size_t`/`rsize_t`/`intptr_t` widths on Win32, fixed by-value struct ABI on `crypt32!CryptImportPKCS8` (`CryptPkcs8ImportParams`), and corrected 24 `ntdll`/`win32u` pointer-truncation and `VOID -> NTSTATUS` return mismatches.
- **Enum & stack-slot alignment:** Verified exact slot indices on `NtCreateTimer2`, `NtQueryDirectoryFileEx`, `NtCreateProfile`/`Ex`, `NtNotifyChangeDirectoryFileEx`, `NtSetIoCompletion`, and KTM enlistment/resource-manager syscalls.

## 5. Analyzed Retail Build `10.0.26340.10032` PE SHA-256 Hashes

| Binary | Size (bytes) | SHA-256 |
| :--- | ---: | :--- |
| `advapi32.dll` | 779,032 | `fc809e9c13ebeffa7d5a64914d00b5d3f9f1195b0f1d0178230857d78c184737` |
| `bcrypt.dll` | 184,048 | `d6b54e896e5956bfb7a679f623aa3d31fc70a1f20f1a8250edf5959f1a87deb6` |
| `cfgmgr32.dll` | 345,168 | `7210b0dbf89b15578afb0f4bf7a6750ae0e8f12036fe96e7fc2b0daf11f05263` |
| `combase.dll` | 3,844,968 | `ad80840506ad4ece32f40d7df2116cf83e7bc1ac12f77c002532bb9768622dfe` |
| `crypt32.dll` | 1,559,976 | `2efe11464eedadf9dfa43c104c8f9d5371b1c052a4e45f46f319c52bc5278393` |
| `dbghelp.dll` | 2,308,232 | `13a9bf02a2bb3a4c9e6d27a3bad9794aae49c5f5cc425acc15c8b71e17cc7bff` |
| `dnsapi.dll` | 1,374,040 | `50e967ae5de2e235385c7bca12d940d3987c380aa189cbacc72e96ab285e4472` |
| `dxgkrnl.sys` | 5,290,128 | `46e772871fcf7ea5e9d5175089e3eb4c63f354d0d1621879df6fc84ccfbeee97` |
| `gdi32full.dll` | 1,221,152 | `856301fdc1a98fa9a32e7f0a8785324e6bb3ea0ea504a713565fb07a91db341c` |
| `hvax64.exe` | 1,980,552 | `eab9efbd01d0e13c65285af953e6c6f0ec31edd20db6dd6ce3a63c8d85a1aa4f` |
| `hvix64.exe` | 2,058,376 | `fb2c4ce991e59c463150b4f10e6512d289a21d78c0dd38e752a98f9fe53c2440` |
| `iumbase.dll` | 51,816 | `0b321fe225edcd7941a01eb5c77d4200b934396a0dcf1304862414384d039c23` |
| `iumcrypt.dll` | 101,408 | `32a6bd7914bdd141fbdcb35dec2bcfb7e6b58e808815e70aeda5c87cbb55550a` |
| `iumdll.dll` | 39,424 | `f42416b85c8e4c322edbca61e374385bce45bee2587bbfbd027a26db6b935dca` |
| `kernel32.dll` | 845,160 | `ec685a1c95a1299e6676b86607a9cd3466eebb5b03b78eecb87fa764b4e123cf` |
| `kernelbase.dll` | 4,237,536 | `ab19213ca89cbf7c53b2f616bf4b4b3f979850177cc549d194c50f79ccc29842` |
| `ncrypt.dll` | 208,816 | `371ae8d69c1b9b7385c2e3c5467c230076c3e51c037e7110fbdcf4c6dbf1d69d` |
| `ntdll.dll` | 2,543,416 | `2effa443ba32d3e4588ab581898f2f1137827a281a7c7484dc06671c1ed09dc7` |
| `ntoskrnl.exe` | 13,097,096 | `9766a128fdd9eb4b855d225b75dac98d0b48077cf39a6fed205c030cb4c469db` |
| `ole32.dll` | 1,692,200 | `601455590281e879065bc45b3f912a455747063332a5c3c4abb384ea04ced6c3` |
| `rpcrt4.dll` | 1,163,328 | `13fa1bb24a1719b4c1ca60a2995663c05bbc5035a466a0de017caa088302f1f7` |
| `sechost.dll` | 700,544 | `3091348c54793ff0243a4c905ffde86005be600e621a1b4263da1f3571b42c0c` |
| `securekernel.exe` | 1,407,112 | `d792a71f17436683f65f3dfb6fdf7e0738f978636e128ca12aa91ee52944a7a5` |
| `shell32.dll` | 8,224,936 | `a005645554683800d8be07ff11ffa51700a03d827e980848df28d02171101432` |
| `shlwapi.dll` | 436,096 | `5d4c02036646d6eeef4c592b09a615ef172abc0a882c2fc7ffe8932d238bf267` |
| `skci.dll` | 369,960 | `bf5b6b6be5d40bfae7d6fc3c553e756cf2696d4fce3b35fc1582adb6536a967e` |
| `ucrtbase.dll` | 1,378,168 | `28fb7cc256c4f592172601109766ffeb40cc93319f44fcb532b5f32e7f1fa0ba` |
| `user32.dll` | 1,981,440 | `7faabd19ab7bc829a449bef3e23b601f99e855b7c09a509bcc5de0ab03848405` |
| `win32k.sys` | 813,192 | `c719a2e77006cdffceb5385d5c64fdf5a64ce9dd021e8665c65d27db12524783` |
| `win32kbase.sys` | 3,420,160 | `5ca026b8d8f438f9f946fde1c5be587412dcff2e32d0b6ec4390d1cf03b072bc` |
| `win32kfull.sys` | 4,431,872 | `9ac18cae8fff39f3239e2d7231e27a9d277bc08f045846fb3a43089b0a9b056b` |
| `win32u.dll` | 171,648 | `c22b57c5534da52b260d400ce7a7187ce28a23203839fd42dbc29f7066d93b68` |
| `winhttp.dll` | 1,204,624 | `29d5e3f54480f7d3f3803baf904152f04ae88abec2d256db756f1c9ef2bca362` |
| `ws2_32.dll` | 535,264 | `68fbe9df90978668cb0388ed3f4bca7a61e90ecfbc98d691ece699cc581e8bbc` |

## 6. Microsoft Public PDB RSDS GUID+Age Provenance

Total matched PDBs: **50** (full table stored in `cbnt_audit_summary.json`).

| PDB | RSDS GUID+Age |
| :--- | :--- |
| `AppXDeploymentClient.pdb` | `8C1DED3C6A79AC2D05B18231AE0F6FBD1` |
| `AuthBroker.pdb` | `1FAE9C3E359A1C03475FB73AFB0687751` |
| `CertEnroll.pdb` | `39E95580DA7B809408822782648B2C9A1` |
| `CryptoWinRT.pdb` | `C2C6A57E09F3D3F6AD3CEA511A157B521` |
| `MFPLAT.pdb` | `FE6715B8349DA9E64898DB5AAEFE13871` |
| `MbSmsApi.pdb` | `371CC3CFA7F2537F6F55B1233C7A335B1` |
| `MbaeApiPublic.pdb` | `58BABC565B85B860913EAB3B5E4CCDD71` |
| `WUDFPlatform.pdb` | `46FBB405B9C234CB3AB7A8961DC735011` |
| `WUDFx.pdb` | `C1CC71CA4340F723C0A87BFB82131F7B1` |
| `WinTypes.pdb` | `68287F05A49F1AD1BBF978F371AB01D01` |
| `Windows.ApplicationModel.pdb` | `5CD483EC62B56B80E4DC74716323C4681` |
| `Windows.Devices.HumanInterfaceDevice.pdb` | `E485E22C9986A7CCF5427F512C4370D51` |
| `Windows.Devices.Portable.pdb` | `C209F4DDFBD180937EB6AD8A2C0EAC721` |
| `Windows.Devices.Usb.pdb` | `FE916FD547F572549452B05BCCE083441` |
| `Windows.Globalization.pdb` | `5E80A98E50C4973AF04641B7EDC4AB541` |
| `Windows.Graphics.pdb` | `29C049B8D32C7FCF270359F057B5CFCF1` |
| `Windows.Media.Devices.pdb` | `EA744E3EA0DC207BBFBAC2A27C5B50041` |
| `Windows.Media.Streaming.pdb` | `975B38ADF719CAECB832AA78873646411` |
| `Windows.Media.pdb` | `EBC406443536686CD374965634B54B381` |
| `Windows.Networking.Connectivity.pdb` | `00EE89AADAA96B25B1B5EDC86FD3AEB21` |
| `Windows.Networking.Sockets.PushEnabledApplication.pdb` | `1A0A4DEC8042EBAB0C59A9AB79FCBFED1` |
| `Windows.Networking.pdb` | `01735A84862DECE52C73EB4AE71299761` |
| `Windows.Storage.Compression.pdb` | `443722B6F14686FB1BCE909F5DFE7F041` |
| `Windows.Web.pdb` | `8CDE9213E16A30F3A61B2035C054380A1` |
| `Wudfx02000.pdb` | `F1E0329FE1984B67209B9E258299DE151` |
| `WwaApi.pdb` | `DB65E8C1106524A9DA58EE8295CD82861` |
| `biwinrt.pdb` | `D957CB3F758F9A30922BA654EC8878891` |
| `combase.pdb` | `E1E0AD1C2F2C6FD4670DD7B586EC54691` |
| `concrt140.amd64.pdb` | `16458A57B970C03634A431E56591390A1` |
| `d3d12core.pdb` | `AF93FE9C8DCE55172D58012FCF304A641` |
| `mfc140.amd64.pdb` | `9B74F3A34F68E874460936B0870B2E5F1` |
| `mfc140d.amd64.pdb` | `1435E95EC46A6C3D9F8E4075A31A95421` |
| `msvcp140.amd64.pdb` | `0FDBAD9AA1E71FFC1428254EC466802A1` |
| `msvcp140_clr0400.amd64.pdb` | `EB6DC28F78918297AB05163AECE093E21` |
| `msxml6.pdb` | `74F2A82669D9C59B3E2DFC23C950E5231` |
| `ntdll.pdb` | `B1F046ACE0E00A60BF1ED4EA8AD43F931` |
| `ntkrnlmp.pdb` | `6145578DBF440EC89006E828221066E01` |
| `ole32.pdb` | `0EC5B595B04497BE3FC9F19C7A957CDD1` |
| `provcore.pdb` | `9B7F2D7002FAF1432A231470F56F8C721` |
| `ucrtbased.pdb` | `07213D35FFC7AB15CF10A42303FA809F2` |
| `vaultcli.pdb` | `11ED0CD4B25360462FA1AEB0900978F31` |
| `vccorlib140.amd64.pdb` | `98AC40E72332A3991C9CAAABA2838BE01` |
| `vcruntime140.amd64.pdb` | `ED310C9974F8AE8A7BD0D01FA2D347D91` |
| `windows.ui.xaml.pdb` | `157D264EF0A6302A3B79AAD65ADA44AD1` |
| `wkernel32.pdb` | `07EA17BD57EAD131C0A8903254E2BF401` |
| `wkernelbase.pdb` | `9650B57F8BC8E292D50158B023E1D7AF1` |
| `wntdll.pdb` | `5D8F52760EFCCE0C7C3E4908FA70AB041` |
| `wpnapps.pdb` | `2FF0DE1467B163C7127E93F7CF62B9831` |
| `wuser32.pdb` | `D541A2C74BB63714DF1123BDD857AB281` |
| `wwin32u.pdb` | `22626D2AACB810F22AA3CC616D1CE1FC1` |
