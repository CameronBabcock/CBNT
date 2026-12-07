#pragma once

/// @file CBNT.h
/// @brief Umbrella consumer header for the Windows User-Mode API C++23 Header Library.
/// @note Consumers only need to add the Include/ directory to their Visual Studio
///       AdditionalIncludeDirectories; no CMake or code-generation step is required.

#include "CBNT/Common.h"
#include "advapi32.h"
#include "bcrypt.h"
#include "crypt32.h"
#include "kernel32.h"
#include "kernelbase.h"
#include "ntdll.h"
#include "ole32.h"
#include "sechost.h"
#include "ucrtbase.h"
#include "user32.h"
#include "win32u.h"
#include "ws2_32.h"
