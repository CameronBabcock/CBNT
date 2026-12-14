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
#include "../CBNT/Common.h"
#include "../CBNT/LegacyDigest.h"

export module cbnt.core;

/// @file cbnt.core.ixx
/// @brief C++23 named module exporting CbNt core primitives, StatusCode, LoadError, and RAII handles.

export namespace CbNt
{
    using ::CbNt::NtStatus;
    using ::CbNt::StatusCode;
    using ::CbNt::IsNtSuccess;
    using ::CbNt::IsNtError;
    using ::CbNt::LoadErrorCode;
    using ::CbNt::LoadError;
    using ::CbNt::ScopedModule;
    using ::CbNt::ResolveExport;
    using ::CbNt::ResolveOrdinalExport;
    using ::CbNt::Sha1Context;
    using ::CbNt::Md4Context;
    using ::CbNt::Md5Context;
}
