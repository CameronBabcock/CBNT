module;

#ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
    #define NOMINMAX
#endif
#ifndef UNICODE
    #define UNICODE
#endif
#ifndef _UNICODE
    #define _UNICODE
#endif
#ifndef STRICT
    #define STRICT
#endif
#include "../Layers/WindowsLayers.h"

export module cbnt.layers;

export import cbnt.layers.core;
export import cbnt.kernelbase;
export import cbnt.kernel32;
export import cbnt.user32;
export import cbnt.advapi32;
export import cbnt.sechost;
export import cbnt.bcrypt;
export import cbnt.crypt32;
export import cbnt.ole32;
export import cbnt.ucrtbase;
export import cbnt.ws2_32;
export import cbnt.rpcrt4;
export import cbnt.combase;
export import cbnt.ncrypt;
export import cbnt.dbghelp;
export import cbnt.gdi32full;
export import cbnt.cfgmgr32;
export import cbnt.dnsapi;
export import cbnt.winhttp;
export import cbnt.shlwapi;
export import cbnt.shell32;

export using ::GUID;
export using ::HANDLE;
export using ::HWND;
export using ::HKEY;
export using ::HDC;
export using ::HMENU;
export using ::HMODULE;
export using ::SC_HANDLE;
export using ::DPI_AWARENESS_CONTEXT;
export using ::RECT;
export using ::POINT;
export using ::FILETIME;
export using ::OVERLAPPED;
export using ::SECURITY_ATTRIBUTES;
export using ::MSG;

export namespace CbNt::Layers
{
    using ::CbNt::Layers::kTotalLayerExports;
    using ::CbNt::Layers::kTotalCallableExports;
    using ::CbNt::Layers::kTotalTypedWrappers;
    using ::CbNt::Layers::kTotalSemanticTypedWrappers;
    using ::CbNt::Layers::kTotalOracleSlotWrappers;
    using ::CbNt::Layers::kTotalOracleVerifiedWrappers;
    using ::CbNt::Layers::kTotalDataExports;
    using ::CbNt::Layers::kTotalRetiredForwarders;
    using ::CbNt::Layers::kTotalUntypedExports;
    using ::CbNt::Layers::kTotalForwardedExports;
    using ::CbNt::Layers::kTotalUndocumentedExports;
    using ::CbNt::Layers::kTotalAddedIn26340;
    using ::CbNt::Layers::kAllLayerModules;
}
