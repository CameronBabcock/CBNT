export module cbnt;

/// @file cbnt.ixx
/// @brief Top-level C++23 named module for CBNT (Build 10.0.26340.10032).
///        `import cbnt;` provides all 13,728 verified exports across 12 core DLLs
///        (4,078 ntdll+win32u in CbNt::Native + 9,650 above-ntdll in CbNt::Layers)
///        with zero Win32 macro leakage.

export import cbnt.core;
export import cbnt.native;
export import cbnt.layers;
