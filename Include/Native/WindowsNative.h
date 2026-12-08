#pragma once

/// @file WindowsNative.h
/// @brief Clean-room umbrella C++23 native Windows API header for Build 10.0.26340.10032 (26H2, x64).
/// @note Covers 100% of:
///       - 490 NT syscalls (`ntdll.dll` -> `ntoskrnl.exe` KiServiceTable) + 490 `Zw*` aliases (canonical PDB kernel stubs)
///       - 1,501 Win32k/DXGK syscalls (`win32u.dll` -> `win32k*`/`dxgkrnl` W32pServiceTable, canonical PDB/export stubs)
///       - 2,523 `ntdll.dll` PE exports (2,514 functions incl. Ordinal_8 + 9 data exports, 100.0% named params)
///       - 1,555 `win32u.dll` PE exports (1,501 syscalls + 7 ABI_Get_* + 46 tombstones + 1 data export, 100.0% named params)
///       - 2,781 non-exported internal `ntdll.dll` routines (`NtDllInternals.h`, 0 `sub_*`/`nullsub_*`)
///       - 1,520 named `ntdll.dll` global variables (`NtDllGlobals.h`, 0 unnamed; +1,195 archived PDB string literals)
///       - 221 active Hyper-V Ring -1 hypercalls (`NtHypercalls.h`, `hvix64.exe` & `hvax64.exe`, TLFS codecs)
///       - 164 VTL1 `securekernel.exe` secure calls + 62 VTL1 syscalls (`NtSecureCalls.h`)
///       Coexists cleanly with `<Windows.h>` and `<winternl.h>` under `/W4 /WX /permissive-`.

// Core primitives, status codes, PDB enums/structs, PEB/TEB, kernel offsets, reference SSNs, ntdll globals/internals, hypercalls & secure calls
#include "NtCommon.h"
#include "NtStatusCodes.h"
#include "NtEnums.h"
#include "NtStructs.h"
#include "NtPebTeb.h"
#include "NtKernelStructs.h"
#include "NtInfoStructs.h"
#include "NtRuntimeStructs.h"
#include "NtConstants.h"
#include "NtSyscallNumbers.h"
#include "NtDllGlobals.h"
#include "NtDllInternals.h"
#include "NtHypercalls.h"
#include "NtSecureCalls.h"
#include "NtIum.h"
#include "NtKernelExports.h"
#include "NtBuildDrift.h"

// Scope A: 490 NT system calls + 490 Zw* aliases
#include "NtAlpc.h"
#include "NtBootFirmware.h"
#include "NtDebugTrace.h"
#include "NtEnclave.h"
#include "NtIo.h"
#include "NtJobSilo.h"
#include "NtMemory.h"
#include "NtMisc.h"
#include "NtObject.h"
#include "NtProcess.h"
#include "NtRegistry.h"
#include "NtSecurity.h"
#include "NtSync.h"
#include "NtSystemInfo.h"
#include "NtThread.h"
#include "NtTimePower.h"
#include "NtTransaction.h"
#include "NtZwAliases.h"

// Scope B: 1,501 Win32k/DXGK system calls + 54 non-syscall win32u.dll exports
#include "Win32uTypes.h"
#include "Win32uComposition.h"
#include "Win32uDxgk.h"
#include "Win32uGdi.h"
#include "Win32uUser.h"
#include "Win32uExports.h"

// Scope C: Remaining 1,543 ntdll.dll PE exports (Rtl*, Ldr*, Csr*, Tp*, Etw*, Dbg*, Alpc*, Wnf*, CRT, data)
#include "NtAlpcRtl.h"
#include "NtCrt.h"
#include "NtCsr.h"
#include "NtDbg.h"
#include "NtEtw.h"
#include "NtExportsMisc.h"
#include "NtLdr.h"
#include "NtRtlMemory.h"
#include "NtRtlMisc.h"
#include "NtRtlProcess.h"
#include "NtRtlSecurity.h"
#include "NtRtlStrings.h"
#include "NtRtlSync.h"
#include "NtThreadPool.h"
#include "NtWnf.h"
