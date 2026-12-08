#pragma once

/// @file WindowsKernelNative.h
/// @brief Kernel-mode (`_KERNEL_MODE`) safe umbrella header for Windows 11 Build 10.0.26340.10032.
/// @note Excludes user-mode dynamic module loaders (`GetModuleHandleW` / `LoadLibraryExW`),
///       user-mode RAII wrappers, and `<Windows.h>` when `_KERNEL_MODE` is defined. Includes all
///       layout-verified PDB structs, enums, `NtStatusCode`, reference SSNs, Ring -1 hypercalls,
///       VTL1 secure calls, VTL1 IUM/SKCI tables, `ntoskrnl.exe` exports, and `24H2 -> 26H2` drift.

#include "NtCommon.h"
#include "NtStatusCodes.h"
#include "NtEnums.h"
#include "NtConstants.h"
#include "NtStructs.h"
#include "NtKernelStructs.h"
#include "NtInfoStructs.h"
#include "NtRuntimeStructs.h"
#include "NtSyscallNumbers.h"
#include "NtHypercalls.h"
#include "NtSecureCalls.h"
#include "NtIum.h"
#include "NtKernelExports.h"
#include "NtBuildDrift.h"
