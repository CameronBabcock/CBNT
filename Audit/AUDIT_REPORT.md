# CBNT declaration and runtime evidence

Windows build 10.0.26340.10032, x64 and Win32

The user-mode inventory covers 18,842 exports across 22 DLLs.

## Runtime coverage on the tested build

The runtime proof tag requires both live execution and a reviewed functional contract. A successful export lookup or calibration alone cannot earn it.

| Measurement | Exports |
| :--- | ---: |
| Inventory | 18,842 |
| Eligible exports observed, including calibration | 18,417 |
| Eligible exports observed in functional fixtures | 15,662 |
| Reviewed contracts | 2,352 |
| Pending review or additional tests | 16,065 |
| Calibration only, included in pending | 2,755 |
| Explicit barriers | 425 |

See the [per-export checklist](TEST_COVERAGE_CHECKLIST.md) for individual modes, conditional dimensions, status-only retired functions, data checks and outstanding work.

## 1. Clean-Room Source Inventory

The inventory records the available evidence per declaration. An ABI match can establish a parameter width without establishing the meaning of the argument.

1. **Windows 11 SDK `10.0.26100.0`** (`um/`, `shared/`, `ucrt/`) and **MSVC `14.52.37025`** (`vcruntime` headers).
2. **Official `MicrosoftDocs/win32`** API documentation (strictly ABI-gated against binary oracles).
3. **`50` RSDS-Matched Microsoft Public PDBs** (x64 TPI/IPI streams: `3,486` structs/unions, `8,084` enums, `27,706` `LF_FUNC_ID` C prototypes including `ucrtbased.pdb`, `ole32.pdb`, `combase.pdb`, `ntdll.pdb`, `ntkrnlmp.pdb`; plus 5 x86 WoW64 `w*.pdb` `S_PUB32` streams totaling `75,189` decorated symbols).
4. **Win11 SDK & MSVC x86 COFF Import Libraries** (`49,015` records, `30,183` unique decorated symbols).
5. **Hardware & Kernel Service Tables** (`KiServiceTable` / `KiArgumentTable` for 490 NT syscalls; `W32pServiceTable` / `W32pArgumentTable` for 1,501 Win32k/DXGK syscalls; SysWOW64 `ret imm16` disassembly oracle).
6. **Strict Rule-0 Taint-Barrier Bidirectional Inter-Procedural Analysis** across `103` retail system DLLs (ignoring all decompiled signature headers and parameter typedefs; analyzing only structural SSA `'p<k>'` index tuples, anonymized `__P0__..__PN__` executable body operations, `wow64.pdb` thunk helpers, `ObReferenceObjectByHandle*` object types, and `ProbeForRead`/`ProbeForWrite` memory invariants).

## 2. Clean-Room Coverage & Naming Metrics

| Domain | Total | Named / Typed | Coverage | Delta vs V1 |
| :--- | ---: | ---: | ---: | :--- |
| NT Syscalls (`KiServiceTable`, 490 fns) | 2,032 params | **2,032** (`0` `ArgN`) | **100.0%** | `57.1%` -> **`100.0%`** (`-871` `ArgN`) |
| `ntdll.dll` Non-Syscall Exports (1,534 fns) | 4,031 params | **4,031** (`0` `ArgN`) | **100.0%** | `28.4%` -> **`100.0%`** (`-2,882` `ArgN`) |
| Win32k / DXGK Syscalls (1,501 fns) | 3,637 params | **3,637** (`0` `ArgN`) | **100.0%** | `39.5%` -> **`100.0%`** (`-2,200` `ArgN`) |
| Kernel Syscall Stubs (NT + Win32k) | 1,991 stubs | **1,991** PDB/export verified (`0` `_0`) | **100.0%** | `19` NT ICF + `12` Win32k `_0` resolved |
| `ntdll.dll` Internal Routines (`NtDllInternals.h`) | 2,781 routines | **2,781** (`0` `sub_*`/`nullsub_*`) | **100.0%** | Covers all `4,917` PDB exec symbols |
| `ntdll.dll` Global Variables (`NtDllGlobals.h`) | 1,520 globals | **1,520** (`0` unnamed) | **100.0%** | `9` exports + `876` PDB + `646` anon refs resolved (+`1,195` `??_C@` strings) |
| Hyper-V Ring -1 Hypercalls (`NtHypercalls.h`) | 221 active (306 slots) | **218** named + `3` slot-only | **98.6%** | `hvix64.exe` & `hvax64.exe` (`0` Intel/AMD ABI diffs, `53` rep, `285` kernel edges) |
| VTL1 Secure Calls & Syscalls (`NtSecureCalls.h`) | 164 secure + 62 VTL1 | **161/164** secure + **62/62** VTL1 | **98.7%** | `securekernel.exe` (`IumInvokeSecureService` + `IumpCompactServiceTable`, `62/62` PDB-verified) |
| VTL1 IUM Trustlet & SKCI (`NtIum.h`) | 91 exports | **25/25** `iumdll` SSNs + `37` `iumbase` + `10` `iumcrypt` + `19` `skci` | **100.0%** | `0x08000000`-`0x08000018` (`25/25` `securekernel.pdb` matched) |
| Ring 0 `ntoskrnl.exe` (`NtKernelExports.h`) | 3,398 exports | **3,392** PDB-verified (`3,320` code + `78` data) | **100.0%** | `+11/-0` vs 24H2 (`HalDispatchTable`, etc.) |
| 20 Intermediate Layer DLLs (params) | 41,974 params | **41,974** (`0` `argN`/`paramN`/anon) | **100.00%** | `70.13%` -> **`100.00%`** (`51,674/51,674` across all 22 DLLs) |
| 20 Intermediate Layer DLLs (callable) | 14,483 exports | **14,483** (`0` untyped) | **100.00%** | ALL 20/20 DLLs **100.00%** (`0` untyped, **`0` slot wrappers** [697 -> 0], `14,353` active semantic + `130` `RetiredStubOracleVerified`, `264` `RetiredForwarder`) |
| PDB TPI `enum class` Types (`NtEnums.h`) | 128 | **128** | **100.0%** | `+61` official PDB enums since V1 |
| Layout-Verified x64 Structs | 1,548 | **1,548** (9,821 `static_assert`s) | **100.0%** | `+441` in `NtInfoStructs.h`, `+1,002` in `NtRuntimeStructs.h` |
| Macro-Free `NTSTATUS` + NT Constants | 3,186 | **2,974** status + **212** flags | **100.0%** | `+212` in `NtConstants.h` |
| `ntdll` -> Kernel Syscall Path Traces | 1,534 fns | **613** fns linked | — | Embedded in `@note Kernel path:` |

## 3. Seven-Layer Formal ABI Verification Matrix

| Proof Layer | Mechanism | Discrepancies |
| :--- | :--- | ---: |
| **L1 — x86 Stack / Linker Oracles** | SysWOW64 `ret imm16` + 5 `w*.pdb` `S_PUB32` (`75,189` symbols) + Win11 SDK x86 `.lib` (`49,015` records) | **0** |
| **L2 — Kernel Service Tables** | `KiArgumentTable` (490 NT) + `W32pArgumentTable` (1,501 Win32k) + PE stub SSN decoding | **0** |
| **L3 — MSVC C++23 Compiler AST** | `SdkAbiProofTests.cpp`: **`8,833`** proofs (`6,750` Win32/UCRT SDK + `516` forwarder + `1,060` `_o_*` alias + `490` `Nt==Zw` + `17` `Etw*` AST `static_assert`s) on x64 & Win32 | **0** |
| **L4 — Raw Binary PDB TPI Layout** | `9,821` compile-time `sizeof`/`offsetof` `static_assert`s + independent raw MSF 7.0 pytest re-check | **0** |
| **L5 — Binary Body Memory Invariants** | `must_be_ptr`, `must_be_write`, `min_write_width >= 8`, non-const write, x64 `XMM` float ABI checks | **0** *(note 1)* |
| **L6 — Reviewed runtime evidence** | 2,352 reviewed contracts across both test projects | 16,065 pending |
| **L7 — Source checks** | The verification suite checks the published records and local inputs for source leaks. | See verification results |

> *(note 1)* `RtlVirtualUnwind[2]` and `RtlVirtualUnwind2[2]` declare `DWORD64 ControlPc` per official `um/winnt.h` (64-bit integer instruction pointer intentionally dereferenced by the x64 unwinder).

## 4. Historical ABI corrections

- **`wntdll.pdb` `S_PUB32` catches (7):** `RtlDebugPrintTimes` (`cdecl` 2 args -> `NTAPI` `@0`), `RtlInitializeSidEx` (`stdcall` 0 args -> variadic `__cdecl`), `RtlRaiseException` (4 args -> `@4`), `RtlRaiseStatus` (4 args -> `@4`), `RtlUserThreadStart` (1 arg -> `@8`), `KiUserApcDispatcher` (0 args -> `@16`), `RtlCopyMemoryNonTemporal` (`ULONG64` 16B -> `SIZE_T` `@12`).
- **`wwin32u.pdb` + `dxgkrnl.pdb` catch (1):** `NtSetCompositionSurfaceFlipAwayFence` (5 args 24B -> exact 4 args `HANDLE, const ULONGLONG*, const void*, ULONGLONG` = 20B `@20`, proven by `CFlipExBuffer::SetFlipAwayFence`).
- **`wkernelbase.pdb` / `wkernel32.pdb` `S_PUB32` catches (4):** `kernel32!BaseThreadInitThunk` (`@12`), `kernelbase!GetCPHashNode` (`@8`), `kernelbase!InternalLcidToName` (`@8`), and `kernelbase!KernelbasePostInit` (`@0`) corrected from `__stdcall` to `__fastcall`.
- **Proof Layer 5 deref-invariant catches (11 x86 8-byte slot bugs):** `EtwEventWrite`, `EtwEventWriteStartScenario`, `EtwEventWriteEndScenario`, `EtwEventWriteTransfer`, `EtwNotificationUnregister`, `RtlEnableThreadProfiling`, `RtlFindClosestEncodableLength`, `RtlImageNtHeaderEx`, `RtlInt64ToUnicodeString`, `RtlUdiv128`, `RtlWaitForWnfMetaNotification` — plus 25 sibling `Etw*`/`Rtl*`/`Wnf*` 8-byte slot verifications.
- **Enum/parameter slot catches (4):** `NtCreateTimer2` (slot 3 is `ULONG Attributes`, not `TIMER_TYPE`), `NtQueryDirectoryFileEx` (`FILE_INFORMATION_CLASS` at slot 7, not 6), `NtCreateProfile`/`NtCreateProfileEx` (`KPROFILE_SOURCE` at slot 7, not 6), and KTM `Nt{Create,Open}{Enlistment,ResourceManager}` (`POBJECT_ATTRIBUTES` at slot 4, not duplicate slot 2).
- **`ucrtbase!_CxxThrowException`:** Corrected to `__stdcall` (`__CxxThrowException@8`).
- **Live GTest Layer-6 x64 stack-arg catch (1):** `NtSetIoCompletion[4]` (`IoStatusInformation`) narrowed from `ULONG_PTR` (8B) to `ULONG` (4B) via Win32 `PostQueuedCompletionStatus` `DWORD` propagation — fixed globally in `clean_room_fusion.py` so semantically named `ULONG_PTR` slots are never narrowed to 32-bit on x64.
- **Proof Layer 3 MSVC C++23 AST catches (17 real bugs + 2 forwarder alignments):** V2 fixed global `map_c_type()` ordering where `_ENUM_SUFFIX_RE` / `_HANDLE_PREFIX_RE` shadowed `LP*`/`P*` pointer typedefs on x64 (`GetFirmwareType`, `ControlService`, `QueryServiceStatus`, `SetServiceStatus`, `CertFindAttribute`, `CertVerifyCTLUsage`, `CertVerifyCertificateChainPolicy`, `CertVerifyRevocation`, `AllocConsoleWithOptions`, `HeapQueryInformation`, `HeapSetInformation`) and aligned `AdvApi32 -> SecHost` slot forwarders (`I_ScPnPGetServiceName`, `I_ScValidatePnPService`). V3 expansion (`5,262` proofs) caught 6 more return/param-width defects: `ntdll!EtwGetTraceLoggerHandle` (`NTSTATUS` 32-bit -> `ULONG64` 64-bit `TRACEHANDLE` truncation!), `ntdll!EtwRegisterTraceGuidsA` (`VOID` -> `ULONG`), `ntdll!RtlQueryPerformanceFrequency` (`VOID` -> `ULONG` `LOGICAL`), `kernel32!RequestWakeupLatency` (`HANDLE` 8B -> `LATENCY_TIME` 4B), `user32!GetPointerDevices` (promoted from slot-only `uintptr_t` -> `BOOL(UINT32*, void*)`), and `kernelbase`/`kernel32!FlushProcessWriteBuffers` (`int32_t` -> `void`).
- **Dual-architecture (`Release|Win32`) Proof Layer 3 UCRT `size_t` catch (106 `__cdecl` exports!):** Because `__cdecl` carries no `@N` stack-byte suffix in x86 PDBs, x64 `ucrtbased.pdb` `LF_FUNC_ID` expanded `size_t`/`rsize_t`/`intptr_t` to `std::uint64_t`/`std::int64_t` (8B on x86 instead of 4B!). Compiling our expanded `5,262`-proof AST suite on `Release|Win32` caught 19 direct failures (`memcpy_s`, `memmove_s`, `_aligned_*`, `_recalloc`, `_expand`, `_getdllprocaddr`, `mbsrtowcs`, `wcsrtombs`, `wcrtomb`, `_mbstowcs_l`, `_wcstombs_l`), leading to a global `prefer_size_t` root-cause fix across all **106** affected `ucrtbase` exports (including `malloc`, `calloc`, `realloc`, `memcpy`, `memcmp`, `memset`, `qsort`, `bsearch`, `_beginthread*`, and all `_o_*` aliases — preserving genuine 64-bit `llabs`/`*64*`/`imax*`).
- **V3 Clean-Room Syscall & Taint Hygiene fixes:** Fixed `NtNotifyChangeDirectoryFileEx` `DIRECTORY_NOTIFY_INFORMATION_CLASS` slot `8 -> 9` (slot 8 is `BOOLEAN WatchTree`); eliminated 100% of error-path SSA register-reuse noise (`UserSetLastError`, `RtlSetLastWin32Error`, `RtlNtStatusToDosError`, `RtlRaiseCustomSystemEventTrigger`, `NtClose` `RegDeleteValueW` `Key` aliasing) and 100% of Win16 Hungarian `lp*` prefixes across all headers; added `CrtComplex` (`struct _complex`) bringing `ucrtbase.dll` to **2,481/2,481 (100.00%)** alongside `bcrypt.dll` and `ws2_32.dll`.
- **V4 100.0% Symbol, Stub, Parameter & `ntdll` Globals Naming:** Resolved all `19` ICF-folded NT syscall kernel handlers (`xHalGetInterruptTranslator`, `CmpCleanUpHigherLayerKcbCachesPreCallback`, `xKdEnumerateDebuggingDevices`, `xHalAllocatePmcCounterSet`, `xHalUnmaskInterrupt`, `NtWaitLowEventPair`, `NtWriteRequestData`) to their exact `ntkrnlmp.pdb` `Nt*` symbols at matching RVA; resolved all `12` `win32k.sys` `_0` IDA wrapper suffixes directly to `dxgkrnl.sys` (stripping all `280` `_0` suffixes from `dispatcher_stub`); renamed all `46` retired `win32u.dll` failfast tombstones' `111` `argN` parameters to `reservedN`; reached **100.0% named parameters (`0` `ArgN`)** across all `490` NT (`2,032/2,032`), `1,501` Win32k (`3,637/3,637`), and `1,534` `ntdll` non-syscall exports (`4,034/4,034`) via `wow64win!whNt*`, global 3,311-DLL C++ PDB callers, kernel C++ PDB callees, official WDK `ntifs.h`/`wdm.h` prototypes, and honest Rule-0 anonymized body structural roles; resolved `nullsub_1`/`nullsub_2` to `RtlFailFast2_RetPad`/`RtlFailFast3_RetPad` + added all 16 remaining executable `ntdll.pdb` labels (`NtDllInternals.h`, `2,781` routines); cataloged and named all `1,520` `ntdll.dll` global variables (`NtDllGlobals.h`, `0` unnamed; +`1,195` archived `??_C@` string literals). VTL1 `securekernel.exe` (`164` secure calls + `62` VTL1 syscalls) and Ring -1 Hyper-V (`221` active hypercalls across `hvix64.exe` & `hvax64.exe`) are emitted as dedicated macro-free C++23 reference headers (`NtSecureCalls.h` and `NtHypercalls.h`), with all 20 retail PE SHA-256 hashes recorded below.

- **v0.3.0 Zero-Slot-Wrapper & Expanded AST Proof Catches (47+ real cross-arch ABI fixes):** Promoting all `697` remaining guarded oracle slot wrappers to full semantic signatures (`697 -> 0` across all 20 DLLs) caught **40+ real 64-bit integer & by-value-struct ABI bugs**: `dbghelp!SymLoadModuleEx/W` (`DWORD64 BaseOfDll`), `winhttp!WinHttpQueryHeadersEx` (`ULONGLONG flags`), `kernelbase!GetRuntimeAttestationReport` (`UINT64`), `sechost!TraceConfigureLastBranchRecord` (`CONTROLTRACE_ID`), `ncrypt!SslDecryptPacket`/`SslEncryptPacket` (`ULONGLONG sequenceNumber`), 18 `dbghelp` `PWINDBG_EXTENSION_ROUTINE64` handlers (`ULONG64 currentPc`), `dbghelp` `#1101/#1102/#1117/#1118/#1119/#1120` (two `uint64_t`s in `#1120`), `combase` `#147/#148/#154`, `sechost!#1000`, `ole32!OleLoadPictureFileExt` (by-value `VariantValue` 16B Win32 / 24B x64), `gdi32full!GetFontFileData`/`#1000`/`#1007`, `shell32!#209`/`#878` (`16B GUID`), `shlwapi!#546` (`8B POINT`)/`#578`, `user32!#2510`/`#2560`, `winhttp!WinHttpConnectionOnly{Receive,Send}`, `kernelbase!QuirkIsEnabledForPackage2`/`PcwAddQueryItem`, `dnsapi` 64-bit flag/GUID/by-value `HostAddrEntry20` (20B `DnsDhcpSrvRegisterHostNameEx`) & `DnsGetProxyInformationEx` (`8B flags` verified via SysWOW64 disassembly). Expanding `SdkAbiProofTests.cpp` from `7,294 -> 8,832` dual-arch compiler AST proofs (`0` skipped) caught **7 more pre-existing ABI defects**: `kernelbase!GetPackagePathByFullName2` & `GetStagedPackagePathByFullName2` (`PackagePathType` 8B ptr -> 4B `uint32_t`), `user32!GetAutoRotationState` (`PAR_STATE` 4B `uint32_t` -> 8B `uint32_t*`, root-cause fixed in `TYPE_MAP`), `user32!GetPointerDeviceCursors` & `GetPointerTouchpadInfoHistory` (`uintptr_t` -> 4B `BOOL`), `user32!EnterMoveSizeLoop` (4 args -> exact 3 args with by-value `POINT`), and `shell32!SHAssocEnumHandlers` (`ASSOC_FILTER` 8B `void*` -> 4B `uint32_t`).

- **v0.4.0 Instrumented Round-Trip & Live Multi-Mode Catches (6 real NT syscall `ULONG` scalar bugs + `win32u` tombstone proof):** Compiling live RAII round-trip tests against `Include/Native/` caught **6 real kernel-handler parameter bugs** across 5 NT syscalls caused by `minW=0` `ptr=1` register-reuse in `ntoskrnl` (`NtSetValueKey[2]` `TitleIndex`, `NtSetValueKey[5]` `DataSize`, `NtFilterBootOption[4]` `DataSize`, `NtNotifyChangeSession[7]` `PayloadSize`, `NtRemoveIoCompletionEx[2]` `Count`, and `NtWaitForWorkViaWorkerFactory[2]` `Count` — all fixed from `const void*` to `ULONG` and verified against `ntoskrnl` kernel handlers, mirrored to `Zw*`, C++23 modules, and `nt_syscalls` docs). Subprocess-isolated `--child-exec` testing on `win32u!NtUserYieldTask` also proved live on Win11 `24H2+` that retired `win32u` failfast tombstones raise `0xC0000602` (`STATUS_FAIL_FAST_EXCEPTION`) in addition to `0xC0000409`. All `25,566` classified functions (`65,139` parameters, `8,653` official Microsoft Learn links from `MicrosoftDocs/sdk-api`, `MicrosoftDocs/windows-driver-docs-ddi`, and `MicrosoftDocs/win32`) now ship with bottom-up clean-room reference docs (`Documentation/Reference/` + `Audit/FunctionDocs/` + `Tools/cbnt_doc.py`), paired with `Audit/TEST_COVERAGE_CHECKLIST.md` (`18,842/18,842` accounted) and `22` live enum upper-bound drift sweeps (`diff_api_baselines.py --fail-on-enum-alerts`).

- **v0.5.0 Binary Pointer-Truncation Sweep & Win16 `lp*` Elimination (54 real ABI fixes + 903 -> 0 `lp*`):** Automated executable-body pointer-dereference & return-statement verification across `ntdll.dll`, `win32u.dll`, `ntoskrnl.exe`, and all 20 layer DLLs caught **54 real ABI defects**: `crypt32!CryptImportPKCS8` (only remaining flattened by-value struct in the 20-DLL layer — broke x64 hidden-pointer struct ABI **and** swapped `phCryptProv` / `pvAuxInfo`; fixed via binary-exact `CryptPkcs8ImportParams` [48B x64 / 24B Win32] and added as dual-arch compiler AST proof `#8,833` in `SdkAbiProofTests.cpp`), `win32u!NtGdiAddEmbFontToDC[1]` (`ULONG` -> `PULONG64` `FontId`, dereferenced as `const ULONGLONG*` in `win32kfull.sys`), **23 `ntdll.dll` non-syscalls** with x64 32-bit pointer/64-bit integer truncation or wrong param types (incl. `LdrLoadDll`, `LdrAddLoadAsDataTable`, `LdrRscIsTypeExist`, `LdrGetProcedureAddressEx`, `LdrAddRefDll`, `RtlAcquirePrivilege`, `RtlFindExportedRoutineByName`, `RtlNormalizeString`, `RtlCheckTokenMembership`, `RtlCreateUserSecurityObject`, `RtlOverwriteFeatureConfigurationBuffer`, `RtlSetProcessDebugInformation`, `RtlValidateUserCallTarget`, `DbgUiContinue`, `DbgUiWaitStateChange`, `RtlApplicationVerifierStop`, `RtlWow64*WorkList`), and **33 `ntdll.dll` exports** whose return type was `VOID` despite returning `NTSTATUS` (incl. `RtlCreateAcl`, `RtlCreateSecurityDescriptor`, `RtlInitializeSid`, `RtlDecompressBufferEx`, `RtlDecompressFragment`, `TpAllocPool`, `LdrQueryProcessModuleInformation`, `DbgUiContinue`, `DbgUiWaitStateChange`, `RtlCheckTokenMembership`). Also stripped all **903 residual lowercase Win16 `lp*` parameter identifiers** across 16 headers (`903 -> 0`, permanently locked by `test_zero_win16_lp_prefixes()`). Live `EnumDriftDetector` expansion (`22 -> 45` OS enums) also caught and verified two real Win11 26100 SDK upper bounds (`PROCESS_MITIGATION_POLICY` `18` `ProcessSEHOPPolicy`, `LOGICAL_PROCESSOR_RELATIONSHIP` `7` `RelationProcessorModule`).

## 5. SHA-256 hashes for build 10.0.26340.10032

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
