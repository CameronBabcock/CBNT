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
#include "../Layers/LayerCommon.h"

export module cbnt.layers.core;

export import cbnt.core;

export using ::GUID;

export namespace CbNt::Layers
{
    using ::CbNt::Layers::ExportKind;
    using ::CbNt::Layers::DocStatus;
    using ::CbNt::Layers::AbiSource;
    using ::CbNt::Layers::FComplex;
    using ::CbNt::Layers::DComplex;
    using ::CbNt::Layers::VariantValue;
    using ::CbNt::Layers::HostAddrEntry20;
    using ::CbNt::Layers::CryptPkcs8ImportParams;
    using ::CbNt::Layers::LComplex;
    using ::CbNt::Layers::CrtComplex;
    using ::CbNt::Layers::IoRingRegisteredBuffer;
    using ::CbNt::Layers::IoRingHandleRef;
    using ::CbNt::Layers::IoRingBufferRef;
    using ::CbNt::Layers::ExportDescriptor;
    using ::CbNt::Layers::LayerModuleDescriptor;
    using ::CbNt::Layers::IsSemanticTypedSource;
    using ::CbNt::Layers::IsOracleVerifiedSource;
    using ::CbNt::Layers::ScopedLastErrorPreserve;
    using ::CbNt::Layers::AcquireSystemModule;
    using ::CbNt::Layers::ResolveLayerExportCached;
    using ::CbNt::Layers::ResolveLayerOrdinalCached;
    using ::CbNt::Layers::FindExportByName;
    using ::CbNt::Layers::FindExportByOrdinal;
    using ::CbNt::Layers::IsRetiredForwarder;
}
