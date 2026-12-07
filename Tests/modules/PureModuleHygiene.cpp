/// @file PureModuleHygiene.cpp
/// @brief Zero-#include C++23 module translation unit proving that `import cbnt;`
///        exports the complete Native + Layers API with ZERO preprocessor macro leakage.

import cbnt;

// None of these notorious <Windows.h> / NT preprocessor macros may escape the module!
#if defined(min) || defined(max)
    #error "min/max macro leaked from C++23 module!"
#endif
#if defined(CreateFile) || defined(GetObject) || defined(CopyMemory) || defined(ZeroMemory)
    #error "Win32 API macro leaked from C++23 module!"
#endif
#if defined(STATUS_SUCCESS) || defined(NT_SUCCESS) || defined(InitializeObjectAttributes)
    #error "NT macro leaked from C++23 module!"
#endif
#if defined(MemoryBasicInformation) || defined(ProcessorInformation)
    #error "InformationClass macro leaked from C++23 module!"
#endif

static_assert(CbNt::Native::NtStatusCode::Success == 0);
static_assert(CbNt::Layers::kTotalLayerExports == 14764U);
static_assert(CbNt::Layers::kTotalCallableExports == 14483U);
static_assert(CbNt::Layers::kTotalTypedWrappers == 14483U);
static_assert(CbNt::Layers::kTotalSemanticTypedWrappers == 14483U);
static_assert(CbNt::Layers::kTotalOracleSlotWrappers == 0U);
static_assert(CbNt::Layers::kTotalDataExports == 17U);
static_assert(CbNt::Layers::kTotalRetiredForwarders == 264U);
static_assert(CbNt::Layers::kTotalUntypedExports == 0U);
static_assert(CbNt::Native::NtStatusToString(CbNt::Native::NtStatusCode::Success).size() == 7U);
static_assert(CbNt::Native::NtStatusToString(CbNt::Native::NtStatusCode::Success)[0U] == 'S');
static_assert(CbNt::Native::HvStatusToString(CbNt::Native::HvStatusCode::Success).size() == 7U);
static_assert(CbNt::Native::HvStatusToString(CbNt::Native::HvStatusCode::Success)[0U] == 'S');
static_assert(CbNt::Layers::KernelBase::kExportCount == 2037U);
static_assert(sizeof(CbNt::Layers::FComplex) == 8U);
static_assert(sizeof(CbNt::Layers::DComplex) == 16U);
static_assert(sizeof(CbNt::Layers::IoRingRegisteredBuffer) == 8U);

unsigned long PureModuleVerifyLiveCalls(unsigned long long* outTick, void** outNamedObjDir, unsigned long* outCrc32)
{
    const auto os = CbNt::Native::QueryLiveOsBuildInfo();
    const auto tick = CbNt::Layers::Kernel32::InvokeGetTickCount64();
    if (outTick != nullptr && tick.has_value())
    {
        *outTick = *tick;
    }

    void* dir = nullptr;
    const auto stDir = CbNt::Layers::KernelBase::InvokeBaseGetNamedObjectDirectory(&dir);
    if (outNamedObjDir != nullptr && stDir.has_value() && *stDir >= 0)
    {
        *outNamedObjDir = dir;
    }

    char msg[9] = { '1', '2', '3', '4', '5', '6', '7', '8', '9' };
    const auto crc = CbNt::Native::InvokeRtlComputeCrc32(0U, msg, 9U);
    if (outCrc32 != nullptr && crc.has_value())
    {
        *outCrc32 = static_cast<unsigned long>(*crc);
    }

    return static_cast<unsigned long>(os.buildNumber);
}
