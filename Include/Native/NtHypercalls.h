#pragma once

/// @file NtHypercalls.h
/// @brief Macro-free ISO C++23 Ring -1 Hyper-V hypercall interface definitions, TLFS input/result
///        register codecs, `static_assert`-verified typed TLFS payload structs, `HvStatusCode`
///        constants, and complete verified dispatch table catalog extracted from retail `hvix64.exe`
///        (Intel VMX) and `hvax64.exe` (AMD SVM) on Windows 11 Build 10.0.26340.10032 (x64), cross-checked
///        against instruction-level RSDS-matched PDB symbols from `winhvr.sys`, `winhv.sys`, `vid.sys`,
///        `ntoskrnl.exe`, and `securekernel.exe`.
/// @note All 221 active hypercalls (across 306 table slots at RVA `0x2000`) have identical
///       codes, flags, and fixed/rep input & output byte sizes across Intel (`hvix64.exe`) and AMD (`hvax64.exe`).
///       - 170 names verified directly from first-party PDB call sites (`winhvr.sys`: 103, `ntoskrnl.exe`: 48, `securekernel.exe`: 12, `vid.sys`: 4, `winhv.sys`: 3)
///       - 48 canonical Microsoft TLFS `HvCall*` names
///       - 3 undocumented root-partition slots honestly labeled `HvCallSlot_0xXXXX`
///       - 7 extended hypercalls (`0x8000`-`0x8006`) from `vid!VidExtHypercallExtendedDispatchTable`
/// @warning Ring -1 hypervisor interface reference (`vmcall` / `vmmcall` require Ring 0 / CPL 0).
///          NOT directly callable from VTL0 Ring 3 user mode. Hypervisor RVAs and undocumented slot
///          codes are version-tagged to Build 10.0.26340.10032.

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{
/// @brief 16-bit Hyper-V hypercall completion status code (`HV_STATUS` per Microsoft TLFS).
using HvStatus = std::uint16_t;

/// @brief Standard Hyper-V hypercall result status constants (Microsoft Hyper-V TLFS).
struct HvStatusCode
{
    constexpr static HvStatus Success = 0x0000U;
    constexpr static HvStatus InvalidHypercallCode = 0x0002U;
    constexpr static HvStatus InvalidHypercallInput = 0x0003U;
    constexpr static HvStatus InvalidAlignment = 0x0004U;
    constexpr static HvStatus InvalidParameter = 0x0005U;
    constexpr static HvStatus AccessDenied = 0x0006U;
    constexpr static HvStatus InvalidPartitionState = 0x0007U;
    constexpr static HvStatus OperationDenied = 0x0008U;
    constexpr static HvStatus UnknownProperty = 0x0009U;
    constexpr static HvStatus PropertyValueOutOfRange = 0x000AU;
    constexpr static HvStatus InsufficientMemory = 0x000BU;
    constexpr static HvStatus PartitionTooDeep = 0x000CU;
    constexpr static HvStatus InvalidPartitionId = 0x000DU;
    constexpr static HvStatus InvalidVpIndex = 0x000EU;
    constexpr static HvStatus NotFound = 0x0010U;
    constexpr static HvStatus InvalidPortId = 0x0011U;
    constexpr static HvStatus InvalidConnectionId = 0x0012U;
    constexpr static HvStatus InsufficientBuffers = 0x0013U;
    constexpr static HvStatus NotAcknowledged = 0x0014U;
    constexpr static HvStatus InvalidVpState = 0x0015U;
    constexpr static HvStatus Acknowledged = 0x0016U;
    constexpr static HvStatus InvalidSaveRestoreState = 0x0017U;
    constexpr static HvStatus InvalidSynicState = 0x0018U;
    constexpr static HvStatus ObjectInUse = 0x0019U;
    constexpr static HvStatus InvalidProximityDomainInfo = 0x001AU;
    constexpr static HvStatus NoData = 0x001BU;
    constexpr static HvStatus Inactive = 0x001CU;
    constexpr static HvStatus NoResources = 0x001DU;
    constexpr static HvStatus FeatureUnavailable = 0x001EU;
    constexpr static HvStatus PartialPacket = 0x001FU;
    constexpr static HvStatus ProcessorFeatureNotSupported = 0x0020U;
    constexpr static HvStatus ProcessorCacheLineFlushSizeIncompatible = 0x0030U;
    constexpr static HvStatus InsufficientBuffer = 0x0033U;
    constexpr static HvStatus IncompatibleProcessor = 0x0037U;
    constexpr static HvStatus InsufficientDeviceDomains = 0x0038U;
    constexpr static HvStatus CpuidFeatureValidationError = 0x003CU;
    constexpr static HvStatus CpuidXsaveFeatureValidationError = 0x003DU;
    constexpr static HvStatus ProcessorStartupTimeout = 0x003EU;
    constexpr static HvStatus SmxEnabled = 0x003FU;
    constexpr static HvStatus InvalidLpIndex = 0x0041U;
    constexpr static HvStatus InvalidRegisterValue = 0x0050U;
    constexpr static HvStatus InvalidVtlState = 0x0051U;
    constexpr static HvStatus NxNotDetected = 0x0055U;
    constexpr static HvStatus InvalidDeviceId = 0x0057U;
    constexpr static HvStatus InvalidDeviceState = 0x0058U;
    constexpr static HvStatus PendingPageRequests = 0x0059U;
    constexpr static HvStatus PageRequestInvalid = 0x0060U;
    constexpr static HvStatus KeyAlreadyExists = 0x0065U;
    constexpr static HvStatus DeviceAlreadyInDomain = 0x0066U;
    constexpr static HvStatus InvalidCpuGroupId = 0x006FU;
    constexpr static HvStatus InvalidCpuGroupState = 0x0070U;
    constexpr static HvStatus OperationFailed = 0x0071U;
    constexpr static HvStatus NotAllowedWithNestedVirtActive = 0x0072U;
    constexpr static HvStatus InsufficientRootMemory = 0x0073U;
    constexpr static HvStatus EventBufferAlreadyFreed = 0x0074U;
    constexpr static HvStatus Timeout = 0x0078U;
    constexpr static HvStatus VtlAlreadyEnabled = 0x0086U;
    constexpr static HvStatus NotPresent = 0x0099U;
};

/// @brief Returns true when a Hyper-V status code equals `HvStatusCode::Success`.
[[nodiscard]] constexpr bool IsHvSuccess(const HvStatus status) noexcept
{
    return status == HvStatusCode::Success;
}

/// @brief Returns the canonical TLFS symbolic name for a Hyper-V `HvStatus` code, or `"Unknown"`.
[[nodiscard]] constexpr std::string_view HvStatusToString(const HvStatus status) noexcept
{
    switch (status)
    {
        case HvStatusCode::Success: return "Success";
        case HvStatusCode::InvalidHypercallCode: return "InvalidHypercallCode";
        case HvStatusCode::InvalidHypercallInput: return "InvalidHypercallInput";
        case HvStatusCode::InvalidAlignment: return "InvalidAlignment";
        case HvStatusCode::InvalidParameter: return "InvalidParameter";
        case HvStatusCode::AccessDenied: return "AccessDenied";
        case HvStatusCode::InvalidPartitionState: return "InvalidPartitionState";
        case HvStatusCode::OperationDenied: return "OperationDenied";
        case HvStatusCode::UnknownProperty: return "UnknownProperty";
        case HvStatusCode::PropertyValueOutOfRange: return "PropertyValueOutOfRange";
        case HvStatusCode::InsufficientMemory: return "InsufficientMemory";
        case HvStatusCode::PartitionTooDeep: return "PartitionTooDeep";
        case HvStatusCode::InvalidPartitionId: return "InvalidPartitionId";
        case HvStatusCode::InvalidVpIndex: return "InvalidVpIndex";
        case HvStatusCode::NotFound: return "NotFound";
        case HvStatusCode::InvalidPortId: return "InvalidPortId";
        case HvStatusCode::InvalidConnectionId: return "InvalidConnectionId";
        case HvStatusCode::InsufficientBuffers: return "InsufficientBuffers";
        case HvStatusCode::NotAcknowledged: return "NotAcknowledged";
        case HvStatusCode::InvalidVpState: return "InvalidVpState";
        case HvStatusCode::Acknowledged: return "Acknowledged";
        case HvStatusCode::InvalidSaveRestoreState: return "InvalidSaveRestoreState";
        case HvStatusCode::InvalidSynicState: return "InvalidSynicState";
        case HvStatusCode::ObjectInUse: return "ObjectInUse";
        case HvStatusCode::InvalidProximityDomainInfo: return "InvalidProximityDomainInfo";
        case HvStatusCode::NoData: return "NoData";
        case HvStatusCode::Inactive: return "Inactive";
        case HvStatusCode::NoResources: return "NoResources";
        case HvStatusCode::FeatureUnavailable: return "FeatureUnavailable";
        case HvStatusCode::PartialPacket: return "PartialPacket";
        case HvStatusCode::ProcessorFeatureNotSupported: return "ProcessorFeatureNotSupported";
        case HvStatusCode::ProcessorCacheLineFlushSizeIncompatible: return "ProcessorCacheLineFlushSizeIncompatible";
        case HvStatusCode::InsufficientBuffer: return "InsufficientBuffer";
        case HvStatusCode::IncompatibleProcessor: return "IncompatibleProcessor";
        case HvStatusCode::InsufficientDeviceDomains: return "InsufficientDeviceDomains";
        case HvStatusCode::CpuidFeatureValidationError: return "CpuidFeatureValidationError";
        case HvStatusCode::CpuidXsaveFeatureValidationError: return "CpuidXsaveFeatureValidationError";
        case HvStatusCode::ProcessorStartupTimeout: return "ProcessorStartupTimeout";
        case HvStatusCode::SmxEnabled: return "SmxEnabled";
        case HvStatusCode::InvalidLpIndex: return "InvalidLpIndex";
        case HvStatusCode::InvalidRegisterValue: return "InvalidRegisterValue";
        case HvStatusCode::InvalidVtlState: return "InvalidVtlState";
        case HvStatusCode::NxNotDetected: return "NxNotDetected";
        case HvStatusCode::InvalidDeviceId: return "InvalidDeviceId";
        case HvStatusCode::InvalidDeviceState: return "InvalidDeviceState";
        case HvStatusCode::PendingPageRequests: return "PendingPageRequests";
        case HvStatusCode::PageRequestInvalid: return "PageRequestInvalid";
        case HvStatusCode::KeyAlreadyExists: return "KeyAlreadyExists";
        case HvStatusCode::DeviceAlreadyInDomain: return "DeviceAlreadyInDomain";
        case HvStatusCode::InvalidCpuGroupId: return "InvalidCpuGroupId";
        case HvStatusCode::InvalidCpuGroupState: return "InvalidCpuGroupState";
        case HvStatusCode::OperationFailed: return "OperationFailed";
        case HvStatusCode::NotAllowedWithNestedVirtActive: return "NotAllowedWithNestedVirtActive";
        case HvStatusCode::InsufficientRootMemory: return "InsufficientRootMemory";
        case HvStatusCode::EventBufferAlreadyFreed: return "EventBufferAlreadyFreed";
        case HvStatusCode::Timeout: return "Timeout";
        case HvStatusCode::VtlAlreadyEnabled: return "VtlAlreadyEnabled";
        case HvStatusCode::NotPresent: return "NotPresent";
        default: return "Unknown";
    }
}

static_assert(HvStatusToString(HvStatusCode::Success) == "Success");
static_assert(HvStatusToString(HvStatusCode::AccessDenied) == "AccessDenied");

/// @brief Bit-exact 64-bit x64 hypercall input control value (`RCX`, TLFS `HV_X64_HYPERCALL_INPUT`).
struct HvCallInputControl
{
    std::uint64_t raw{ 0U };

    /// @brief Encodes a TLFS hypercall input control value without compiler-dependent bitfields.
    [[nodiscard]] constexpr static HvCallInputControl Make(
        const std::uint16_t callCode,
        const bool isFast = false,
        const std::uint16_t repCount = 0U,
        const std::uint16_t repStartIndex = 0U,
        const std::uint16_t varHeaderQwords = 0U,
        const bool isNested = false) noexcept
    {
        std::uint64_t value = static_cast<std::uint64_t>(callCode);
        if (isFast)
        {
            value |= (1ULL << 16U);
        }
        value |= (static_cast<std::uint64_t>(varHeaderQwords & 0x1FFU) << 17U);
        if (isNested)
        {
            value |= (1ULL << 31U);
        }
        value |= (static_cast<std::uint64_t>(repCount & 0xFFFU) << 32U);
        value |= (static_cast<std::uint64_t>(repStartIndex & 0xFFFU) << 48U);
        return HvCallInputControl{ value };
    }

    [[nodiscard]] constexpr std::uint16_t CallCode() const noexcept
    {
        return static_cast<std::uint16_t>(raw & 0xFFFFULL);
    }

    [[nodiscard]] constexpr bool IsFast() const noexcept
    {
        return ((raw >> 16U) & 1ULL) != 0ULL;
    }

    [[nodiscard]] constexpr std::uint16_t VarHeaderQwords() const noexcept
    {
        return static_cast<std::uint16_t>((raw >> 17U) & 0x1FFULL);
    }

    [[nodiscard]] constexpr bool IsNested() const noexcept
    {
        return ((raw >> 31U) & 1ULL) != 0ULL;
    }

    [[nodiscard]] constexpr std::uint16_t RepCount() const noexcept
    {
        return static_cast<std::uint16_t>((raw >> 32U) & 0xFFFULL);
    }

    [[nodiscard]] constexpr std::uint16_t RepStartIndex() const noexcept
    {
        return static_cast<std::uint16_t>((raw >> 48U) & 0xFFFULL);
    }
};

/// @brief Bit-exact 64-bit x64 hypercall result value (`RAX`, TLFS `HV_HYPERCALL_RESULT_VALUE`).
struct HvCallResultValue
{
    std::uint64_t raw{ 0U };

    [[nodiscard]] constexpr HvStatus Status() const noexcept
    {
        return static_cast<HvStatus>(raw & 0xFFFFULL);
    }

    [[nodiscard]] constexpr bool Succeeded() const noexcept
    {
        return Status() == HvStatusCode::Success;
    }

    [[nodiscard]] constexpr std::uint16_t ElementsProcessed() const noexcept
    {
        return static_cast<std::uint16_t>((raw >> 32U) & 0xFFFULL);
    }
};

static_assert(sizeof(HvCallInputControl) == 8U);
static_assert(sizeof(HvCallResultValue) == 8U);

/// @brief Clean-room provenance tag documenting how a hypercall name was derived.
enum class HypercallProvenance : std::uint8_t
{
    MicrosoftTlfs = 0U,
    NtKernelCallerPdb = 1U,
    SecureKernelCallerPdb = 2U,
    DispatchTableSlotOnly = 3U,
    WinHvrPdb = 4U,
    WinHvPdb = 5U,
    VidDispatchPdb = 6U,
};

/// @brief Read-only metadata descriptor for one active Hyper-V hypercall entry.
struct HypercallDescriptor
{
    std::uint16_t code{ 0U };
    std::string_view name{};
    std::uint32_t hvix64Rva{ 0U };
    std::uint32_t hvax64Rva{ 0U };
    std::uint16_t dispatchFlags{ 0U };
    std::uint16_t fixedInputBytes{ 0U };
    std::uint16_t repInputBytes{ 0U };
    std::uint16_t fixedOutputBytes{ 0U };
    std::uint16_t repOutputBytes{ 0U };
    bool isRep{ false };
    bool hasFastKernelCaller{ false };
    bool isIcfAliased{ false };
    HypercallProvenance provenance{ HypercallProvenance::MicrosoftTlfs };
    std::string_view primaryCaller{};
};

/// @brief Read-only descriptor for an extended hypercall (`0x8000`+ range, `vid!VidExtHypercallExtendedDispatchTable`).
struct ExtendedHypercallDescriptor
{
    std::uint16_t code{ 0U };
    std::string_view name{};
    std::string_view handlerSymbol{};
    std::uint16_t fixedInputBytes{ 0U };
    std::uint16_t repInputBytes{ 0U };
    std::uint16_t fixedOutputBytes{ 0U };
    std::uint16_t repOutputBytes{ 0U };
    bool isRep{ false };
};

// ---------------------------------------------------------------------------
// Clean-room Microsoft Hyper-V TLFS Primitive Aliases & PDB Metadata Structs
// ---------------------------------------------------------------------------

using HvPartitionId = std::uint64_t;
using HvVpIndex = std::uint32_t;
using HvVtl = std::uint8_t;
using HvGpa = std::uint64_t;
using HvGva = std::uint64_t;
using HvGpaPageNumber = std::uint64_t;
using HvSpaPageNumber = std::uint64_t;
using HvAddressSpaceId = std::uint64_t;
using HvInterruptVector = std::uint32_t;
using HvRegisterName = std::uint32_t;
using HvCpuGroupId = std::uint64_t;
using HvPortId = std::uint32_t;
using HvConnectionId = std::uint32_t;
using HvGvaRange = std::uint64_t;
using HvGpaPageRange = std::uint64_t;

inline constexpr HvPartitionId HvPartitionIdInvalid = 0ULL;
inline constexpr HvPartitionId HvPartitionIdSelf = ~0ULL;
inline constexpr HvVpIndex HvVpIndexSelf = 0xFFFFFFFEU;
inline constexpr HvVpIndex HvAnyVp = 0xFFFFFFFFU;

/// @brief TLFS `HV_INPUT_VTL` (1 byte: bits 0..3 target VTL, bit 4 useTargetVtl).
struct HvInputVtl
{
    std::uint8_t raw{ 0U };

    [[nodiscard]] constexpr static HvInputVtl ForVtl(const HvVtl vtl) noexcept
    {
        return HvInputVtl{ static_cast<std::uint8_t>((vtl & 0x0FU) | 0x10U) };
    }
};

/// @brief TLFS `HV_PROXIMITY_DOMAIN_INFO` (8 bytes).
struct alignas(8) HvProximityDomainInfo
{
    std::uint32_t id{ 0U };
    std::uint32_t flags{ 0U };
};

/// @brief TLFS `HV_VP_SET` fixed 16-byte header (followed by variable bank bitmasks when `format == 0`).
struct alignas(8) HvVpSetHeader
{
    std::uint64_t format{ 0ULL };
    std::uint64_t validBankMask{ 0ULL };
};

/// @brief TLFS `HV_REGISTER_VALUE` (16-byte register payload, `repOutputBytes` of `HvCallGetVpRegisters`).
struct alignas(8) HvRegisterValue
{
    std::uint64_t low64{ 0ULL };
    std::uint64_t high64{ 0ULL };
};

/// @brief TLFS `HV_REGISTER_ASSOC` (32 bytes, `repInputBytes` of `HvCallSetVpRegisters`).
struct alignas(8) HvRegisterAssoc
{
    HvRegisterName name{ 0U };
    std::uint32_t reserved0{ 0U };
    std::uint64_t reserved1{ 0ULL };
    HvRegisterValue value{};
};

/// @brief PDB-verified mirror of `nt!_HV_DETAILS` (16 bytes).
struct HvDetails
{
    std::array<std::uint32_t, 4U> data{};
};

/// @brief PDB-verified mirror of `nt!_HV_PARTITION_PRIVILEGE_MASK` (8 bytes).
struct HvPartitionPrivilegeMask
{
    std::uint64_t asUint64{ 0ULL };
};

/// @brief PDB-verified mirror of `nt!_HV_X64_HYPERVISOR_FEATURES` (16 bytes).
struct HvX64HypervisorFeatures
{
    HvPartitionPrivilegeMask partitionPrivileges{};
    std::uint32_t featureFlags0{ 0U };
    std::uint32_t featureFlags1{ 0U };
};

/// @brief TLFS `HV_INITIAL_VP_CONTEXT` (224 bytes, x64 VP bootstrap state for `HvCallEnableVpVtl` / `HvCallStartVirtualProcessor`).
struct alignas(8) HvInitialVpContext
{
    std::uint64_t rip{ 0ULL };
    std::uint64_t rsp{ 0ULL };
    std::uint64_t rflags{ 0ULL };
    std::array<std::uint64_t, 2U> cs{};
    std::array<std::uint64_t, 2U> ds{};
    std::array<std::uint64_t, 2U> es{};
    std::array<std::uint64_t, 2U> fs{};
    std::array<std::uint64_t, 2U> gs{};
    std::array<std::uint64_t, 2U> ss{};
    std::array<std::uint64_t, 2U> tr{};
    std::array<std::uint64_t, 2U> ldtr{};
    std::array<std::uint64_t, 2U> idtr{};
    std::array<std::uint64_t, 2U> gdtr{};
    std::uint64_t efer{ 0ULL };
    std::uint64_t cr0{ 0ULL };
    std::uint64_t cr3{ 0ULL };
    std::uint64_t cr4{ 0ULL };
    std::uint64_t msrCrPat{ 0ULL };
};

/// @brief TLFS `HV_MESSAGE` (256 bytes: 16-byte header + 240-byte payload).
struct alignas(8) HvMessage
{
    std::uint32_t messageType{ 0U };
    std::uint8_t payloadSize{ 0U };
    std::uint8_t messageFlags{ 0U };
    std::uint16_t reserved{ 0U };
    std::uint64_t sender{ 0ULL };
    std::array<std::uint8_t, 240U> payload{};
};

/// @brief TLFS `HV_CPUID_LEAF_INFO` (24 bytes, `repInputBytes` of `HvCallGetVpCpuidValues`).
struct alignas(8) HvCpuidLeafInfo
{
    std::uint32_t eax{ 0U };
    std::uint32_t ecx{ 0U };
    std::uint64_t xfem{ 0ULL };
    std::uint64_t xss{ 0ULL };
};

/// @brief TLFS `HV_CPUID_RESULT` (16 bytes, `repOutputBytes` of `HvCallGetVpCpuidValues`).
struct HvCpuidResult
{
    std::uint32_t eax{ 0U };
    std::uint32_t ebx{ 0U };
    std::uint32_t ecx{ 0U };
    std::uint32_t edx{ 0U };
};

// ---------------------------------------------------------------------------
// Typed Hypercall Input / Output Payload Structs (static_assert-locked below
// against retail hvix64.exe & hvax64.exe dispatch table byte widths!)
// ---------------------------------------------------------------------------

struct HvInputSwitchVirtualAddressSpace
{
    HvAddressSpaceId addressSpace{ 0ULL };
};

struct HvInputFlushVirtualAddressSpace
{
    HvAddressSpaceId addressSpace{ 0ULL };
    std::uint64_t flags{ 0ULL };
    std::uint64_t processorMask{ 0ULL };
};

struct HvInputFlushVirtualAddressList
{
    HvAddressSpaceId addressSpace{ 0ULL };
    std::uint64_t flags{ 0ULL };
    std::uint64_t processorMask{ 0ULL };
};

struct HvInputGetLogicalProcessorRunTime
{
    std::uint64_t reservedOrLpIndex{ 0ULL };
};

struct HvOutputGetLogicalProcessorRunTime
{
    std::uint64_t globalTime{ 0ULL };
    std::uint64_t localRunTime{ 0ULL };
    std::uint64_t hypervisorRunTime{ 0ULL };
    std::uint64_t globalRunTime{ 0ULL };
};

struct HvInputNotifyLongSpinWait
{
    std::uint32_t spinCount{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputSendSyntheticClusterIpi
{
    HvInterruptVector vector{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t processorMask{ 0ULL };
};

struct HvInputModifyVtlProtectionMask
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t mapFlags{ 0U };
    HvInputVtl targetVtl{};
    std::array<std::uint8_t, 3U> reserved{};
};

struct HvInputEnablePartitionVtl
{
    HvPartitionId partitionId{ 0ULL };
    HvVtl targetVtl{ 0U };
    std::uint8_t flags{ 0U };
    std::uint16_t reservedZ0{ 0U };
    std::uint32_t reservedZ1{ 0U };
};

struct HvInputDisablePartitionVtl
{
    HvPartitionId partitionId{ 0ULL };
    HvVtl targetVtl{ 0U };
    std::array<std::uint8_t, 7U> reserved{};
};

struct HvInputEnableVpVtl
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    HvVtl targetVtl{ 0U };
    std::array<std::uint8_t, 3U> reserved{};
    HvInitialVpContext vpContext{};
};

struct HvInputDisableVpVtl
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    HvVtl targetVtl{ 0U };
    std::array<std::uint8_t, 3U> reserved{};
};

struct HvInputFlushVirtualAddressSpaceEx
{
    HvAddressSpaceId addressSpace{ 0ULL };
    std::uint64_t flags{ 0ULL };
    HvVpSetHeader vpSet{};
};

struct HvInputFlushVirtualAddressListEx
{
    HvAddressSpaceId addressSpace{ 0ULL };
    std::uint64_t flags{ 0ULL };
    HvVpSetHeader vpSet{};
};

struct HvInputSendSyntheticClusterIpiEx
{
    HvInterruptVector vector{ 0U };
    std::uint32_t reserved{ 0U };
    HvVpSetHeader vpSet{};
};

struct HvInputCreatePartition
{
    std::uint64_t flags{ 0ULL };
    HvProximityDomainInfo proximityDomainInfo{};
    std::uint32_t compatibilityVersion{ 0U };
    std::uint32_t reserved{ 0U };
    std::array<std::uint64_t, 4U> partitionProperties{};
};

struct HvOutputCreatePartition
{
    HvPartitionId newPartitionId{ 0ULL };
};

struct HvInputInitializePartition
{
    HvPartitionId partitionId{ 0ULL };
};

struct HvInputFinalizePartition
{
    HvPartitionId partitionId{ 0ULL };
};

struct HvInputDeletePartition
{
    HvPartitionId partitionId{ 0ULL };
};

struct HvInputGetPartitionProperty
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t propertyCode{ 0U };
    std::uint32_t padding{ 0U };
};

struct HvOutputGetPartitionProperty
{
    std::uint64_t propertyValue{ 0ULL };
};

struct HvInputSetPartitionProperty
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t propertyCode{ 0U };
    std::uint32_t padding{ 0U };
    std::uint64_t propertyValue{ 0ULL };
};

struct HvOutputGetPartitionId
{
    HvPartitionId partitionId{ 0ULL };
};

struct HvInputGetNextChildPartition
{
    HvPartitionId parentPartitionId{ 0ULL };
    HvPartitionId previousChildPartitionId{ 0ULL };
};

struct HvOutputGetNextChildPartition
{
    HvPartitionId nextChildPartitionId{ 0ULL };
};

struct HvInputDepositMemory
{
    HvPartitionId partitionId{ 0ULL };
};

struct HvInputWithdrawMemory
{
    HvPartitionId partitionId{ 0ULL };
    HvProximityDomainInfo proximityDomainInfo{};
};

struct HvInputGetMemoryBalance
{
    HvPartitionId partitionId{ 0ULL };
    HvProximityDomainInfo proximityDomainInfo{};
};

struct HvOutputGetMemoryBalance
{
    std::uint64_t mappedPageCount{ 0ULL };
    std::uint64_t unmappedPageCount{ 0ULL };
};

struct HvInputMapGpaPages
{
    HvPartitionId targetPartitionId{ 0ULL };
    HvGpaPageNumber targetGpaBase{ 0ULL };
    std::uint32_t mapFlags{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputUnmapGpaPages
{
    HvPartitionId targetPartitionId{ 0ULL };
    HvGpaPageNumber targetGpaBase{ 0ULL };
    std::uint32_t unmapFlags{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputInstallIntercept
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t accessType{ 0U };
    std::uint32_t interceptType{ 0U };
    std::uint64_t interceptParameter{ 0ULL };
};

struct HvInputCreateVp
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t padding{ 0U };
    HvProximityDomainInfo proximityDomainInfo{};
    std::uint64_t flags{ 0ULL };
    std::uint64_t subnodeAndReserved{ 0ULL };
};

struct HvInputDeleteVp
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputGetVpRegisters
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    HvInputVtl inputVtl{};
    std::array<std::uint8_t, 3U> reserved{};
};

struct HvInputSetVpRegisters
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    HvInputVtl inputVtl{};
    std::array<std::uint8_t, 3U> reserved{};
};

struct HvInputTranslateVirtualAddress
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t controlFlags{ 0ULL };
    HvGpaPageNumber gvaPage{ 0ULL };
};

struct HvOutputTranslateVirtualAddress
{
    std::uint64_t translationResult{ 0ULL };
    HvGpaPageNumber gpaPage{ 0ULL };
};

struct HvOutputTranslateVirtualAddressEx
{
    std::uint64_t translationResult{ 0ULL };
    HvGpaPageNumber gpaPage{ 0ULL };
    std::array<std::uint64_t, 6U> extendedOverlayAndCache{};
};

struct HvInputPostMessage
{
    HvConnectionId connectionId{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint32_t messageType{ 0U };
    std::uint32_t payloadSize{ 0U };
    std::array<std::uint8_t, 240U> payload{};
};

struct HvInputSignalEvent
{
    HvConnectionId connectionId{ 0U };
    std::uint16_t flagNumber{ 0U };
    std::uint16_t reservedZ{ 0U };
};

struct HvInputStartVirtualProcessor
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    HvVtl targetVtl{ 0U };
    std::array<std::uint8_t, 3U> reserved{};
    HvInitialVpContext vpContext{};
};

struct HvInputGetVpIndexFromApicId
{
    HvPartitionId partitionId{ 0ULL };
    HvVtl targetVtl{ 0U };
    std::array<std::uint8_t, 7U> reserved{};
};

struct HvInputFlushGuestPhysicalAddressSpace
{
    HvAddressSpaceId addressSpace{ 0ULL };
    std::uint64_t flags{ 0ULL };
};

struct HvInputFlushGuestPhysicalAddressList
{
    HvAddressSpaceId addressSpace{ 0ULL };
    std::uint64_t flags{ 0ULL };
};

struct HvOutputCreateCpuGroup
{
    HvCpuGroupId cpuGroupId{ 0ULL };
};

struct HvInputDeleteCpuGroup
{
    HvCpuGroupId cpuGroupId{ 0ULL };
};

struct HvInputGetCpuGroupProperty
{
    HvCpuGroupId cpuGroupId{ 0ULL };
    std::uint32_t propertyCode{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvOutputGetCpuGroupProperty
{
    std::uint64_t propertyValue{ 0ULL };
};

struct HvInputSetCpuGroupProperty
{
    HvCpuGroupId cpuGroupId{ 0ULL };
    std::uint32_t propertyCode{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t propertyValue{ 0ULL };
};

struct HvInputSignalEventDirect
{
    HvPartitionId targetPartition{ 0ULL };
    HvVpIndex targetVp{ 0U };
    HvVtl targetVtl{ 0U };
    std::uint8_t targetSint{ 0U };
    std::uint16_t flagNumber{ 0U };
};

struct HvOutputSignalEventDirect
{
    std::uint8_t newlySignaled{ 0U };
    std::array<std::uint8_t, 7U> reserved{};
};

struct HvInputPostMessageDirect
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    HvVtl vtl{ 0U };
    std::array<std::uint8_t, 3U> padding0{};
    std::uint32_t sintIndex{ 0U };
    std::uint32_t padding1{ 0U };
    HvMessage message{};
};

struct HvInputModifySparseGpaPageHostVisibility
{
    HvPartitionId targetPartitionId{ 0ULL };
    std::uint32_t hostVisibility{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputMapVpStatePage
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint16_t type{ 0U };
    HvInputVtl inputVtl{};
    std::uint8_t flags{ 0U };
    std::uint64_t reserved{ 0ULL };
};

struct HvOutputMapVpStatePage
{
    HvGpaPageNumber mapLocation{ 0ULL };
};

struct HvInputUnmapVpStatePage
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint16_t type{ 0U };
    HvInputVtl inputVtl{};
    std::uint8_t reserved{ 0U };
};

struct HvInputGetVpCpuidValues
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t flags{ 0U };
    std::uint64_t reserved{ 0ULL };
};

struct HvInputSetHwWatchdogConfig
{
    std::uint8_t enabledAndFlags{ 0U };
};

struct HvInputPinUnpinGpaPageRanges
{
    std::uint64_t reserved{ 0ULL };
};

// --- Extended TLFS payload structs (v0.2.0: GPA I/O, SynIC ports, EventLog, Stats, LP/NUMA, IOMMU/Device domains, DispatchVp) ---
struct HvInputReadGpa
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t cacheControl{ 0U };
    HvGpa baseGpa{ 0ULL };
    std::uint32_t byteCount{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvOutputReadGpa
{
    std::uint32_t accessResult{ 0U };
    std::uint32_t reserved{ 0U };
    std::array<std::uint8_t, 16U> data{};
};

struct HvInputWriteGpa
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t byteCount{ 0U };
    HvGpa baseGpa{ 0ULL };
    std::uint32_t cacheControl{ 0U };
    std::uint32_t reserved{ 0U };
    std::array<std::uint8_t, 16U> data{};
};

struct HvOutputWriteGpa
{
    std::uint32_t accessResult{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputClearVirtualInterrupt
{
    HvPartitionId partitionId{ 0ULL };
};

struct HvInputCreatePort
{
    HvPartitionId portPartitionId{ 0ULL };
    std::uint32_t portId{ 0U };
    std::uint16_t portType{ 0U };
    std::uint16_t padding{ 0U };
    HvPartitionId connectionPartitionId{ 0ULL };
    std::array<std::uint64_t, 4U> portInfo{};
};

struct HvInputDeletePort
{
    HvPartitionId portPartitionId{ 0ULL };
    std::uint32_t portId{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputConnectPort
{
    HvPartitionId connectionPartitionId{ 0ULL };
    std::uint32_t connectionId{ 0U };
    std::uint32_t reserved{ 0U };
    HvPartitionId portPartitionId{ 0ULL };
    std::uint32_t portId{ 0U };
    std::uint32_t reserved2{ 0U };
    std::array<std::uint64_t, 5U> connectionInfo{};
};

struct HvInputGetPortProperty
{
    HvPartitionId portPartitionId{ 0ULL };
    std::uint32_t portId{ 0U };
    std::uint32_t propertyCode{ 0U };
    std::uint64_t reserved{ 0ULL };
};

struct HvOutputGetPortProperty
{
    std::uint64_t propertyValue{ 0ULL };
};

struct HvInputSetPortProperty
{
    HvPartitionId portPartitionId{ 0ULL };
    std::uint32_t portId{ 0U };
    std::uint32_t propertyCode{ 0U };
    std::uint64_t propertyValue{ 0ULL };
    std::uint64_t reserved{ 0ULL };
};

struct HvInputDisconnectPort
{
    HvPartitionId connectionPartitionId{ 0ULL };
    std::uint32_t connectionId{ 0U };
    std::uint32_t isDoorbell{ 0U };
};

struct HvInputInitializeEventLogBufferGroup
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t maximumBufferCount{ 0U };
    std::uint32_t bufferSizeInPages{ 0U };
    std::uint32_t threshold{ 0U };
    std::uint32_t timeSource{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t physicalAddress{ 0ULL };
};

struct HvInputFinalizeEventLogBufferGroup
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputCreateEventLogBuffer
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t bufferIndex{ 0U };
    std::uint32_t proximityDomainId{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputDeleteEventLogBuffer
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t bufferIndex{ 0U };
};

struct HvInputUnmapEventLogBuffer
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t bufferIndex{ 0U };
    std::uint64_t reserved{ 0ULL };
};

struct HvInputReleaseEventLogBuffer
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t bufferIndex{ 0U };
};

struct HvInputFlushEventLogBuffer
{
    std::uint32_t eventLogType{ 0U };
    std::uint32_t bufferIndex{ 0U };
};

struct HvInputMapStatsPage
{
    std::uint32_t statsObjectType{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t objectIdentity{ 0ULL };
    std::uint64_t secondaryIdentity{ 0ULL };
};

struct HvOutputMapStatsPage
{
    HvGpaPageNumber mapLocation{ 0ULL };
};

struct HvInputUnmapStatsPage
{
    std::uint32_t statsObjectType{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t objectIdentity{ 0ULL };
    std::uint64_t secondaryIdentity{ 0ULL };
};

struct HvGpaMappingElement
{
    HvGpaPageNumber targetGpaPage{ 0ULL };
    HvGpaPageNumber sourceGpaPage{ 0ULL };
};

struct HvInputMapSparseGpaPages
{
    HvPartitionId targetPartitionId{ 0ULL };
    std::uint32_t mapFlags{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputAddLogicalProcessor
{
    std::uint32_t logicalProcessorIndex{ 0U };
    std::uint32_t apicId{ 0U };
    std::uint32_t proximityDomainId{ 0U };
    std::uint32_t flags{ 0U };
};

struct HvOutputAddLogicalProcessor
{
    std::array<std::uint64_t, 7U> processorInfo{};
};

struct HvInputRemoveLogicalProcessor
{
    std::uint32_t logicalProcessorIndex{ 0U };
    std::uint32_t flags{ 0U };
    std::uint64_t reserved{ 0ULL };
};

struct HvInputQueryNumaDistance
{
    std::uint32_t node1{ 0U };
    std::uint32_t node2{ 0U };
};

struct HvOutputQueryNumaDistance
{
    std::uint64_t distance{ 0ULL };
};

struct HvInputSetLogicalProcessorProperty
{
    std::uint32_t logicalProcessorIndex{ 0U };
    std::uint32_t propertyCode{ 0U };
    std::array<std::uint64_t, 4U> propertyValue{};
};

struct HvInputGetLogicalProcessorProperty
{
    std::uint32_t logicalProcessorIndex{ 0U };
    std::uint32_t propertyCode{ 0U };
};

struct HvOutputGetLogicalProcessorProperty
{
    std::array<std::uint64_t, 4U> propertyValue{};
};

struct HvInputAttachDevice
{
    HvPartitionId targetPartitionId{ 0ULL };
    std::uint64_t deviceId{ 0ULL };
    std::uint32_t logicalId{ 0U };
    std::uint32_t flags{ 0U };
    std::uint64_t baseAddress{ 0ULL };
    std::uint64_t reserved{ 0ULL };
};

struct HvInputDetachDevice
{
    HvPartitionId partitionId{ 0ULL };
    std::uint64_t deviceId{ 0ULL };
};

struct HvInputEnterSleepState
{
    std::uint32_t sleepState{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputNotifyStandbyTransition
{
    std::uint32_t transitionState{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputNotifyPartitionEvent
{
    std::uint32_t eventCode{ 0U };
    std::uint32_t reserved{ 0U };
};

struct HvInputCreateDeviceDomain
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t deviceDomainId{ 0U };
    std::uint32_t flags{ 0U };
    std::uint64_t domainProperties{ 0ULL };
    std::uint64_t reserved{ 0ULL };
};

struct HvInputAttachDeviceDomain
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t deviceDomainId{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t deviceId{ 0ULL };
    std::uint64_t flags{ 0ULL };
};

struct HvInputDetachDeviceDomain
{
    HvPartitionId partitionId{ 0ULL };
    std::uint64_t deviceId{ 0ULL };
};

struct HvInputDeleteDeviceDomain
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t deviceDomainId{ 0U };
    std::uint32_t reserved{ 0U };
    std::uint64_t flags{ 0ULL };
};

struct HvInputFlushDeviceDomain
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t deviceDomainId{ 0U };
    std::uint32_t flags{ 0U };
    std::uint64_t reserved{ 0ULL };
    std::uint64_t reserved2{ 0ULL };
};

struct HvInputAddPhysicalMemory
{
    HvSpaPageNumber basePage{ 0ULL };
    std::uint64_t pageCount{ 0ULL };
};

struct HvInputRemovePhysicalMemory
{
    HvSpaPageNumber basePage{ 0ULL };
    std::uint64_t pageCount{ 0ULL };
};

struct HvInputCompleteIntercept
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t flags{ 0U };
};

/// @brief Binary-verified root-scheduler VP dispatch input (`0x00C2`, `winhvr!WinHvpVpDispatchLoop`).
struct HvInputDispatchVp
{
    HvPartitionId partitionId{ 0ULL };
    HvVpIndex vpIndex{ 0U };
    std::uint32_t flags{ 0U };
    std::uint64_t timeSlice{ 0ULL };
    std::uint64_t specCtrl{ 0ULL };
};

/// @brief Binary-verified root-scheduler VP dispatch output (`0x00C2`).
struct HvOutputDispatchVp
{
    std::uint32_t dispatchState{ 0U };
    std::uint32_t dispatchEvent{ 0U };
};

/// @brief Binary-verified LP performance state counter update input (`0x00EE`, `ntoskrnl!HvlUpdatePerformanceStateCountersForLp`).
struct HvInputUpdatePerformanceStateCountersForLp
{
    std::uint32_t logicalProcessorIndex{ 0U };
    std::uint32_t flags{ 0U };
};

struct HvInputWakeVirtualProcessors
{
    HvPartitionId partitionId{ 0ULL };
    std::uint64_t processorMask{ 0ULL };
    std::uint64_t flags{ 0ULL };
};

/// @brief Input payload for `HvCallGetVpSetFromMda` (`0x00E5`, 24 B; verified via TLFS & `WinHvPlatform!WHvApi::Hypercall::GetVpSetFromMda`).
struct HvInputGetVpSetFromMda
{
    HvPartitionId targetPartition{ 0ULL };
    std::uint64_t destinationAddress{ 0ULL };
    std::uint8_t targetVtl{ 0U };
    std::uint8_t logicalDestinationMode{ 0U };
    std::uint16_t reservedZ0{ 0U };
    std::uint32_t reservedZ1{ 0U };
};

/// @brief Output payload for `HvCallGetVpSetFromMda` (`0x00E5`, 272 B = 16 B `HV_VP_SET` header + 32x 64-bit banks).
struct HvOutputGetVpSetFromMda
{
    std::uint64_t format{ 0ULL };
    std::uint64_t validBankMask{ 0ULL };
    std::uint64_t bankContents[32]{};
};

/// @brief Input payload for `HvCallMemoryMappedIoRead` (`0x0106`, 16 B; MIT `microsoft/openvmm` + `hvix64+0x28EAD0`).
struct HvInputMemoryMappedIoRead
{
    std::uint64_t gpa{ 0ULL };
    std::uint32_t accessWidth{ 0U };
    std::uint32_t reservedZ0{ 0U };
};

/// @brief Output payload for `HvCallMemoryMappedIoRead` (`0x0106`, 64 B; MIT `microsoft/openvmm` + `hvix64+0x28EAD0`).
struct HvOutputMemoryMappedIoRead
{
    std::uint8_t data[64]{};
};

/// @brief Input payload for `HvCallMemoryMappedIoWrite` (`0x0107`, 80 B; MIT `microsoft/openvmm` + `hvix64+0x28EB60`).
struct HvInputMemoryMappedIoWrite
{
    std::uint64_t gpa{ 0ULL };
    std::uint32_t accessWidth{ 0U };
    std::uint32_t reservedZ0{ 0U };
    std::uint8_t data[64]{};
};

/// @brief Input header for `HvCallSetPartitionPropertyEx` (`0x010A`, 24 B variable-input; official Microsoft TLFS).
struct HvInputSetPartitionPropertyEx
{
    HvPartitionId partitionId{ 0ULL };
    std::uint32_t propertyCode{ 0U };
    std::uint32_t reservedZ0{ 0U };
    std::uint64_t propertyArgument{ 0ULL };
};

/// @brief Input payload for `HvCallDisableHypEx` (`0x010F`, 16 B; Microsoft `hvgdk_mini.h` + `hvix64+0x27FAC0`).
struct HvInputDisableHypEx
{
    std::uint64_t flags{ 0ULL };
    std::uint64_t reservedZ0{ 0ULL };
};

// ---------------------------------------------------------------------------
// Dispatch-table width-locked payload structs for remaining active hypercalls
// (exact byte widths verified against both hvix64.exe & hvax64.exe; internal
// field layouts are unpublished in public TLFS and kept honestly opaque).
// ---------------------------------------------------------------------------
/// @brief Rep input element payload for `HvCallFlushVirtualAddressList` (`0x0003`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushVirtualAddressListElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallUpdateHvClock` (`0x0005`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUpdateHvClock
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallUpdateSecFw` (`0x0007`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUpdateSecFw
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallParkLogicalProcessors` (`0x0009`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputParkLogicalProcessors
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallInvokeHypervisorDebugger` (`0x000A`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputInvokeHypervisorDebugger
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallModifyVtlProtectionMask` (`0x000C`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputModifyVtlProtectionMaskElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallFlushVirtualAddressListEx` (`0x0014`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushVirtualAddressListExElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallGetHypervisorPatchInformation` (`0x0016`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetHypervisorPatchInformation
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed output payload for `HvCallGetHypervisorPatchInformation` (`0x0016`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetHypervisorPatchInformation
{
    std::uint8_t payload[4096]{};
};

/// @brief Fixed input payload for `HvCallMapImagePages` (`0x0017`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapImagePages
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallMapImagePages` (`0x0017`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapImagePagesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallCommitImagePages` (`0x0018`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCommitImagePages
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallWritePerfRegister` (`0x001B`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputWritePerfRegister
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallReadPerfRegister` (`0x001C`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReadPerfRegister
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallReadPerfRegister` (`0x001C`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputReadPerfRegister
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallDepositMemory` (`0x0048`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDepositMemoryElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep output element payload for `HvCallWithdrawMemory` (`0x0049`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputWithdrawMemoryElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallMapGpaPages` (`0x004B`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapGpaPagesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallGetVpRegisters` (`0x0050`, 4 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetVpRegistersElement
{
    std::uint8_t payload[4]{};
};

/// @brief Rep output element payload for `HvCallGetVpRegisters` (`0x0050`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetVpRegistersElement
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallSetVpRegisters` (`0x0051`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetVpRegistersElement
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallAssertVirtualInterruptLegacy` (`0x0055`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAssertVirtualInterruptLegacy
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallSavePartitionState` (`0x005E`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSavePartitionState
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallSavePartitionState` (`0x005E`, 4088 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputSavePartitionState
{
    std::uint8_t payload[4088]{};
};

/// @brief Fixed input payload for `HvCallRestorePartitionState` (`0x005F`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRestorePartitionState
{
    std::uint8_t payload[4096]{};
};

/// @brief Fixed output payload for `HvCallRestorePartitionState` (`0x005F`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputRestorePartitionState
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallMapEventLogBuffer` (`0x0064`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapEventLogBuffer
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallMapEventLogBuffer` (`0x0064`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputMapEventLogBuffer
{
    std::uint8_t payload[4096]{};
};

/// @brief Fixed input payload for `HvCallSetEventLogGroupSources` (`0x0066`, 544 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetEventLogGroupSources
{
    std::uint8_t payload[544]{};
};

/// @brief Fixed input payload for `HvCallPostDebugData` (`0x0069`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPostDebugData
{
    std::uint8_t payload[4096]{};
};

/// @brief Fixed output payload for `HvCallPostDebugData` (`0x0069`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputPostDebugData
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallRetrieveDebugData` (`0x006A`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRetrieveDebugData
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallRetrieveDebugData` (`0x006A`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputRetrieveDebugData
{
    std::uint8_t payload[4096]{};
};

/// @brief Fixed input payload for `HvCallResetDebugSession` (`0x006B`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputResetDebugSession
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallResetDebugSession` (`0x006B`, 48 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputResetDebugSession
{
    std::uint8_t payload[48]{};
};

/// @brief Rep input element payload for `HvCallMapSparseGpaPages` (`0x006E`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapSparseGpaPagesElement
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallSetHvDebugProperty` (`0x006F`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetHvDebugProperty
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallGetSystemInformation` (`0x007B`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetSystemInformation
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallGetSystemInformation` (`0x007B`, 1032 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetSystemInformation
{
    std::uint8_t payload[1032]{};
};

/// @brief Fixed input payload for `HvCallMapDeviceInterrupt` (`0x007C`, 72 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapDeviceInterrupt
{
    std::uint8_t payload[72]{};
};

/// @brief Fixed output payload for `HvCallMapDeviceInterrupt` (`0x007C`, 56 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputMapDeviceInterrupt
{
    std::uint8_t payload[56]{};
};

/// @brief Fixed input payload for `HvCallUnmapDeviceInterrupt` (`0x007D`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnmapDeviceInterrupt
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallRetargetDeviceInterrupt` (`0x007E`, 56 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRetargetDeviceInterrupt
{
    std::uint8_t payload[56]{};
};

/// @brief Fixed input payload for `HvCallRetargetDeviceInterruptEx` (`0x007F`, 56 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRetargetDeviceInterruptEx
{
    std::uint8_t payload[56]{};
};

/// @brief Fixed output payload for `HvCallRetargetDeviceInterruptEx` (`0x007F`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputRetargetDeviceInterruptEx
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallAssertDeviceInterrupt` (`0x0080`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAssertDeviceInterrupt
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallPrepareForHibernate` (`0x0086`, 88 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPrepareForHibernate
{
    std::uint8_t payload[88]{};
};

/// @brief Fixed output payload for `HvCallPrepareForHibernate` (`0x0086`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputPrepareForHibernate
{
    std::uint8_t payload[32]{};
};

/// @brief Rep input element payload for `HvCallGetLogicalProcessorRegisters` (`0x0088`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetLogicalProcessorRegistersElement
{
    std::uint8_t payload[16]{};
};

/// @brief Rep output element payload for `HvCallGetLogicalProcessorRegisters` (`0x0088`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetLogicalProcessorRegistersElement
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallSetLogicalProcessorRegisters` (`0x0089`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetLogicalProcessorRegistersElement
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallQueryAssociatedLpsForMda` (`0x008A`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputQueryAssociatedLpsForMda
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallQueryAssociatedLpsForMda` (`0x008A`, 2056 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputQueryAssociatedLpsForMda
{
    std::uint8_t payload[2056]{};
};

/// @brief Fixed input payload for `HvCallNotifyPortRingEmpty` (`0x008B`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputNotifyPortRingEmpty
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallInjectSyntheticMachineCheckEvent` (`0x008C`, 128 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputInjectSyntheticMachineCheckEvent
{
    std::uint8_t payload[128]{};
};

/// @brief Fixed input payload for `HvCallScrubPartition` (`0x008D`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputScrubPartition
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallCollectLivedump` (`0x008E`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCollectLivedump
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed output payload for `HvCallCollectLivedump` (`0x008E`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputCollectLivedump
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallDisableHypervisor` (`0x008F`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDisableHypervisor
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallModifySparseGpaPages` (`0x0090`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputModifySparseGpaPages
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallModifySparseGpaPages` (`0x0090`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputModifySparseGpaPagesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallRegisterInterceptResult` (`0x0091`, 64 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRegisterInterceptResult
{
    std::uint8_t payload[64]{};
};

/// @brief Fixed input payload for `HvCallUnregisterInterceptResult` (`0x0092`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnregisterInterceptResult
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallAssertVirtualInterrupt` (`0x0094`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAssertVirtualInterrupt
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallCreatePortV2` (`0x0095`, 56 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCreatePortV2
{
    std::uint8_t payload[56]{};
};

/// @brief Fixed input payload for `HvCallConnectPortV2` (`0x0096`, 72 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputConnectPortV2
{
    std::uint8_t payload[72]{};
};

/// @brief Fixed input payload for `HvCallGetSpaPageList` (`0x0097`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetSpaPageList
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed output payload for `HvCallGetSpaPageList` (`0x0097`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetSpaPageList
{
    std::uint8_t payload[4096]{};
};

/// @brief Rep input element payload for `HvCallGetVpIndexFromApicId` (`0x009A`, 4 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetVpIndexFromApicIdElement
{
    std::uint8_t payload[4]{};
};

/// @brief Rep output element payload for `HvCallGetVpIndexFromApicId` (`0x009A`, 4 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetVpIndexFromApicIdElement
{
    std::uint8_t payload[4]{};
};

/// @brief Fixed input payload for `HvCallInitializePowerStatistics` (`0x009B`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputInitializePowerStatistics
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallInitializePowerStatistics` (`0x009B`, 520 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputInitializePowerStatistics
{
    std::uint8_t payload[520]{};
};

/// @brief Fixed input payload for `HvCallSetPowerProperty` (`0x009C`, 536 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetPowerProperty
{
    std::uint8_t payload[536]{};
};

/// @brief Fixed input payload for `HvCallCreatePasidSpace` (`0x009D`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCreatePasidSpace
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallSlot_0x009E` (`0x009E`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSlot_0x009E
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallSetPasidAddressSpace` (`0x009F`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetPasidAddressSpace
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallFlushPasidAddressSpace` (`0x00A0`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushPasidAddressSpace
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallFlushPasidAddressList` (`0x00A1`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushPasidAddressList
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallFlushPasidAddressList` (`0x00A1`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushPasidAddressListElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallAttachPasidSpace` (`0x00A2`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAttachPasidSpace
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallDetachPasidSpace` (`0x00A3`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDetachPasidSpace
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallEnablePasid` (`0x00A4`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputEnablePasid
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallDisablePasid` (`0x00A5`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDisablePasid
{
    std::uint8_t payload[24]{};
};

/// @brief Rep input element payload for `HvCallAcknowledgePageRequest` (`0x00A6`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAcknowledgePageRequestElement
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallCreatePrQueue` (`0x00A7`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCreatePrQueue
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallDeletePrQueue` (`0x00A8`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDeletePrQueue
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallClearPrqStalled` (`0x00A9`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputClearPrqStalled
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallGetDeviceCapabilities` (`0x00AA`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetDeviceCapabilities
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed output payload for `HvCallGetDeviceCapabilities` (`0x00AA`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetDeviceCapabilities
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallSetPhysicalDeviceProperty` (`0x00AB`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetPhysicalDeviceProperty
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallTranslateVirtualAddressEx` (`0x00AC`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputTranslateVirtualAddressEx
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallCheckForIoIntercept` (`0x00AD`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCheckForIoIntercept
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed output payload for `HvCallCheckForIoIntercept` (`0x00AD`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputCheckForIoIntercept
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallSetGpaPageAttributes` (`0x00AE`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetGpaPageAttributes
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallSetGpaPageAttributes` (`0x00AE`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetGpaPageAttributesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallFlushGuestPhysicalAddressList` (`0x00B0`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushGuestPhysicalAddressListElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallMapDeviceGpaPages` (`0x00B3`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapDeviceGpaPages
{
    std::uint8_t payload[40]{};
};

/// @brief Rep input element payload for `HvCallMapDeviceGpaPages` (`0x00B3`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapDeviceGpaPagesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallUnmapDeviceGpaPages` (`0x00B4`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnmapDeviceGpaPages
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallGetCpuGroupAffinity` (`0x00B9`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetCpuGroupAffinity
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallGetCpuGroupAffinity` (`0x00B9`, 280 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetCpuGroupAffinity
{
    std::uint8_t payload[280]{};
};

/// @brief Fixed input payload for `HvCallGetNextCpuGroup` (`0x00BA`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetNextCpuGroup
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallGetNextCpuGroup` (`0x00BA`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetNextCpuGroup
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallGetNextCpuGroupPartition` (`0x00BB`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetNextCpuGroupPartition
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallGetNextCpuGroupPartition` (`0x00BB`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetNextCpuGroupPartition
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallPrecommitGpaPages` (`0x00BE`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPrecommitGpaPages
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallUncommitGpaPages` (`0x00BF`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUncommitGpaPages
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallProcessIommuPrq` (`0x00C3`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputProcessIommuPrq
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallMapDeviceSparsePages` (`0x00C7`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapDeviceSparsePages
{
    std::uint8_t payload[32]{};
};

/// @brief Rep input element payload for `HvCallMapDeviceSparsePages` (`0x00C7`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapDeviceSparsePagesElement
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallUnmapDeviceSparsePages` (`0x00C8`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnmapDeviceSparsePages
{
    std::uint8_t payload[24]{};
};

/// @brief Rep input element payload for `HvCallUnmapDeviceSparsePages` (`0x00C8`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnmapDeviceSparsePagesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallGetGpaPagesAccessState` (`0x00C9`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetGpaPagesAccessState
{
    std::uint8_t payload[24]{};
};

/// @brief Rep output element payload for `HvCallGetGpaPagesAccessState` (`0x00C9`, 1 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetGpaPagesAccessStateElement
{
    std::uint8_t payload[1]{};
};

/// @brief Fixed input payload for `HvCallGetSparseGpaPagesAccessState` (`0x00CA`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetSparseGpaPagesAccessState
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallGetSparseGpaPagesAccessState` (`0x00CA`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetSparseGpaPagesAccessStateElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep output element payload for `HvCallGetSparseGpaPagesAccessState` (`0x00CA`, 1 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetSparseGpaPagesAccessStateElement
{
    std::uint8_t payload[1]{};
};

/// @brief Fixed input payload for `HvCallQueryVtlProtectionMaskRange` (`0x00CC`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputQueryVtlProtectionMaskRange
{
    std::uint8_t payload[24]{};
};

/// @brief Rep output element payload for `HvCallQueryVtlProtectionMaskRange` (`0x00CC`, 4 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputQueryVtlProtectionMaskRangeElement
{
    std::uint8_t payload[4]{};
};

/// @brief Fixed input payload for `HvCallModifyVtlProtectionMaskRange` (`0x00CD`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputModifyVtlProtectionMaskRange
{
    std::uint8_t payload[24]{};
};

/// @brief Rep input element payload for `HvCallModifyVtlProtectionMaskRange` (`0x00CD`, 4 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputModifyVtlProtectionMaskRangeElement
{
    std::uint8_t payload[4]{};
};

/// @brief Fixed input payload for `HvCallConfigureDeviceDomain` (`0x00CE`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputConfigureDeviceDomain
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallFlushDeviceDomainVaList` (`0x00D1`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushDeviceDomainVaList
{
    std::uint8_t payload[32]{};
};

/// @brief Rep input element payload for `HvCallFlushDeviceDomainVaList` (`0x00D1`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputFlushDeviceDomainVaListElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallAcquireSparseGpaPageHostAccess` (`0x00D2`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAcquireSparseGpaPageHostAccess
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallAcquireSparseGpaPageHostAccess` (`0x00D2`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAcquireSparseGpaPageHostAccessElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallReleaseSparseGpaPageHostAccess` (`0x00D3`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReleaseSparseGpaPageHostAccess
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallReleaseSparseGpaPageHostAccess` (`0x00D3`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReleaseSparseGpaPageHostAccessElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallCheckSparseGpaPageVtlAccess` (`0x00D4`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCheckSparseGpaPageVtlAccess
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallCheckSparseGpaPageVtlAccess` (`0x00D4`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCheckSparseGpaPageVtlAccessElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep output element payload for `HvCallCheckSparseGpaPageVtlAccess` (`0x00D4`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputCheckSparseGpaPageVtlAccessElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallAcquireSparseSpaPageHostAccess` (`0x00D7`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAcquireSparseSpaPageHostAccess
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallAcquireSparseSpaPageHostAccess` (`0x00D7`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAcquireSparseSpaPageHostAccessElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallReleaseSparseSpaPageHostAccess` (`0x00D8`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReleaseSparseSpaPageHostAccess
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallReleaseSparseSpaPageHostAccess` (`0x00D8`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReleaseSparseSpaPageHostAccessElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallAcceptGpaPages` (`0x00D9`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAcceptGpaPages
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallUnacceptGpaPages` (`0x00DA`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnacceptGpaPages
{
    std::uint8_t payload[24]{};
};

/// @brief Rep input element payload for `HvCallModifySparseGpaPageHostVisibility` (`0x00DB`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputModifySparseGpaPageHostVisibilityElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallLockSparseGpaPageMapping` (`0x00DC`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputLockSparseGpaPageMapping
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallLockSparseGpaPageMapping` (`0x00DC`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputLockSparseGpaPageMappingElement
{
    std::uint8_t payload[8]{};
};

/// @brief Rep output element payload for `HvCallLockSparseGpaPageMapping` (`0x00DC`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputLockSparseGpaPageMappingElement
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallUnlockSparseGpaPageMapping` (`0x00DD`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnlockSparseGpaPageMapping
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallUnlockSparseGpaPageMapping` (`0x00DD`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnlockSparseGpaPageMappingElement
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallRequestProcessorHalt` (`0x00DE`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRequestProcessorHalt
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallGetInterceptData` (`0x00DF`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetInterceptData
{
    std::uint8_t payload[16]{};
};

/// @brief Rep output element payload for `HvCallGetInterceptData` (`0x00DF`, 1 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetInterceptDataElement
{
    std::uint8_t payload[1]{};
};

/// @brief Fixed input payload for `HvCallQueryDeviceInterruptTarget` (`0x00E0`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputQueryDeviceInterruptTarget
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed output payload for `HvCallQueryDeviceInterruptTarget` (`0x00E0`, 304 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputQueryDeviceInterruptTarget
{
    std::uint8_t payload[304]{};
};

/// @brief Fixed input payload for `HvCallGetVpState` (`0x00E3`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetVpState
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed output payload for `HvCallGetVpState` (`0x00E3`, 200 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetVpState
{
    std::uint8_t payload[200]{};
};

/// @brief Fixed input payload for `HvCallSetVpState` (`0x00E4`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetVpState
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallCreateIptBuffers` (`0x00E7`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCreateIptBuffers
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallCreateIptBuffers` (`0x00E7`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputCreateIptBuffers
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallDeleteIptBuffers` (`0x00E8`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDeleteIptBuffers
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallControlHypervisorIptTrace` (`0x00E9`, 2080 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputControlHypervisorIptTrace
{
    std::uint8_t payload[2080]{};
};

/// @brief Fixed output payload for `HvCallControlHypervisorIptTrace` (`0x00E9`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputControlHypervisorIptTrace
{
    std::uint8_t payload[4096]{};
};

/// @brief Fixed input payload for `HvCallReserveDeviceInterrupt` (`0x00EA`, 56 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReserveDeviceInterrupt
{
    std::uint8_t payload[56]{};
};

/// @brief Fixed input payload for `HvCallPersistDevice` (`0x00EB`, 40 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPersistDevice
{
    std::uint8_t payload[40]{};
};

/// @brief Fixed input payload for `HvCallUnpersistDevice` (`0x00EC`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnpersistDevice
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallPersistDeviceInterrupt` (`0x00ED`, 48 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPersistDeviceInterrupt
{
    std::uint8_t payload[48]{};
};

/// @brief Fixed output payload for `HvCallPersistDeviceInterrupt` (`0x00ED`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputPersistDeviceInterrupt
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallImportIsolatedPages` (`0x00EF`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputImportIsolatedPages
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallImportIsolatedPages` (`0x00EF`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputImportIsolatedPagesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallCompleteIsolatedImport` (`0x00F1`, 3344 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputCompleteIsolatedImport
{
    std::uint8_t payload[3344]{};
};

/// @brief Fixed input payload for `HvCallIssueSnpPspGuestRequest` (`0x00F2`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputIssueSnpPspGuestRequest
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallSignalEventWithSchedulerAssist` (`0x00F3`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSignalEventWithSchedulerAssist
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallSignalEventWithSchedulerAssist` (`0x00F3`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputSignalEventWithSchedulerAssist
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallGetVpCpuidValues` (`0x00F4`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetVpCpuidValuesElement
{
    std::uint8_t payload[24]{};
};

/// @brief Rep output element payload for `HvCallGetVpCpuidValues` (`0x00F4`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetVpCpuidValuesElement
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallSlot_0x00F5` (`0x00F5`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSlot_0x00F5Element
{
    std::uint8_t payload[8]{};
};

/// @brief Rep output element payload for `HvCallSlot_0x00F5` (`0x00F5`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputSlot_0x00F5Element
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallSubsumeInitializedMemory` (`0x00FB`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSubsumeInitializedMemory
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallSubsumeInitializedMemory` (`0x00FB`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSubsumeInitializedMemoryElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallSubsumeVp` (`0x00FC`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSubsumeVp
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallSlot_0x00FF` (`0x00FF`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSlot_0x00FF
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallSlot_0x00FF` (`0x00FF`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSlot_0x00FFElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallSetDeviceCapabilities` (`0x0100`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetDeviceCapabilities
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallGetPartitionPropertyEx` (`0x0101`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetPartitionPropertyEx
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed output payload for `HvCallGetPartitionPropertyEx` (`0x0101`, 4072 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetPartitionPropertyEx
{
    std::uint8_t payload[4072]{};
};

/// @brief Fixed input payload for `HvCallGetGpaRangesAccessState` (`0x0102`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputGetGpaRangesAccessState
{
    std::uint8_t payload[32]{};
};

/// @brief Rep output element payload for `HvCallGetGpaRangesAccessState` (`0x0102`, 1 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputGetGpaRangesAccessStateElement
{
    std::uint8_t payload[1]{};
};

/// @brief Fixed input payload for `HvCallRestoreTime` (`0x0103`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputRestoreTime
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallQueryAssociatedProcessors` (`0x0104`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputQueryAssociatedProcessors
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed output payload for `HvCallQueryAssociatedProcessors` (`0x0104`, 272 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputQueryAssociatedProcessors
{
    std::uint8_t payload[272]{};
};

/// @brief Fixed input payload for `HvCallQueryPartitionReservedPages` (`0x0105`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputQueryPartitionReservedPages
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed output payload for `HvCallQueryPartitionReservedPages` (`0x0105`, 4096 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvOutputQueryPartitionReservedPages
{
    std::uint8_t payload[4096]{};
};

/// @brief Rep input element payload for `HvCallMapDmaRanges` (`0x0108`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputMapDmaRangesElement
{
    std::uint8_t payload[16]{};
};

/// @brief Rep input element payload for `HvCallUnmapDmaRanges` (`0x0109`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnmapDmaRangesElement
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallAttachPrQueue` (`0x010B`, 24 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputAttachPrQueue
{
    std::uint8_t payload[24]{};
};

/// @brief Fixed input payload for `HvCallDetachPrQueue` (`0x010C`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputDetachPrQueue
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallReserveDeviceDomainAttachment` (`0x010D`, 32 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputReserveDeviceDomainAttachment
{
    std::uint8_t payload[32]{};
};

/// @brief Fixed input payload for `HvCallUnreserveDeviceDomainAttachment` (`0x010E`, 16 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnreserveDeviceDomainAttachment
{
    std::uint8_t payload[16]{};
};

/// @brief Fixed input payload for `HvCallPinGpaPageRanges` (`0x0112`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPinGpaPageRanges
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallPinGpaPageRanges` (`0x0112`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputPinGpaPageRangesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallUnpinGpaPageRanges` (`0x0113`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnpinGpaPageRanges
{
    std::uint8_t payload[8]{};
};

/// @brief Rep input element payload for `HvCallUnpinGpaPageRanges` (`0x0113`, 8 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputUnpinGpaPageRangesElement
{
    std::uint8_t payload[8]{};
};

/// @brief Fixed input payload for `HvCallSetCpuGroupAffinity` (`0x0115`, 280 B, `hvix64`/`hvax64` dispatch-table-locked).
struct HvInputSetCpuGroupAffinity
{
    std::uint8_t payload[280]{};
};


static_assert(sizeof(HvDetails) == 16U);
static_assert(sizeof(HvPartitionPrivilegeMask) == 8U);
static_assert(sizeof(HvX64HypervisorFeatures) == 16U);
static_assert(sizeof(HvInitialVpContext) == 224U);
static_assert(sizeof(HvMessage) == 256U);
} // namespace CbNt::Native

namespace CbNt::Native::Builds::Win11_26340_10032
{
/// @brief Summary counts for the Build 10.0.26340.10032 x64 Hyper-V hypercall dispatch table.
struct HypercallsSummary
{
    constexpr static std::uint32_t TableRva = 0x2000U;
    constexpr static std::size_t TableSlots = 306U;
    constexpr static std::size_t ActiveHypercalls = 221U;
    constexpr static std::size_t ExtendedHypercalls = 7U;
    constexpr static std::size_t NamedHypercalls = 218U;
    constexpr static std::size_t TlfsNamedCount = 48U;
    constexpr static std::size_t WinHvrPdbNamedCount = 103U;
    constexpr static std::size_t WinHvPdbNamedCount = 3U;
    constexpr static std::size_t VidDispatchPdbNamedCount = 4U;
    constexpr static std::size_t NtKernelPdbNamedCount = 48U;
    constexpr static std::size_t SecureKernelPdbNamedCount = 12U;
    constexpr static std::size_t SlotOnlyCount = 3U;
    constexpr static std::size_t RepHypercalls = 53U;
    constexpr static std::size_t DirectKernelEdges = 285U;
    constexpr static std::size_t IntelAmdAbiDiffs = 0U;
    constexpr static std::size_t TypedPayloadHypercalls = 221U;
    constexpr static std::size_t AutoSizedPayloadStructs = 197U;
};

/// @brief Strongly-typed enum of all 221 active Hyper-V hypercall codes (Build 10.0.26340.10032).
enum class HypercallCode : std::uint16_t
{
    HvCallSwitchVirtualAddressSpace = 0x0001U,
    HvCallFlushVirtualAddressSpace = 0x0002U,
    HvCallFlushVirtualAddressList = 0x0003U,
    HvCallGetLogicalProcessorRunTime = 0x0004U,
    HvCallUpdateHvClock = 0x0005U,
    HvCallSwitchVirtualAddressSpaceEx = 0x0006U,
    HvCallUpdateSecFw = 0x0007U,
    HvCallNotifyLongSpinWait = 0x0008U,
    HvCallParkLogicalProcessors = 0x0009U,
    HvCallInvokeHypervisorDebugger = 0x000AU,
    HvCallSendSyntheticClusterIpi = 0x000BU,
    HvCallModifyVtlProtectionMask = 0x000CU,
    HvCallEnablePartitionVtl = 0x000DU,
    HvCallDisablePartitionVtl = 0x000EU,
    HvCallEnableVpVtl = 0x000FU,
    HvCallDisableVpVtl = 0x0010U,
    HvCallVtlCall = 0x0011U,
    HvCallVtlReturn = 0x0012U,
    HvCallFlushVirtualAddressSpaceEx = 0x0013U,
    HvCallFlushVirtualAddressListEx = 0x0014U,
    HvCallSendSyntheticClusterIpiEx = 0x0015U,
    HvCallGetHypervisorPatchInformation = 0x0016U,
    HvCallMapImagePages = 0x0017U,
    HvCallCommitImagePages = 0x0018U,
    HvCallWritePerfRegister = 0x001BU,
    HvCallReadPerfRegister = 0x001CU,
    HvCallFlushCache = 0x001DU,
    HvCallCreatePartition = 0x0040U,
    HvCallInitializePartition = 0x0041U,
    HvCallFinalizePartition = 0x0042U,
    HvCallDeletePartition = 0x0043U,
    HvCallGetPartitionProperty = 0x0044U,
    HvCallSetPartitionProperty = 0x0045U,
    HvCallGetPartitionId = 0x0046U,
    HvCallGetNextChildPartition = 0x0047U,
    HvCallDepositMemory = 0x0048U,
    HvCallWithdrawMemory = 0x0049U,
    HvCallGetMemoryBalance = 0x004AU,
    HvCallMapGpaPages = 0x004BU,
    HvCallUnmapGpaPages = 0x004CU,
    HvCallInstallIntercept = 0x004DU,
    HvCallCreateVp = 0x004EU,
    HvCallDeleteVp = 0x004FU,
    HvCallGetVpRegisters = 0x0050U,
    HvCallSetVpRegisters = 0x0051U,
    HvCallTranslateVirtualAddress = 0x0052U,
    HvCallReadGpa = 0x0053U,
    HvCallWriteGpa = 0x0054U,
    HvCallAssertVirtualInterruptLegacy = 0x0055U,
    HvCallClearVirtualInterrupt = 0x0056U,
    HvCallCreatePort = 0x0057U,
    HvCallDeletePort = 0x0058U,
    HvCallConnectPort = 0x0059U,
    HvCallGetPortProperty = 0x005AU,
    HvCallDisconnectPort = 0x005BU,
    HvCallPostMessage = 0x005CU,
    HvCallSignalEvent = 0x005DU,
    HvCallSavePartitionState = 0x005EU,
    HvCallRestorePartitionState = 0x005FU,
    HvCallInitializeEventLogBufferGroup = 0x0060U,
    HvCallFinalizeEventLogBufferGroup = 0x0061U,
    HvCallCreateEventLogBuffer = 0x0062U,
    HvCallDeleteEventLogBuffer = 0x0063U,
    HvCallMapEventLogBuffer = 0x0064U,
    HvCallUnmapEventLogBuffer = 0x0065U,
    HvCallSetEventLogGroupSources = 0x0066U,
    HvCallReleaseEventLogBuffer = 0x0067U,
    HvCallFlushEventLogBuffer = 0x0068U,
    HvCallPostDebugData = 0x0069U,
    HvCallRetrieveDebugData = 0x006AU,
    HvCallResetDebugSession = 0x006BU,
    HvCallMapStatsPage = 0x006CU,
    HvCallUnmapStatsPage = 0x006DU,
    HvCallMapSparseGpaPages = 0x006EU,
    HvCallSetHvDebugProperty = 0x006FU,
    HvCallSetPortProperty = 0x0070U,
    HvCallAddLogicalProcessor = 0x0076U,
    HvCallRemoveLogicalProcessor = 0x0077U,
    HvCallQueryNumaDistance = 0x0078U,
    HvCallSetLogicalProcessorProperty = 0x0079U,
    HvCallGetLogicalProcessorProperty = 0x007AU,
    HvCallGetSystemInformation = 0x007BU,
    HvCallMapDeviceInterrupt = 0x007CU,
    HvCallUnmapDeviceInterrupt = 0x007DU,
    HvCallRetargetDeviceInterrupt = 0x007EU,
    HvCallRetargetDeviceInterruptEx = 0x007FU,
    HvCallAssertDeviceInterrupt = 0x0080U,
    HvCallAttachDevice = 0x0082U,
    HvCallDetachDevice = 0x0083U,
    HvCallEnterSleepState = 0x0084U,
    HvCallNotifyStandbyTransition = 0x0085U,
    HvCallPrepareForHibernate = 0x0086U,
    HvCallNotifyPartitionEvent = 0x0087U,
    HvCallGetLogicalProcessorRegisters = 0x0088U,
    HvCallSetLogicalProcessorRegisters = 0x0089U,
    HvCallQueryAssociatedLpsForMda = 0x008AU,
    HvCallNotifyPortRingEmpty = 0x008BU,
    HvCallInjectSyntheticMachineCheckEvent = 0x008CU,
    HvCallScrubPartition = 0x008DU,
    HvCallCollectLivedump = 0x008EU,
    HvCallDisableHypervisor = 0x008FU,
    HvCallModifySparseGpaPages = 0x0090U,
    HvCallRegisterInterceptResult = 0x0091U,
    HvCallUnregisterInterceptResult = 0x0092U,
    HvCallAssertVirtualInterrupt = 0x0094U,
    HvCallCreatePortV2 = 0x0095U,
    HvCallConnectPortV2 = 0x0096U,
    HvCallGetSpaPageList = 0x0097U,
    HvCallStartVirtualProcessor = 0x0099U,
    HvCallGetVpIndexFromApicId = 0x009AU,
    HvCallInitializePowerStatistics = 0x009BU,
    HvCallSetPowerProperty = 0x009CU,
    HvCallCreatePasidSpace = 0x009DU,
    HvCallSlot_0x009E = 0x009EU,
    HvCallSetPasidAddressSpace = 0x009FU,
    HvCallFlushPasidAddressSpace = 0x00A0U,
    HvCallFlushPasidAddressList = 0x00A1U,
    HvCallAttachPasidSpace = 0x00A2U,
    HvCallDetachPasidSpace = 0x00A3U,
    HvCallEnablePasid = 0x00A4U,
    HvCallDisablePasid = 0x00A5U,
    HvCallAcknowledgePageRequest = 0x00A6U,
    HvCallCreatePrQueue = 0x00A7U,
    HvCallDeletePrQueue = 0x00A8U,
    HvCallClearPrqStalled = 0x00A9U,
    HvCallGetDeviceCapabilities = 0x00AAU,
    HvCallSetPhysicalDeviceProperty = 0x00ABU,
    HvCallTranslateVirtualAddressEx = 0x00ACU,
    HvCallCheckForIoIntercept = 0x00ADU,
    HvCallSetGpaPageAttributes = 0x00AEU,
    HvCallFlushGuestPhysicalAddressSpace = 0x00AFU,
    HvCallFlushGuestPhysicalAddressList = 0x00B0U,
    HvCallCreateDeviceDomain = 0x00B1U,
    HvCallAttachDeviceDomain = 0x00B2U,
    HvCallMapDeviceGpaPages = 0x00B3U,
    HvCallUnmapDeviceGpaPages = 0x00B4U,
    HvCallCreateCpuGroup = 0x00B5U,
    HvCallDeleteCpuGroup = 0x00B6U,
    HvCallGetCpuGroupProperty = 0x00B7U,
    HvCallSetCpuGroupProperty = 0x00B8U,
    HvCallGetCpuGroupAffinity = 0x00B9U,
    HvCallGetNextCpuGroup = 0x00BAU,
    HvCallGetNextCpuGroupPartition = 0x00BBU,
    HvCallAddPhysicalMemory = 0x00BCU,
    HvCallCompleteIntercept = 0x00BDU,
    HvCallPrecommitGpaPages = 0x00BEU,
    HvCallUncommitGpaPages = 0x00BFU,
    HvCallSignalEventDirect = 0x00C0U,
    HvCallPostMessageDirect = 0x00C1U,
    HvCallDispatchVp = 0x00C2U,
    HvCallProcessIommuPrq = 0x00C3U,
    HvCallDetachDeviceDomain = 0x00C4U,
    HvCallDeleteDeviceDomain = 0x00C5U,
    HvCallMapDeviceSparsePages = 0x00C7U,
    HvCallUnmapDeviceSparsePages = 0x00C8U,
    HvCallGetGpaPagesAccessState = 0x00C9U,
    HvCallGetSparseGpaPagesAccessState = 0x00CAU,
    HvCallQueryVtlProtectionMaskRange = 0x00CCU,
    HvCallModifyVtlProtectionMaskRange = 0x00CDU,
    HvCallConfigureDeviceDomain = 0x00CEU,
    HvCallFlushDeviceDomain = 0x00D0U,
    HvCallFlushDeviceDomainVaList = 0x00D1U,
    HvCallAcquireSparseGpaPageHostAccess = 0x00D2U,
    HvCallReleaseSparseGpaPageHostAccess = 0x00D3U,
    HvCallCheckSparseGpaPageVtlAccess = 0x00D4U,
    HvCallAcquireSparseSpaPageHostAccess = 0x00D7U,
    HvCallReleaseSparseSpaPageHostAccess = 0x00D8U,
    HvCallAcceptGpaPages = 0x00D9U,
    HvCallUnacceptGpaPages = 0x00DAU,
    HvCallModifySparseGpaPageHostVisibility = 0x00DBU,
    HvCallLockSparseGpaPageMapping = 0x00DCU,
    HvCallUnlockSparseGpaPageMapping = 0x00DDU,
    HvCallRequestProcessorHalt = 0x00DEU,
    HvCallGetInterceptData = 0x00DFU,
    HvCallQueryDeviceInterruptTarget = 0x00E0U,
    HvCallMapVpStatePage = 0x00E1U,
    HvCallUnmapVpStatePage = 0x00E2U,
    HvCallGetVpState = 0x00E3U,
    HvCallSetVpState = 0x00E4U,
    HvCallGetVpSetFromMda = 0x00E5U,
    HvCallCreateIptBuffers = 0x00E7U,
    HvCallDeleteIptBuffers = 0x00E8U,
    HvCallControlHypervisorIptTrace = 0x00E9U,
    HvCallReserveDeviceInterrupt = 0x00EAU,
    HvCallPersistDevice = 0x00EBU,
    HvCallUnpersistDevice = 0x00ECU,
    HvCallPersistDeviceInterrupt = 0x00EDU,
    HvCallUpdatePerformanceStateCountersForLp = 0x00EEU,
    HvCallImportIsolatedPages = 0x00EFU,
    HvCallCompleteIsolatedImport = 0x00F1U,
    HvCallIssueSnpPspGuestRequest = 0x00F2U,
    HvCallSignalEventWithSchedulerAssist = 0x00F3U,
    HvCallGetVpCpuidValues = 0x00F4U,
    HvCallSlot_0x00F5 = 0x00F5U,
    HvCallSetHwWatchdogConfig = 0x00F6U,
    HvCallRemovePhysicalMemory = 0x00F7U,
    HvCallLogHypervisorSystemConfig = 0x00F8U,
    HvCallSubsumeInitializedMemory = 0x00FBU,
    HvCallSubsumeVp = 0x00FCU,
    HvCallDestroySubsumedContext = 0x00FDU,
    HvCallSlot_0x00FF = 0x00FFU,
    HvCallSetDeviceCapabilities = 0x0100U,
    HvCallGetPartitionPropertyEx = 0x0101U,
    HvCallGetGpaRangesAccessState = 0x0102U,
    HvCallRestoreTime = 0x0103U,
    HvCallQueryAssociatedProcessors = 0x0104U,
    HvCallQueryPartitionReservedPages = 0x0105U,
    HvCallMemoryMappedIoRead = 0x0106U,
    HvCallMemoryMappedIoWrite = 0x0107U,
    HvCallMapDmaRanges = 0x0108U,
    HvCallUnmapDmaRanges = 0x0109U,
    HvCallSetPartitionPropertyEx = 0x010AU,
    HvCallAttachPrQueue = 0x010BU,
    HvCallDetachPrQueue = 0x010CU,
    HvCallReserveDeviceDomainAttachment = 0x010DU,
    HvCallUnreserveDeviceDomainAttachment = 0x010EU,
    HvCallDisableHypEx = 0x010FU,
    HvCallPinGpaPageRanges = 0x0112U,
    HvCallUnpinGpaPageRanges = 0x0113U,
    HvCallWakeVirtualProcessors = 0x0114U,
    HvCallSetCpuGroupAffinity = 0x0115U,
};

/// @brief Scoped `constexpr` uint16_t hypercall code constants (Build 10.0.26340.10032, 221 entries).
struct HvCall
{
    constexpr static std::uint16_t HvCallSwitchVirtualAddressSpace = 0x0001U;
    constexpr static std::uint16_t HvCallFlushVirtualAddressSpace = 0x0002U;
    constexpr static std::uint16_t HvCallFlushVirtualAddressList = 0x0003U;
    constexpr static std::uint16_t HvCallGetLogicalProcessorRunTime = 0x0004U;
    constexpr static std::uint16_t HvCallUpdateHvClock = 0x0005U;
    constexpr static std::uint16_t HvCallSwitchVirtualAddressSpaceEx = 0x0006U;
    constexpr static std::uint16_t HvCallUpdateSecFw = 0x0007U;
    constexpr static std::uint16_t HvCallNotifyLongSpinWait = 0x0008U;
    constexpr static std::uint16_t HvCallParkLogicalProcessors = 0x0009U;
    constexpr static std::uint16_t HvCallInvokeHypervisorDebugger = 0x000AU;
    constexpr static std::uint16_t HvCallSendSyntheticClusterIpi = 0x000BU;
    constexpr static std::uint16_t HvCallModifyVtlProtectionMask = 0x000CU;
    constexpr static std::uint16_t HvCallEnablePartitionVtl = 0x000DU;
    constexpr static std::uint16_t HvCallDisablePartitionVtl = 0x000EU;
    constexpr static std::uint16_t HvCallEnableVpVtl = 0x000FU;
    constexpr static std::uint16_t HvCallDisableVpVtl = 0x0010U;
    constexpr static std::uint16_t HvCallVtlCall = 0x0011U;
    constexpr static std::uint16_t HvCallVtlReturn = 0x0012U;
    constexpr static std::uint16_t HvCallFlushVirtualAddressSpaceEx = 0x0013U;
    constexpr static std::uint16_t HvCallFlushVirtualAddressListEx = 0x0014U;
    constexpr static std::uint16_t HvCallSendSyntheticClusterIpiEx = 0x0015U;
    constexpr static std::uint16_t HvCallGetHypervisorPatchInformation = 0x0016U;
    constexpr static std::uint16_t HvCallMapImagePages = 0x0017U;
    constexpr static std::uint16_t HvCallCommitImagePages = 0x0018U;
    constexpr static std::uint16_t HvCallWritePerfRegister = 0x001BU;
    constexpr static std::uint16_t HvCallReadPerfRegister = 0x001CU;
    constexpr static std::uint16_t HvCallFlushCache = 0x001DU;
    constexpr static std::uint16_t HvCallCreatePartition = 0x0040U;
    constexpr static std::uint16_t HvCallInitializePartition = 0x0041U;
    constexpr static std::uint16_t HvCallFinalizePartition = 0x0042U;
    constexpr static std::uint16_t HvCallDeletePartition = 0x0043U;
    constexpr static std::uint16_t HvCallGetPartitionProperty = 0x0044U;
    constexpr static std::uint16_t HvCallSetPartitionProperty = 0x0045U;
    constexpr static std::uint16_t HvCallGetPartitionId = 0x0046U;
    constexpr static std::uint16_t HvCallGetNextChildPartition = 0x0047U;
    constexpr static std::uint16_t HvCallDepositMemory = 0x0048U;
    constexpr static std::uint16_t HvCallWithdrawMemory = 0x0049U;
    constexpr static std::uint16_t HvCallGetMemoryBalance = 0x004AU;
    constexpr static std::uint16_t HvCallMapGpaPages = 0x004BU;
    constexpr static std::uint16_t HvCallUnmapGpaPages = 0x004CU;
    constexpr static std::uint16_t HvCallInstallIntercept = 0x004DU;
    constexpr static std::uint16_t HvCallCreateVp = 0x004EU;
    constexpr static std::uint16_t HvCallDeleteVp = 0x004FU;
    constexpr static std::uint16_t HvCallGetVpRegisters = 0x0050U;
    constexpr static std::uint16_t HvCallSetVpRegisters = 0x0051U;
    constexpr static std::uint16_t HvCallTranslateVirtualAddress = 0x0052U;
    constexpr static std::uint16_t HvCallReadGpa = 0x0053U;
    constexpr static std::uint16_t HvCallWriteGpa = 0x0054U;
    constexpr static std::uint16_t HvCallAssertVirtualInterruptLegacy = 0x0055U;
    constexpr static std::uint16_t HvCallClearVirtualInterrupt = 0x0056U;
    constexpr static std::uint16_t HvCallCreatePort = 0x0057U;
    constexpr static std::uint16_t HvCallDeletePort = 0x0058U;
    constexpr static std::uint16_t HvCallConnectPort = 0x0059U;
    constexpr static std::uint16_t HvCallGetPortProperty = 0x005AU;
    constexpr static std::uint16_t HvCallDisconnectPort = 0x005BU;
    constexpr static std::uint16_t HvCallPostMessage = 0x005CU;
    constexpr static std::uint16_t HvCallSignalEvent = 0x005DU;
    constexpr static std::uint16_t HvCallSavePartitionState = 0x005EU;
    constexpr static std::uint16_t HvCallRestorePartitionState = 0x005FU;
    constexpr static std::uint16_t HvCallInitializeEventLogBufferGroup = 0x0060U;
    constexpr static std::uint16_t HvCallFinalizeEventLogBufferGroup = 0x0061U;
    constexpr static std::uint16_t HvCallCreateEventLogBuffer = 0x0062U;
    constexpr static std::uint16_t HvCallDeleteEventLogBuffer = 0x0063U;
    constexpr static std::uint16_t HvCallMapEventLogBuffer = 0x0064U;
    constexpr static std::uint16_t HvCallUnmapEventLogBuffer = 0x0065U;
    constexpr static std::uint16_t HvCallSetEventLogGroupSources = 0x0066U;
    constexpr static std::uint16_t HvCallReleaseEventLogBuffer = 0x0067U;
    constexpr static std::uint16_t HvCallFlushEventLogBuffer = 0x0068U;
    constexpr static std::uint16_t HvCallPostDebugData = 0x0069U;
    constexpr static std::uint16_t HvCallRetrieveDebugData = 0x006AU;
    constexpr static std::uint16_t HvCallResetDebugSession = 0x006BU;
    constexpr static std::uint16_t HvCallMapStatsPage = 0x006CU;
    constexpr static std::uint16_t HvCallUnmapStatsPage = 0x006DU;
    constexpr static std::uint16_t HvCallMapSparseGpaPages = 0x006EU;
    constexpr static std::uint16_t HvCallSetHvDebugProperty = 0x006FU;
    constexpr static std::uint16_t HvCallSetPortProperty = 0x0070U;
    constexpr static std::uint16_t HvCallAddLogicalProcessor = 0x0076U;
    constexpr static std::uint16_t HvCallRemoveLogicalProcessor = 0x0077U;
    constexpr static std::uint16_t HvCallQueryNumaDistance = 0x0078U;
    constexpr static std::uint16_t HvCallSetLogicalProcessorProperty = 0x0079U;
    constexpr static std::uint16_t HvCallGetLogicalProcessorProperty = 0x007AU;
    constexpr static std::uint16_t HvCallGetSystemInformation = 0x007BU;
    constexpr static std::uint16_t HvCallMapDeviceInterrupt = 0x007CU;
    constexpr static std::uint16_t HvCallUnmapDeviceInterrupt = 0x007DU;
    constexpr static std::uint16_t HvCallRetargetDeviceInterrupt = 0x007EU;
    constexpr static std::uint16_t HvCallRetargetDeviceInterruptEx = 0x007FU;
    constexpr static std::uint16_t HvCallAssertDeviceInterrupt = 0x0080U;
    constexpr static std::uint16_t HvCallAttachDevice = 0x0082U;
    constexpr static std::uint16_t HvCallDetachDevice = 0x0083U;
    constexpr static std::uint16_t HvCallEnterSleepState = 0x0084U;
    constexpr static std::uint16_t HvCallNotifyStandbyTransition = 0x0085U;
    constexpr static std::uint16_t HvCallPrepareForHibernate = 0x0086U;
    constexpr static std::uint16_t HvCallNotifyPartitionEvent = 0x0087U;
    constexpr static std::uint16_t HvCallGetLogicalProcessorRegisters = 0x0088U;
    constexpr static std::uint16_t HvCallSetLogicalProcessorRegisters = 0x0089U;
    constexpr static std::uint16_t HvCallQueryAssociatedLpsForMda = 0x008AU;
    constexpr static std::uint16_t HvCallNotifyPortRingEmpty = 0x008BU;
    constexpr static std::uint16_t HvCallInjectSyntheticMachineCheckEvent = 0x008CU;
    constexpr static std::uint16_t HvCallScrubPartition = 0x008DU;
    constexpr static std::uint16_t HvCallCollectLivedump = 0x008EU;
    constexpr static std::uint16_t HvCallDisableHypervisor = 0x008FU;
    constexpr static std::uint16_t HvCallModifySparseGpaPages = 0x0090U;
    constexpr static std::uint16_t HvCallRegisterInterceptResult = 0x0091U;
    constexpr static std::uint16_t HvCallUnregisterInterceptResult = 0x0092U;
    constexpr static std::uint16_t HvCallAssertVirtualInterrupt = 0x0094U;
    constexpr static std::uint16_t HvCallCreatePortV2 = 0x0095U;
    constexpr static std::uint16_t HvCallConnectPortV2 = 0x0096U;
    constexpr static std::uint16_t HvCallGetSpaPageList = 0x0097U;
    constexpr static std::uint16_t HvCallStartVirtualProcessor = 0x0099U;
    constexpr static std::uint16_t HvCallGetVpIndexFromApicId = 0x009AU;
    constexpr static std::uint16_t HvCallInitializePowerStatistics = 0x009BU;
    constexpr static std::uint16_t HvCallSetPowerProperty = 0x009CU;
    constexpr static std::uint16_t HvCallCreatePasidSpace = 0x009DU;
    constexpr static std::uint16_t HvCallSlot_0x009E = 0x009EU;
    constexpr static std::uint16_t HvCallSetPasidAddressSpace = 0x009FU;
    constexpr static std::uint16_t HvCallFlushPasidAddressSpace = 0x00A0U;
    constexpr static std::uint16_t HvCallFlushPasidAddressList = 0x00A1U;
    constexpr static std::uint16_t HvCallAttachPasidSpace = 0x00A2U;
    constexpr static std::uint16_t HvCallDetachPasidSpace = 0x00A3U;
    constexpr static std::uint16_t HvCallEnablePasid = 0x00A4U;
    constexpr static std::uint16_t HvCallDisablePasid = 0x00A5U;
    constexpr static std::uint16_t HvCallAcknowledgePageRequest = 0x00A6U;
    constexpr static std::uint16_t HvCallCreatePrQueue = 0x00A7U;
    constexpr static std::uint16_t HvCallDeletePrQueue = 0x00A8U;
    constexpr static std::uint16_t HvCallClearPrqStalled = 0x00A9U;
    constexpr static std::uint16_t HvCallGetDeviceCapabilities = 0x00AAU;
    constexpr static std::uint16_t HvCallSetPhysicalDeviceProperty = 0x00ABU;
    constexpr static std::uint16_t HvCallTranslateVirtualAddressEx = 0x00ACU;
    constexpr static std::uint16_t HvCallCheckForIoIntercept = 0x00ADU;
    constexpr static std::uint16_t HvCallSetGpaPageAttributes = 0x00AEU;
    constexpr static std::uint16_t HvCallFlushGuestPhysicalAddressSpace = 0x00AFU;
    constexpr static std::uint16_t HvCallFlushGuestPhysicalAddressList = 0x00B0U;
    constexpr static std::uint16_t HvCallCreateDeviceDomain = 0x00B1U;
    constexpr static std::uint16_t HvCallAttachDeviceDomain = 0x00B2U;
    constexpr static std::uint16_t HvCallMapDeviceGpaPages = 0x00B3U;
    constexpr static std::uint16_t HvCallUnmapDeviceGpaPages = 0x00B4U;
    constexpr static std::uint16_t HvCallCreateCpuGroup = 0x00B5U;
    constexpr static std::uint16_t HvCallDeleteCpuGroup = 0x00B6U;
    constexpr static std::uint16_t HvCallGetCpuGroupProperty = 0x00B7U;
    constexpr static std::uint16_t HvCallSetCpuGroupProperty = 0x00B8U;
    constexpr static std::uint16_t HvCallGetCpuGroupAffinity = 0x00B9U;
    constexpr static std::uint16_t HvCallGetNextCpuGroup = 0x00BAU;
    constexpr static std::uint16_t HvCallGetNextCpuGroupPartition = 0x00BBU;
    constexpr static std::uint16_t HvCallAddPhysicalMemory = 0x00BCU;
    constexpr static std::uint16_t HvCallCompleteIntercept = 0x00BDU;
    constexpr static std::uint16_t HvCallPrecommitGpaPages = 0x00BEU;
    constexpr static std::uint16_t HvCallUncommitGpaPages = 0x00BFU;
    constexpr static std::uint16_t HvCallSignalEventDirect = 0x00C0U;
    constexpr static std::uint16_t HvCallPostMessageDirect = 0x00C1U;
    constexpr static std::uint16_t HvCallDispatchVp = 0x00C2U;
    constexpr static std::uint16_t HvCallProcessIommuPrq = 0x00C3U;
    constexpr static std::uint16_t HvCallDetachDeviceDomain = 0x00C4U;
    constexpr static std::uint16_t HvCallDeleteDeviceDomain = 0x00C5U;
    constexpr static std::uint16_t HvCallMapDeviceSparsePages = 0x00C7U;
    constexpr static std::uint16_t HvCallUnmapDeviceSparsePages = 0x00C8U;
    constexpr static std::uint16_t HvCallGetGpaPagesAccessState = 0x00C9U;
    constexpr static std::uint16_t HvCallGetSparseGpaPagesAccessState = 0x00CAU;
    constexpr static std::uint16_t HvCallQueryVtlProtectionMaskRange = 0x00CCU;
    constexpr static std::uint16_t HvCallModifyVtlProtectionMaskRange = 0x00CDU;
    constexpr static std::uint16_t HvCallConfigureDeviceDomain = 0x00CEU;
    constexpr static std::uint16_t HvCallFlushDeviceDomain = 0x00D0U;
    constexpr static std::uint16_t HvCallFlushDeviceDomainVaList = 0x00D1U;
    constexpr static std::uint16_t HvCallAcquireSparseGpaPageHostAccess = 0x00D2U;
    constexpr static std::uint16_t HvCallReleaseSparseGpaPageHostAccess = 0x00D3U;
    constexpr static std::uint16_t HvCallCheckSparseGpaPageVtlAccess = 0x00D4U;
    constexpr static std::uint16_t HvCallAcquireSparseSpaPageHostAccess = 0x00D7U;
    constexpr static std::uint16_t HvCallReleaseSparseSpaPageHostAccess = 0x00D8U;
    constexpr static std::uint16_t HvCallAcceptGpaPages = 0x00D9U;
    constexpr static std::uint16_t HvCallUnacceptGpaPages = 0x00DAU;
    constexpr static std::uint16_t HvCallModifySparseGpaPageHostVisibility = 0x00DBU;
    constexpr static std::uint16_t HvCallLockSparseGpaPageMapping = 0x00DCU;
    constexpr static std::uint16_t HvCallUnlockSparseGpaPageMapping = 0x00DDU;
    constexpr static std::uint16_t HvCallRequestProcessorHalt = 0x00DEU;
    constexpr static std::uint16_t HvCallGetInterceptData = 0x00DFU;
    constexpr static std::uint16_t HvCallQueryDeviceInterruptTarget = 0x00E0U;
    constexpr static std::uint16_t HvCallMapVpStatePage = 0x00E1U;
    constexpr static std::uint16_t HvCallUnmapVpStatePage = 0x00E2U;
    constexpr static std::uint16_t HvCallGetVpState = 0x00E3U;
    constexpr static std::uint16_t HvCallSetVpState = 0x00E4U;
    constexpr static std::uint16_t HvCallGetVpSetFromMda = 0x00E5U;
    constexpr static std::uint16_t HvCallCreateIptBuffers = 0x00E7U;
    constexpr static std::uint16_t HvCallDeleteIptBuffers = 0x00E8U;
    constexpr static std::uint16_t HvCallControlHypervisorIptTrace = 0x00E9U;
    constexpr static std::uint16_t HvCallReserveDeviceInterrupt = 0x00EAU;
    constexpr static std::uint16_t HvCallPersistDevice = 0x00EBU;
    constexpr static std::uint16_t HvCallUnpersistDevice = 0x00ECU;
    constexpr static std::uint16_t HvCallPersistDeviceInterrupt = 0x00EDU;
    constexpr static std::uint16_t HvCallUpdatePerformanceStateCountersForLp = 0x00EEU;
    constexpr static std::uint16_t HvCallImportIsolatedPages = 0x00EFU;
    constexpr static std::uint16_t HvCallCompleteIsolatedImport = 0x00F1U;
    constexpr static std::uint16_t HvCallIssueSnpPspGuestRequest = 0x00F2U;
    constexpr static std::uint16_t HvCallSignalEventWithSchedulerAssist = 0x00F3U;
    constexpr static std::uint16_t HvCallGetVpCpuidValues = 0x00F4U;
    constexpr static std::uint16_t HvCallSlot_0x00F5 = 0x00F5U;
    constexpr static std::uint16_t HvCallSetHwWatchdogConfig = 0x00F6U;
    constexpr static std::uint16_t HvCallRemovePhysicalMemory = 0x00F7U;
    constexpr static std::uint16_t HvCallLogHypervisorSystemConfig = 0x00F8U;
    constexpr static std::uint16_t HvCallSubsumeInitializedMemory = 0x00FBU;
    constexpr static std::uint16_t HvCallSubsumeVp = 0x00FCU;
    constexpr static std::uint16_t HvCallDestroySubsumedContext = 0x00FDU;
    constexpr static std::uint16_t HvCallSlot_0x00FF = 0x00FFU;
    constexpr static std::uint16_t HvCallSetDeviceCapabilities = 0x0100U;
    constexpr static std::uint16_t HvCallGetPartitionPropertyEx = 0x0101U;
    constexpr static std::uint16_t HvCallGetGpaRangesAccessState = 0x0102U;
    constexpr static std::uint16_t HvCallRestoreTime = 0x0103U;
    constexpr static std::uint16_t HvCallQueryAssociatedProcessors = 0x0104U;
    constexpr static std::uint16_t HvCallQueryPartitionReservedPages = 0x0105U;
    constexpr static std::uint16_t HvCallMemoryMappedIoRead = 0x0106U;
    constexpr static std::uint16_t HvCallMemoryMappedIoWrite = 0x0107U;
    constexpr static std::uint16_t HvCallMapDmaRanges = 0x0108U;
    constexpr static std::uint16_t HvCallUnmapDmaRanges = 0x0109U;
    constexpr static std::uint16_t HvCallSetPartitionPropertyEx = 0x010AU;
    constexpr static std::uint16_t HvCallAttachPrQueue = 0x010BU;
    constexpr static std::uint16_t HvCallDetachPrQueue = 0x010CU;
    constexpr static std::uint16_t HvCallReserveDeviceDomainAttachment = 0x010DU;
    constexpr static std::uint16_t HvCallUnreserveDeviceDomainAttachment = 0x010EU;
    constexpr static std::uint16_t HvCallDisableHypEx = 0x010FU;
    constexpr static std::uint16_t HvCallPinGpaPageRanges = 0x0112U;
    constexpr static std::uint16_t HvCallUnpinGpaPageRanges = 0x0113U;
    constexpr static std::uint16_t HvCallWakeVirtualProcessors = 0x0114U;
    constexpr static std::uint16_t HvCallSetCpuGroupAffinity = 0x0115U;
};

/// @brief Complete sorted catalog of all 221 active Hyper-V hypercalls (ascending by `code`).
inline constexpr std::array<HypercallDescriptor, HypercallsSummary::ActiveHypercalls> Hypercalls = {{
    HypercallDescriptor{ 0x0001U, "HvCallSwitchVirtualAddressSpace", 0x28FC40U, 0x2A3700U, 0U, 8U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlSwitchVirtualAddressSpace" },
    HypercallDescriptor{ 0x0002U, "HvCallFlushVirtualAddressSpace", 0x28DE30U, 0x22AF30U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlFlushTbAllPartitions" },
    HypercallDescriptor{ 0x0003U, "HvCallFlushVirtualAddressList", 0x28DCB0U, 0x200490U, 1U, 24U, 8U, 0U, 0U, true, false, false, HypercallProvenance::MicrosoftTlfs, "securekernel!ShvlpFlushPartialListTb" },
    HypercallDescriptor{ 0x0004U, "HvCallGetLogicalProcessorRunTime", 0x28BBD0U, 0x29FEC0U, 0U, 8U, 0U, 32U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetLogicalProcessorRunTime" },
    HypercallDescriptor{ 0x0005U, "HvCallUpdateHvClock", 0x27FBB0U, 0x296030U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0006U, "HvCallSwitchVirtualAddressSpaceEx", 0x289A10U, 0x29E420U, 8U, 0U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0007U, "HvCallUpdateSecFw", 0x27FE20U, 0x2962A0U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUpdateSecFw" },
    HypercallDescriptor{ 0x0008U, "HvCallNotifyLongSpinWait", 0x291220U, 0x218580U, 0U, 8U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlNotifyLongSpinWait" },
    HypercallDescriptor{ 0x0009U, "HvCallParkLogicalProcessors", 0x28BDE0U, 0x2A00D0U, 2U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x000AU, "HvCallInvokeHypervisorDebugger", 0x28C710U, 0x2A09E0U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlInvokeHypervisorDebugger" },
    HypercallDescriptor{ 0x000BU, "HvCallSendSyntheticClusterIpi", 0x292790U, 0x21F600U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::MicrosoftTlfs, "securekernel!ShvlSendSyntheticClusterIpiEx" },
    HypercallDescriptor{ 0x000CU, "HvCallModifyVtlProtectionMask", 0x28EF50U, 0x2A2A10U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::VidDispatchPdb, "vid!VidExtHypercallHandlerModifyVtlProtectionMask" },
    HypercallDescriptor{ 0x000DU, "HvCallEnablePartitionVtl", 0x292FD0U, 0x2A6540U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvPdb, "winhv!WinHvEnablePartitionVtl" },
    HypercallDescriptor{ 0x000EU, "HvCallDisablePartitionVtl", 0x292E70U, 0x2A63E0U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDisablePartitionVtl" },
    HypercallDescriptor{ 0x000FU, "HvCallEnableVpVtl", 0x2930C0U, 0x2A6630U, 0U, 240U, 0U, 0U, 0U, false, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlEnableVpVtl" },
    HypercallDescriptor{ 0x0010U, "HvCallDisableVpVtl", 0x292F20U, 0x2A6490U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDisableVpVtl" },
    HypercallDescriptor{ 0x0011U, "HvCallVtlCall", 0x293170U, 0x215540U, 4U, 0U, 0U, 0U, 0U, false, true, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0012U, "HvCallVtlReturn", 0x293200U, 0x214EF0U, 4U, 0U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0013U, "HvCallFlushVirtualAddressSpaceEx", 0x28DED0U, 0x2A1990U, 2U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0014U, "HvCallFlushVirtualAddressListEx", 0x28DD50U, 0x2000D0U, 3U, 32U, 8U, 0U, 0U, true, true, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0015U, "HvCallSendSyntheticClusterIpiEx", 0x292950U, 0x21F370U, 2U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::MicrosoftTlfs, "securekernel!ShvlSendSyntheticClusterIpiEx" },
    HypercallDescriptor{ 0x0016U, "HvCallGetHypervisorPatchInformation", 0x276600U, 0x28E130U, 0U, 24U, 0U, 4096U, 0U, false, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlGetHypervisorPatchInformation" },
    HypercallDescriptor{ 0x0017U, "HvCallMapImagePages", 0x2764E0U, 0x28E050U, 1U, 8U, 8U, 0U, 0U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlLoadHypervisorPatch" },
    HypercallDescriptor{ 0x0018U, "HvCallCommitImagePages", 0x2762A0U, 0x28DE40U, 0U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlLoadHypervisorPatch" },
    HypercallDescriptor{ 0x001BU, "HvCallWritePerfRegister", 0x294310U, 0x2A7200U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpWritePerfRegister" },
    HypercallDescriptor{ 0x001CU, "HvCallReadPerfRegister", 0x293A60U, 0x2A6A70U, 0U, 16U, 0U, 8U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpReadPerfRegister" },
    HypercallDescriptor{ 0x001DU, "HvCallFlushCache", 0x28DB40U, 0x2A1860U, 0U, 0U, 0U, 0U, 0U, false, false, true, HypercallProvenance::WinHvrPdb, "winhvr!WinHvFlushCache" },
    HypercallDescriptor{ 0x0040U, "HvCallCreatePartition", 0x2831B0U, 0x298E50U, 0U, 56U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpCreatePartition" },
    HypercallDescriptor{ 0x0041U, "HvCallInitializePartition", 0x2838C0U, 0x2994D0U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvInitializePartition" },
    HypercallDescriptor{ 0x0042U, "HvCallFinalizePartition", 0x283520U, 0x2991B0U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvFinalizePartition" },
    HypercallDescriptor{ 0x0043U, "HvCallDeletePartition", 0x283450U, 0x2990F0U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "winhvr!WinHvpDeleteHvPartition" },
    HypercallDescriptor{ 0x0044U, "HvCallGetPartitionProperty", 0x2836F0U, 0x299380U, 0U, 16U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetPartitionProperty" },
    HypercallDescriptor{ 0x0045U, "HvCallSetPartitionProperty", 0x2840C0U, 0x299CC0U, 0U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetPartitionProperty" },
    HypercallDescriptor{ 0x0046U, "HvCallGetPartitionId", 0x2836B0U, 0x299340U, 0U, 0U, 0U, 8U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlpDetermineEnlightenments" },
    HypercallDescriptor{ 0x0047U, "HvCallGetNextChildPartition", 0x2835A0U, 0x299230U, 0U, 16U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetNextChildPartition" },
    HypercallDescriptor{ 0x0048U, "HvCallDepositMemory", 0x294670U, 0x2A7520U, 1U, 8U, 8U, 0U, 0U, true, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0049U, "HvCallWithdrawMemory", 0x295010U, 0x2A7E60U, 1U, 16U, 0U, 0U, 8U, true, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlpWithdrawPages" },
    HypercallDescriptor{ 0x004AU, "HvCallGetMemoryBalance", 0x294BB0U, 0x2A7A60U, 0U, 16U, 0U, 16U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetMemoryBalance" },
    HypercallDescriptor{ 0x004BU, "HvCallMapGpaPages", 0x28E670U, 0x2A2130U, 1U, 24U, 8U, 0U, 0U, true, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlMapGpaPages" },
    HypercallDescriptor{ 0x004CU, "HvCallUnmapGpaPages", 0x290880U, 0x2A4370U, 1U, 24U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUnmapGpaPages" },
    HypercallDescriptor{ 0x004DU, "HvCallInstallIntercept", 0x2957D0U, 0x2A8620U, 0U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "securekernel!ShvlEnablePortIntercepts" },
    HypercallDescriptor{ 0x004EU, "HvCallCreateVp", 0x287D80U, 0x29C770U, 0U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x004FU, "HvCallDeleteVp", 0x288050U, 0x29CA40U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDeleteVp" },
    HypercallDescriptor{ 0x0050U, "HvCallGetVpRegisters", 0x295F70U, 0x22AFD0U, 1U, 16U, 4U, 0U, 16U, true, true, false, HypercallProvenance::WinHvPdb, "winhv!WinHvGetVpRegisters" },
    HypercallDescriptor{ 0x0051U, "HvCallSetVpRegisters", 0x296620U, 0x22B3C0U, 1U, 16U, 32U, 0U, 0U, true, false, false, HypercallProvenance::WinHvPdb, "winhv!WinHvSetVpRegisters" },
    HypercallDescriptor{ 0x0052U, "HvCallTranslateVirtualAddress", 0x28FD30U, 0x2A3820U, 0U, 32U, 0U, 16U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "securekernel!ShvlTranslateVirtualAddress" },
    HypercallDescriptor{ 0x0053U, "HvCallReadGpa", 0x28F620U, 0x2A30E0U, 0U, 32U, 0U, 24U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvReadGpa" },
    HypercallDescriptor{ 0x0054U, "HvCallWriteGpa", 0x290AA0U, 0x2A4590U, 0U, 48U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvWriteGpa" },
    HypercallDescriptor{ 0x0055U, "HvCallAssertVirtualInterruptLegacy", 0x291470U, 0x2A4EE0U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0056U, "HvCallClearVirtualInterrupt", 0x291650U, 0x2A5070U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvClearVirtualInterrupt" },
    HypercallDescriptor{ 0x0057U, "HvCallCreatePort", 0x291E70U, 0x2A5860U, 0U, 56U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0058U, "HvCallDeletePort", 0x291E90U, 0x2A5880U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDeletePort" },
    HypercallDescriptor{ 0x0059U, "HvCallConnectPort", 0x291A90U, 0x2A5490U, 0U, 72U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x005AU, "HvCallGetPortProperty", 0x292100U, 0x2A5AF0U, 0U, 24U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetPortProperty" },
    HypercallDescriptor{ 0x005BU, "HvCallDisconnectPort", 0x292000U, 0x2A59F0U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDisconnectPort" },
    HypercallDescriptor{ 0x005CU, "HvCallPostMessage", 0x2924A0U, 0x2A5E60U, 0U, 256U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "winhv!WinHvPostMessage2" },
    HypercallDescriptor{ 0x005DU, "HvCallSignalEvent", 0x292C20U, 0x212220U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSignalEvent" },
    HypercallDescriptor{ 0x005EU, "HvCallSavePartitionState", 0x296C40U, 0x2A9260U, 0U, 16U, 0U, 4088U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSavePartitionState" },
    HypercallDescriptor{ 0x005FU, "HvCallRestorePartitionState", 0x296D90U, 0x2A93B0U, 0U, 4096U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvRestorePartitionState" },
    HypercallDescriptor{ 0x0060U, "HvCallInitializeEventLogBufferGroup", 0x297800U, 0x2A9BE0U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0061U, "HvCallFinalizeEventLogBufferGroup", 0x297490U, 0x2A9A20U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvFinalizeEventLogBufferGroup" },
    HypercallDescriptor{ 0x0062U, "HvCallCreateEventLogBuffer", 0x296FC0U, 0x2A9550U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCreateEventLogBuffer" },
    HypercallDescriptor{ 0x0063U, "HvCallDeleteEventLogBuffer", 0x297270U, 0x2A9800U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDeleteEventLogBuffer" },
    HypercallDescriptor{ 0x0064U, "HvCallMapEventLogBuffer", 0x297C60U, 0x2AA040U, 0U, 16U, 0U, 4096U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0065U, "HvCallUnmapEventLogBuffer", 0x2980F0U, 0x2AA3A0U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUnmapEventLogBuffer" },
    HypercallDescriptor{ 0x0066U, "HvCallSetEventLogGroupSources", 0x298030U, 0x228FA0U, 0U, 544U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetEventLogGroupSources" },
    HypercallDescriptor{ 0x0067U, "HvCallReleaseEventLogBuffer", 0x297FC0U, 0x222E80U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvReleaseEventLogBuffer" },
    HypercallDescriptor{ 0x0068U, "HvCallFlushEventLogBuffer", 0x297650U, 0x228140U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0069U, "HvCallPostDebugData", 0x28C7C0U, 0x2A0A90U, 0U, 4096U, 0U, 8U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x006AU, "HvCallRetrieveDebugData", 0x28C960U, 0x2A0C30U, 0U, 16U, 0U, 4096U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x006BU, "HvCallResetDebugSession", 0x28C860U, 0x2A0B30U, 0U, 8U, 0U, 48U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x006CU, "HvCallMapStatsPage", 0x281E20U, 0x297A00U, 0U, 24U, 0U, 8U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlpMapStatisticsPage" },
    HypercallDescriptor{ 0x006DU, "HvCallUnmapStatsPage", 0x281F00U, 0x297AE0U, 0U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUnmapStatsPage" },
    HypercallDescriptor{ 0x006EU, "HvCallMapSparseGpaPages", 0x28E980U, 0x2A2440U, 1U, 16U, 16U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvMapSparseGpaPages" },
    HypercallDescriptor{ 0x006FU, "HvCallSetHvDebugProperty", 0x299270U, 0x2AB590U, 0U, 40U, 0U, 0U, 0U, false, true, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetHvDebugProperty" },
    HypercallDescriptor{ 0x0070U, "HvCallSetPortProperty", 0x292AE0U, 0x2A6130U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetPortProperty" },
    HypercallDescriptor{ 0x0076U, "HvCallAddLogicalProcessor", 0x2935B0U, 0x2A6920U, 0U, 16U, 0U, 56U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlpStartLogicalProcessor" },
    HypercallDescriptor{ 0x0077U, "HvCallRemoveLogicalProcessor", 0x293EC0U, 0x2A6DB0U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0078U, "HvCallQueryNumaDistance", 0x293D00U, 0x2A6D10U, 0U, 8U, 0U, 8U, 0U, false, false, false, HypercallProvenance::VidDispatchPdb, "vid!VidExtHypercallHandlerQueryNumaDistance" },
    HypercallDescriptor{ 0x0079U, "HvCallSetLogicalProcessorProperty", 0x293EF0U, 0x2A6DE0U, 0U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlpUpdateLpcbIndex" },
    HypercallDescriptor{ 0x007AU, "HvCallGetLogicalProcessorProperty", 0x293600U, 0x2A6970U, 0U, 8U, 0U, 32U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetLogicalProcessorProperty" },
    HypercallDescriptor{ 0x007BU, "HvCallGetSystemInformation", 0x2986F0U, 0x2AA9B0U, 0U, 16U, 0U, 1032U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetSystemInformation" },
    HypercallDescriptor{ 0x007CU, "HvCallMapDeviceInterrupt", 0x27E5D0U, 0x294B20U, 2U, 72U, 0U, 56U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "winhvr!WinHvMapDeviceInterruptEx" },
    HypercallDescriptor{ 0x007DU, "HvCallUnmapDeviceInterrupt", 0x27F0B0U, 0x295600U, 0U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlUnmapDeviceInterrupt" },
    HypercallDescriptor{ 0x007EU, "HvCallRetargetDeviceInterrupt", 0x27ED30U, 0x295280U, 2U, 56U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x007FU, "HvCallRetargetDeviceInterruptEx", 0x27ED50U, 0x2952A0U, 2U, 56U, 0U, 16U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlRetargetDeviceInterrupt" },
    HypercallDescriptor{ 0x0080U, "HvCallAssertDeviceInterrupt", 0x27D050U, 0x293580U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvAssertDeviceInterrupt" },
    HypercallDescriptor{ 0x0082U, "HvCallAttachDevice", 0x27D0E0U, 0x293610U, 2U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "securekernel!ShvlRegisterDeviceId" },
    HypercallDescriptor{ 0x0083U, "HvCallDetachDevice", 0x27DCB0U, 0x2941E0U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDetachDevice" },
    HypercallDescriptor{ 0x0084U, "HvCallEnterSleepState", 0x286ED0U, 0x29B7D0U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlEnterSleepState" },
    HypercallDescriptor{ 0x0085U, "HvCallNotifyStandbyTransition", 0x286F40U, 0x29B840U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvNotifyStandbyTransition" },
    HypercallDescriptor{ 0x0086U, "HvCallPrepareForHibernate", 0x2870E0U, 0x29B9D0U, 0U, 88U, 0U, 32U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlPrepareForHibernate" },
    HypercallDescriptor{ 0x0087U, "HvCallNotifyPartitionEvent", 0x283960U, 0x299570U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlNotifyAcpiReenabled" },
    HypercallDescriptor{ 0x0088U, "HvCallGetLogicalProcessorRegisters", 0x293700U, 0x211420U, 1U, 0U, 16U, 0U, 16U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetLogicalProcessorRegisters" },
    HypercallDescriptor{ 0x0089U, "HvCallSetLogicalProcessorRegisters", 0x293F90U, 0x2A6E80U, 1U, 0U, 32U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetLogicalProcessorRegisters" },
    HypercallDescriptor{ 0x008AU, "HvCallQueryAssociatedLpsForMda", 0x293B60U, 0x2A6B70U, 0U, 8U, 0U, 2056U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "winhvr!WinHvpBuildLpIndexCache" },
    HypercallDescriptor{ 0x008BU, "HvCallNotifyPortRingEmpty", 0x2923E0U, 0x2A5D90U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "winhvr!WinHvGetNextQueuedPort" },
    HypercallDescriptor{ 0x008CU, "HvCallInjectSyntheticMachineCheckEvent", 0x288C80U, 0x29D6B0U, 0U, 128U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvInjectSyntheticMachineCheckEvent" },
    HypercallDescriptor{ 0x008DU, "HvCallScrubPartition", 0x284050U, 0x299C50U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvScrubPartition" },
    HypercallDescriptor{ 0x008EU, "HvCallCollectLivedump", 0x28C670U, 0x2A0940U, 0U, 32U, 0U, 16U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlCollectLivedump" },
    HypercallDescriptor{ 0x008FU, "HvCallDisableHypervisor", 0x27FA30U, 0x295EC0U, 0U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0090U, "HvCallModifySparseGpaPages", 0x28EE50U, 0x2A2910U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvModifySparseGpaPages" },
    HypercallDescriptor{ 0x0091U, "HvCallRegisterInterceptResult", 0x295CC0U, 0x2A8B10U, 0U, 64U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvRegisterInterceptResult" },
    HypercallDescriptor{ 0x0092U, "HvCallUnregisterInterceptResult", 0x295E00U, 0x2A8C50U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUnregisterInterceptResult" },
    HypercallDescriptor{ 0x0094U, "HvCallAssertVirtualInterrupt", 0x291310U, 0x2A4DB0U, 0U, 32U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvAssertVirtualInterrupt" },
    HypercallDescriptor{ 0x0095U, "HvCallCreatePortV2", 0x291AB0U, 0x2A54B0U, 0U, 56U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCreatePort" },
    HypercallDescriptor{ 0x0096U, "HvCallConnectPortV2", 0x2916F0U, 0x2A5110U, 0U, 72U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvConnectPort" },
    HypercallDescriptor{ 0x0097U, "HvCallGetSpaPageList", 0x294D00U, 0x2A1860U, 0U, 24U, 0U, 4096U, 0U, false, false, true, HypercallProvenance::MicrosoftTlfs, "ntoskrnl!HvlpInvokeGetPageListHypercall" },
    HypercallDescriptor{ 0x0099U, "HvCallStartVirtualProcessor", 0x289640U, 0x29E050U, 0U, 240U, 0U, 0U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpStartVirtualProcessor" },
    HypercallDescriptor{ 0x009AU, "HvCallGetVpIndexFromApicId", 0x292250U, 0x2A5C30U, 1U, 16U, 4U, 0U, 4U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpGetVpIndexFromApicId" },
    HypercallDescriptor{ 0x009BU, "HvCallInitializePowerStatistics", 0x298590U, 0x2AA840U, 0U, 8U, 0U, 520U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpInitializePowerStatistics" },
    HypercallDescriptor{ 0x009CU, "HvCallSetPowerProperty", 0x298F70U, 0x2AB2B0U, 0U, 536U, 0U, 0U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpSetPowerProperty" },
    HypercallDescriptor{ 0x009DU, "HvCallCreatePasidSpace", 0x27DA00U, 0x293F30U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlCreatePasidSpace" },
    HypercallDescriptor{ 0x009EU, "HvCallSlot_0x009E", 0x27DBD0U, 0x294100U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::DispatchTableSlotOnly, "" },
    HypercallDescriptor{ 0x009FU, "HvCallSetPasidAddressSpace", 0x27EF10U, 0x295460U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlSetPasidAddressSpace" },
    HypercallDescriptor{ 0x00A0U, "HvCallFlushPasidAddressSpace", 0x27E4A0U, 0x2949D0U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpFlushPasidAddressSpace" },
    HypercallDescriptor{ 0x00A1U, "HvCallFlushPasidAddressList", 0x27E410U, 0x294940U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpSlowFlushPasidAddressList" },
    HypercallDescriptor{ 0x00A2U, "HvCallAttachPasidSpace", 0x27D700U, 0x293C30U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlAttachPasidSpace" },
    HypercallDescriptor{ 0x00A3U, "HvCallDetachPasidSpace", 0x27DEE0U, 0x294410U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDetachPasidSpace" },
    HypercallDescriptor{ 0x00A4U, "HvCallEnablePasid", 0x27E0A0U, 0x2945D0U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlEnablePasid" },
    HypercallDescriptor{ 0x00A5U, "HvCallDisablePasid", 0x27DFB0U, 0x2944E0U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDisablePasid" },
    HypercallDescriptor{ 0x00A6U, "HvCallAcknowledgePageRequest", 0x27CFB0U, 0x2934E0U, 1U, 0U, 32U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpSlowAcknowledgePageRequest" },
    HypercallDescriptor{ 0x00A7U, "HvCallCreatePrQueue", 0x27D900U, 0x293E30U, 0U, 40U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlCreatePrQueue" },
    HypercallDescriptor{ 0x00A8U, "HvCallDeletePrQueue", 0x27DAF0U, 0x294020U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDeletePrQueue" },
    HypercallDescriptor{ 0x00A9U, "HvCallClearPrqStalled", 0x27EE40U, 0x295390U, 2U, 8U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlClearPrqStalled" },
    HypercallDescriptor{ 0x00AAU, "HvCallGetDeviceCapabilities", 0x27E500U, 0x294A30U, 0U, 24U, 0U, 16U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlGetDeviceCapabilities" },
    HypercallDescriptor{ 0x00ABU, "HvCallSetPhysicalDeviceProperty", 0x27EFF0U, 0x295540U, 2U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetPhysicalDeviceProperty" },
    HypercallDescriptor{ 0x00ACU, "HvCallTranslateVirtualAddressEx", 0x28FDD0U, 0x2A38C0U, 0U, 32U, 0U, 64U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvTranslateVirtualAddress" },
    HypercallDescriptor{ 0x00ADU, "HvCallCheckForIoIntercept", 0x2951B0U, 0x2A8000U, 0U, 24U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCheckForIoIntercept" },
    HypercallDescriptor{ 0x00AEU, "HvCallSetGpaPageAttributes", 0x28FB30U, 0x2A35F0U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlSetGpaPageAttributes" },
    HypercallDescriptor{ 0x00AFU, "HvCallFlushGuestPhysicalAddressSpace", 0x28DC40U, 0x2A1920U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x00B0U, "HvCallFlushGuestPhysicalAddressList", 0x28DBB0U, 0x2A1890U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x00B1U, "HvCallCreateDeviceDomain", 0x28D9B0U, 0x2A16D0U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaAllocateDeviceDomain" },
    HypercallDescriptor{ 0x00B2U, "HvCallAttachDeviceDomain", 0x27D250U, 0x293780U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlAttachDeviceDomain" },
    HypercallDescriptor{ 0x00B3U, "HvCallMapDeviceGpaPages", 0x28E3C0U, 0x2A1E80U, 1U, 40U, 8U, 0U, 0U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlMapDeviceGpaPages" },
    HypercallDescriptor{ 0x00B4U, "HvCallUnmapDeviceGpaPages", 0x290680U, 0x2A4170U, 1U, 32U, 0U, 0U, 0U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlUnmapDeviceGpaPages" },
    HypercallDescriptor{ 0x00B5U, "HvCallCreateCpuGroup", 0x28B980U, 0x29FC70U, 2U, 0U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCreateCpuGroup" },
    HypercallDescriptor{ 0x00B6U, "HvCallDeleteCpuGroup", 0x28BA40U, 0x29FD30U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDeleteCpuGroup" },
    HypercallDescriptor{ 0x00B7U, "HvCallGetCpuGroupProperty", 0x28BB50U, 0x29FE40U, 0U, 16U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetCpuGroupProperty" },
    HypercallDescriptor{ 0x00B8U, "HvCallSetCpuGroupProperty", 0x28C0C0U, 0x2A0390U, 0U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetCpuGroupProperty" },
    HypercallDescriptor{ 0x00B9U, "HvCallGetCpuGroupAffinity", 0x28BA90U, 0x29FD80U, 0U, 8U, 0U, 280U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetCpuGroupAffinity" },
    HypercallDescriptor{ 0x00BAU, "HvCallGetNextCpuGroup", 0x28BCB0U, 0x29FFA0U, 0U, 8U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetNextCpuGroup" },
    HypercallDescriptor{ 0x00BBU, "HvCallGetNextCpuGroupPartition", 0x28BD00U, 0x29FFF0U, 0U, 16U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetNextCpuGroupPartition" },
    HypercallDescriptor{ 0x00BCU, "HvCallAddPhysicalMemory", 0x28D610U, 0x2A1330U, 1U, 16U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvAddPhysicalMemory" },
    HypercallDescriptor{ 0x00BDU, "HvCallCompleteIntercept", 0x2953F0U, 0x2A8240U, 2U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCompleteIntercept" },
    HypercallDescriptor{ 0x00BEU, "HvCallPrecommitGpaPages", 0x28F3D0U, 0x2A2E90U, 1U, 24U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvPrecommitGpaPages" },
    HypercallDescriptor{ 0x00BFU, "HvCallUncommitGpaPages", 0x2904E0U, 0x2A3FD0U, 1U, 16U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUncommitGpaPages" },
    HypercallDescriptor{ 0x00C0U, "HvCallSignalEventDirect", 0x292CC0U, 0x2A6260U, 0U, 16U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSignalEventDirect" },
    HypercallDescriptor{ 0x00C1U, "HvCallPostMessageDirect", 0x292550U, 0x2A5F00U, 0U, 280U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvPostMessageDirect" },
    HypercallDescriptor{ 0x00C2U, "HvCallDispatchVp", 0x288170U, 0x29CB60U, 0U, 32U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpVpDispatchLoop" },
    HypercallDescriptor{ 0x00C3U, "HvCallProcessIommuPrq", 0x27E9C0U, 0x294F10U, 0U, 8U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpProcessIommuPrq" },
    HypercallDescriptor{ 0x00C4U, "HvCallDetachDeviceDomain", 0x27DD40U, 0x294270U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaDetachDeviceDomain" },
    HypercallDescriptor{ 0x00C5U, "HvCallDeleteDeviceDomain", 0x28DA80U, 0x2A17A0U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaDeleteDeviceDomain" },
    HypercallDescriptor{ 0x00C7U, "HvCallMapDeviceSparsePages", 0x28E7B0U, 0x2A2270U, 1U, 32U, 16U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaMapDeviceSparsePages" },
    HypercallDescriptor{ 0x00C8U, "HvCallUnmapDeviceSparsePages", 0x290980U, 0x2A4470U, 1U, 24U, 8U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaUnmapDeviceSparsePages" },
    HypercallDescriptor{ 0x00C9U, "HvCallGetGpaPagesAccessState", 0x28DF80U, 0x2A1A40U, 1U, 24U, 0U, 0U, 1U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetGpaPagesAccessState" },
    HypercallDescriptor{ 0x00CAU, "HvCallGetSparseGpaPagesAccessState", 0x28E1D0U, 0x2A1C90U, 1U, 16U, 8U, 0U, 1U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetSparseGpaPagesAccessState" },
    HypercallDescriptor{ 0x00CCU, "HvCallQueryVtlProtectionMaskRange", 0x28F4B0U, 0x2A2F70U, 1U, 24U, 0U, 0U, 4U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvQueryVtlProtectionMaskRange" },
    HypercallDescriptor{ 0x00CDU, "HvCallModifyVtlProtectionMaskRange", 0x28F1F0U, 0x2A2CB0U, 1U, 24U, 4U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvModifyVtlProtectionMaskRange" },
    HypercallDescriptor{ 0x00CEU, "HvCallConfigureDeviceDomain", 0x27D7F0U, 0x293D20U, 0U, 40U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaConfigureDeviceDomain" },
    HypercallDescriptor{ 0x00D0U, "HvCallFlushDeviceDomain", 0x27E190U, 0x2946C0U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaFlushDeviceDomain" },
    HypercallDescriptor{ 0x00D1U, "HvCallFlushDeviceDomainVaList", 0x27E2B0U, 0x2947E0U, 1U, 32U, 8U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlpDmaSlowFlushDeviceDomainVaList" },
    HypercallDescriptor{ 0x00D2U, "HvCallAcquireSparseGpaPageHostAccess", 0x28D5B0U, 0x2A12D0U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvAcquireSparseGpaPageHostAccess" },
    HypercallDescriptor{ 0x00D3U, "HvCallReleaseSparseGpaPageHostAccess", 0x28FA20U, 0x2A34E0U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvReleaseSparseGpaPageHostAccess" },
    HypercallDescriptor{ 0x00D4U, "HvCallCheckSparseGpaPageVtlAccess", 0x28D720U, 0x2A1440U, 1U, 16U, 8U, 0U, 8U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCheckSparseGpaPageVtlAccess" },
    HypercallDescriptor{ 0x00D7U, "HvCallAcquireSparseSpaPageHostAccess", 0x28D5E0U, 0x2A1300U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvAcquireSparseSpaPageHostAccess" },
    HypercallDescriptor{ 0x00D8U, "HvCallReleaseSparseSpaPageHostAccess", 0x28FA50U, 0x2A3510U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvReleaseSparseSpaPageHostAccess" },
    HypercallDescriptor{ 0x00D9U, "HvCallAcceptGpaPages", 0x28D2D0U, 0x2A0FF0U, 1U, 24U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvAcceptGpaPages" },
    HypercallDescriptor{ 0x00DAU, "HvCallUnacceptGpaPages", 0x290240U, 0x2A3D30U, 1U, 24U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUnacceptGpaPages" },
    HypercallDescriptor{ 0x00DBU, "HvCallModifySparseGpaPageHostVisibility", 0x28EC60U, 0x2A2720U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvModifySparseGpaPageHostVisibility" },
    HypercallDescriptor{ 0x00DCU, "HvCallLockSparseGpaPageMapping", 0x28E2C0U, 0x2A1D80U, 1U, 16U, 8U, 0U, 16U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlLockSparseGpaPageMapping" },
    HypercallDescriptor{ 0x00DDU, "HvCallUnlockSparseGpaPageMapping", 0x2905B0U, 0x2A40A0U, 1U, 8U, 16U, 0U, 0U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlUnlockSparseGpaPageMapping" },
    HypercallDescriptor{ 0x00DEU, "HvCallRequestProcessorHalt", 0x299950U, 0x2ABC20U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlRequestProcessorHalt" },
    HypercallDescriptor{ 0x00DFU, "HvCallGetInterceptData", 0x2955B0U, 0x2A8400U, 1U, 16U, 0U, 0U, 1U, true, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlGetInterceptData" },
    HypercallDescriptor{ 0x00E0U, "HvCallQueryDeviceInterruptTarget", 0x27EA10U, 0x294F60U, 0U, 32U, 0U, 304U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvQueryDeviceInterruptTarget" },
    HypercallDescriptor{ 0x00E1U, "HvCallMapVpStatePage", 0x296360U, 0x2A8DC0U, 0U, 24U, 0U, 8U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvMapVpStatePage" },
    HypercallDescriptor{ 0x00E2U, "HvCallUnmapVpStatePage", 0x296A60U, 0x2A9080U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvUnmapVpStatePage" },
    HypercallDescriptor{ 0x00E3U, "HvCallGetVpState", 0x288510U, 0x29CF40U, 2U, 40U, 0U, 200U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetVpState" },
    HypercallDescriptor{ 0x00E4U, "HvCallSetVpState", 0x288E60U, 0x29D870U, 2U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetVpState" },
    HypercallDescriptor{ 0x00E5U, "HvCallGetVpSetFromMda", 0x291490U, 0x2A4F00U, 2U, 24U, 0U, 272U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "WinHvPlatform!WHvApi::Hypercall::GetVpSetFromMda" },
    HypercallDescriptor{ 0x00E7U, "HvCallCreateIptBuffers", 0x28B500U, 0x29F980U, 0U, 8U, 0U, 8U, 0U, false, false, true, HypercallProvenance::WinHvrPdb, "winhvr!WinHvCreateIptBuffers" },
    HypercallDescriptor{ 0x00E8U, "HvCallDeleteIptBuffers", 0x28B520U, 0x29F980U, 0U, 8U, 0U, 0U, 0U, false, false, true, HypercallProvenance::WinHvrPdb, "winhvr!WinHvDeleteIptBuffers" },
    HypercallDescriptor{ 0x00E9U, "HvCallControlHypervisorIptTrace", 0x28B390U, 0x29F810U, 0U, 2080U, 0U, 4096U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvControlHypervisorIptTrace" },
    HypercallDescriptor{ 0x00EAU, "HvCallReserveDeviceInterrupt", 0x27EC90U, 0x2951E0U, 0U, 56U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvReserveDeviceInterruptRemote" },
    HypercallDescriptor{ 0x00EBU, "HvCallPersistDevice", 0x27E7A0U, 0x294CF0U, 0U, 40U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpPersistDevice" },
    HypercallDescriptor{ 0x00ECU, "HvCallUnpersistDevice", 0x27F170U, 0x2956C0U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpUnpersistDevice" },
    HypercallDescriptor{ 0x00EDU, "HvCallPersistDeviceInterrupt", 0x27E8D0U, 0x294E20U, 0U, 48U, 0U, 8U, 0U, false, true, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpPersistDeviceInterrupt" },
    HypercallDescriptor{ 0x00EEU, "HvCallUpdatePerformanceStateCountersForLp", 0x293DA0U, 0x23FDB0U, 0U, 8U, 0U, 0U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlUpdatePerformanceStateCountersForLp" },
    HypercallDescriptor{ 0x00EFU, "HvCallImportIsolatedPages", 0x299A50U, 0x2ABD20U, 1U, 16U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvImportIsolatedPages" },
    HypercallDescriptor{ 0x00F1U, "HvCallCompleteIsolatedImport", 0x283110U, 0x298DA0U, 0U, 3344U, 0U, 0U, 0U, false, false, false, HypercallProvenance::SecureKernelCallerPdb, "securekernel!ShvlCompleteIsolatedImport" },
    HypercallDescriptor{ 0x00F2U, "HvCallIssueSnpPspGuestRequest", 0x299B90U, 0x2ABE10U, 0U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvIssueSnpPspGuestRequest" },
    HypercallDescriptor{ 0x00F3U, "HvCallSignalEventWithSchedulerAssist", 0x2926B0U, 0x2A6060U, 0U, 8U, 0U, 16U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSignalEventWithSchedulerAssist" },
    HypercallDescriptor{ 0x00F4U, "HvCallGetVpCpuidValues", 0x277C70U, 0x28EF80U, 1U, 24U, 24U, 0U, 16U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetVpCpuidValues" },
    HypercallDescriptor{ 0x00F5U, "HvCallSlot_0x00F5", 0x28F900U, 0x2A33C0U, 1U, 0U, 8U, 0U, 8U, true, false, false, HypercallProvenance::DispatchTableSlotOnly, "" },
    HypercallDescriptor{ 0x00F6U, "HvCallSetHwWatchdogConfig", 0x298F60U, 0x2AB2A0U, 2U, 1U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetHwWatchdogConfig" },
    HypercallDescriptor{ 0x00F7U, "HvCallRemovePhysicalMemory", 0x28FA80U, 0x2A3540U, 1U, 16U, 0U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvRemovePhysicalMemory" },
    HypercallDescriptor{ 0x00F8U, "HvCallLogHypervisorSystemConfig", 0x298F10U, 0x2AB250U, 0U, 0U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvLogHypervisorSystemConfig" },
    HypercallDescriptor{ 0x00FBU, "HvCallSubsumeInitializedMemory", 0x294ED0U, 0x2A7D20U, 1U, 8U, 8U, 0U, 0U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpSubsumeInitializedMemory" },
    HypercallDescriptor{ 0x00FCU, "HvCallSubsumeVp", 0x289720U, 0x29E130U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpSubsumeVp" },
    HypercallDescriptor{ 0x00FDU, "HvCallDestroySubsumedContext", 0x294910U, 0x2A77A0U, 0U, 0U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvpDestroySubsumedContext" },
    HypercallDescriptor{ 0x00FFU, "HvCallSlot_0x00FF", 0x2947F0U, 0x2A7690U, 1U, 8U, 8U, 0U, 0U, true, false, false, HypercallProvenance::DispatchTableSlotOnly, "" },
    HypercallDescriptor{ 0x0100U, "HvCallSetDeviceCapabilities", 0x27ED90U, 0x2952E0U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlSetDeviceCapabilities" },
    HypercallDescriptor{ 0x0101U, "HvCallGetPartitionPropertyEx", 0x283790U, 0x299420U, 0U, 24U, 0U, 4072U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetPartitionPropertyEx" },
    HypercallDescriptor{ 0x0102U, "HvCallGetGpaRangesAccessState", 0x28E080U, 0x2A1B40U, 1U, 32U, 0U, 0U, 1U, true, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvGetGpaRangesAccessState" },
    HypercallDescriptor{ 0x0103U, "HvCallRestoreTime", 0x283D50U, 0x299950U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlRestoreTime" },
    HypercallDescriptor{ 0x0104U, "HvCallQueryAssociatedProcessors", 0x293C60U, 0x2A6C70U, 0U, 8U, 0U, 272U, 0U, false, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlQueryAssociatedProcessors" },
    HypercallDescriptor{ 0x0105U, "HvCallQueryPartitionReservedPages", 0x294D30U, 0x2A7BB0U, 0U, 16U, 0U, 4096U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvQueryPartitionReservedPages" },
    HypercallDescriptor{ 0x0106U, "HvCallMemoryMappedIoRead", 0x28EAD0U, 0x2A2590U, 0U, 16U, 0U, 64U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0107U, "HvCallMemoryMappedIoWrite", 0x28EB60U, 0x2A2620U, 0U, 80U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0108U, "HvCallMapDmaRanges", 0x28E5A0U, 0x2A2060U, 1U, 0U, 16U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlMapDmaRanges" },
    HypercallDescriptor{ 0x0109U, "HvCallUnmapDmaRanges", 0x2907B0U, 0x2A42A0U, 1U, 0U, 16U, 0U, 0U, true, false, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlUnmapDmaRanges" },
    HypercallDescriptor{ 0x010AU, "HvCallSetPartitionPropertyEx", 0x284120U, 0x299D20U, 2U, 24U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x010BU, "HvCallAttachPrQueue", 0x27D620U, 0x293B50U, 0U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlAttachPrQueue" },
    HypercallDescriptor{ 0x010CU, "HvCallDetachPrQueue", 0x27DE10U, 0x294340U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDetachPrQueue" },
    HypercallDescriptor{ 0x010DU, "HvCallReserveDeviceDomainAttachment", 0x27EB40U, 0x295090U, 0U, 32U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaReserveDeviceDomainAttachment" },
    HypercallDescriptor{ 0x010EU, "HvCallUnreserveDeviceDomainAttachment", 0x27F240U, 0x295790U, 0U, 16U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlDmaUnreserveDeviceDomainAttachment" },
    HypercallDescriptor{ 0x010FU, "HvCallDisableHypEx", 0x27FAC0U, 0x295F50U, 0U, 16U, 0U, 0U, 0U, false, false, false, HypercallProvenance::MicrosoftTlfs, "" },
    HypercallDescriptor{ 0x0112U, "HvCallPinGpaPageRanges", 0x28D6C0U, 0x2A13E0U, 1U, 8U, 8U, 0U, 0U, true, false, true, HypercallProvenance::VidDispatchPdb, "vid!VidExtHypercallHandlerPinGpaPageRanges" },
    HypercallDescriptor{ 0x0113U, "HvCallUnpinGpaPageRanges", 0x28D6C0U, 0x2A13E0U, 1U, 8U, 8U, 0U, 0U, true, false, true, HypercallProvenance::VidDispatchPdb, "vid!VidExtHypercallHandlerUnpinGpaPageRanges" },
    HypercallDescriptor{ 0x0114U, "HvCallWakeVirtualProcessors", 0x289A90U, 0x29E4A0U, 2U, 24U, 0U, 0U, 0U, false, true, false, HypercallProvenance::NtKernelCallerPdb, "ntoskrnl!HvlWakeVirtualProcessors" },
    HypercallDescriptor{ 0x0115U, "HvCallSetCpuGroupAffinity", 0x28C000U, 0x2A02D0U, 0U, 280U, 0U, 0U, 0U, false, false, false, HypercallProvenance::WinHvrPdb, "winhvr!WinHvSetCpuGroupAffinity" },
}};

/// @brief Secondary index array into `Hypercalls`, sorted ascending by `name` for O(log N) binary search.
inline constexpr std::array<std::uint16_t, HypercallsSummary::ActiveHypercalls> HypercallsNameOrder = {{
    167U, 121U, 162U, 165U, 76U, 143U, 86U, 104U, 48U, 87U, 133U, 117U, 212U, 128U, 164U, 124U,
    49U, 99U, 23U, 144U, 189U, 159U, 52U, 106U, 182U, 136U, 132U, 61U, 180U, 27U, 112U, 50U,
    105U, 122U, 41U, 137U, 152U, 62U, 181U, 30U, 51U, 123U, 42U, 35U, 199U, 88U, 151U, 118U,
    213U, 216U, 100U, 13U, 120U, 15U, 54U, 149U, 12U, 119U, 14U, 89U, 60U, 29U, 26U, 160U,
    161U, 67U, 131U, 130U, 116U, 115U, 2U, 19U, 1U, 18U, 140U, 138U, 125U, 155U, 203U, 21U,
    173U, 80U, 93U, 3U, 37U, 34U, 141U, 142U, 33U, 31U, 202U, 53U, 107U, 156U, 81U, 192U,
    109U, 43U, 179U, 177U, 188U, 59U, 28U, 110U, 97U, 40U, 9U, 190U, 170U, 196U, 134U, 82U,
    153U, 209U, 63U, 38U, 22U, 73U, 71U, 175U, 207U, 208U, 169U, 101U, 11U, 158U, 7U, 92U,
    96U, 90U, 8U, 184U, 186U, 217U, 68U, 55U, 148U, 145U, 91U, 150U, 95U, 205U, 174U, 78U,
    206U, 157U, 46U, 25U, 102U, 66U, 163U, 166U, 77U, 195U, 172U, 214U, 183U, 70U, 58U, 204U,
    84U, 85U, 69U, 57U, 98U, 10U, 20U, 220U, 139U, 201U, 65U, 129U, 74U, 194U, 79U, 94U,
    32U, 211U, 114U, 126U, 75U, 111U, 44U, 178U, 56U, 147U, 191U, 113U, 193U, 200U, 108U, 197U,
    198U, 0U, 5U, 45U, 127U, 168U, 146U, 171U, 135U, 83U, 154U, 210U, 64U, 39U, 72U, 176U,
    185U, 218U, 103U, 215U, 4U, 187U, 6U, 16U, 17U, 219U, 36U, 47U, 24U,
}};

static_assert(Hypercalls.size() == HypercallsSummary::ActiveHypercalls);
static_assert(HypercallsNameOrder.size() == Hypercalls.size());

/// @brief O(log N) compile-time/runtime binary search for a hypercall descriptor by 16-bit code.
[[nodiscard]] constexpr const HypercallDescriptor* FindHypercallByCode(const std::uint16_t code) noexcept
{
    std::size_t low = 0U;
    std::size_t high = Hypercalls.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const std::uint16_t cur = Hypercalls[mid].code;
        if (cur == code)
        {
            return &Hypercalls[mid];
        }
        if (cur < code)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

/// @brief O(log N) compile-time/runtime binary search for a hypercall descriptor by `HypercallCode`.
[[nodiscard]] constexpr const HypercallDescriptor* FindHypercallByCode(const HypercallCode code) noexcept
{
    return FindHypercallByCode(static_cast<std::uint16_t>(code));
}

/// @brief O(log N) compile-time/runtime binary search for a hypercall descriptor by exact canonical name.
[[nodiscard]] constexpr const HypercallDescriptor* FindHypercallByName(const std::string_view name) noexcept
{
    std::size_t low = 0U;
    std::size_t high = HypercallsNameOrder.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const HypercallDescriptor& entry = Hypercalls[HypercallsNameOrder[mid]];
        if (entry.name == name)
        {
            return &entry;
        }
        if (entry.name < name)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

/// @brief Extended hypercall codes (`0x8000`+ range) from `vid!VidExtHypercallExtendedDispatchTable`.
enum class ExtendedHypercallCode : std::uint16_t
{
    HvExtCallUnimplemented = 0x8000U,
    HvExtCallQueryCapabilities = 0x8001U,
    HvExtCallGetBootZeroedMemory = 0x8002U,
    HvExtCallMemoryHeatHintSync = 0x8003U,
    HvExtCallEpfSetup = 0x8004U,
    HvExtCallSchedulerAssistSetup = 0x8005U,
    HvExtCallMemoryHeatHintAsync = 0x8006U,
};

/// @brief Complete sorted catalog of the 7 extended hypercalls dispatched by `vid.sys`.
inline constexpr std::array<ExtendedHypercallDescriptor, HypercallsSummary::ExtendedHypercalls> ExtendedHypercalls = {{
    ExtendedHypercallDescriptor{ 0x8000U, "HvExtCallUnimplemented", "vid!VidExtHypercallHandlerUnimplemented", 0U, 0U, 0U, 0U, false },
    ExtendedHypercallDescriptor{ 0x8001U, "HvExtCallQueryCapabilities", "vid!VidExtHypercallHandlerQueryCapabilities", 0U, 0U, 8U, 0U, false },
    ExtendedHypercallDescriptor{ 0x8002U, "HvExtCallGetBootZeroedMemory", "vid!VidExtHypercallHandlerGetBootZeroedMemory", 0U, 0U, 4088U, 0U, false },
    ExtendedHypercallDescriptor{ 0x8003U, "HvExtCallMemoryHeatHintSync", "vid!VidExtHypercallHandlerMemoryHeatHintSync", 8U, 8U, 0U, 0U, true },
    ExtendedHypercallDescriptor{ 0x8004U, "HvExtCallEpfSetup", "vid!VidExtHypercallHandlerEpfSetup", 24U, 0U, 8U, 0U, false },
    ExtendedHypercallDescriptor{ 0x8005U, "HvExtCallSchedulerAssistSetup", "vid!VidExtHypercallHandlerSchedulerAssistSetup", 16U, 0U, 0U, 0U, false },
    ExtendedHypercallDescriptor{ 0x8006U, "HvExtCallMemoryHeatHintAsync", "vid!VidExtHypercallHandlerMemoryHeatHintAsync", 8U, 8U, 0U, 8U, true },
}};

/// @brief Compile-time/runtime lookup for an extended hypercall (`0x8000`+ range).
[[nodiscard]] constexpr const ExtendedHypercallDescriptor* FindExtendedHypercallByCode(const std::uint16_t code) noexcept
{
    for (const ExtendedHypercallDescriptor& entry : ExtendedHypercalls)
    {
        if (entry.code == code)
        {
            return &entry;
        }
    }
    return nullptr;
}

// Compile-time formal ABI proofs: every typed TLFS payload struct MUST match retail
// `hvix64.exe` & `hvax64.exe` dispatch-table byte widths exactly.
static_assert(sizeof(HvInputSwitchVirtualAddressSpace) == FindHypercallByCode(HypercallCode::HvCallSwitchVirtualAddressSpace)->fixedInputBytes);
static_assert(sizeof(HvInputFlushVirtualAddressSpace) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressSpace)->fixedInputBytes);
static_assert(sizeof(HvInputFlushVirtualAddressList) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressList)->fixedInputBytes);
static_assert(sizeof(HvGvaRange) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressList)->repInputBytes);
static_assert(sizeof(HvInputGetLogicalProcessorRunTime) == FindHypercallByCode(HypercallCode::HvCallGetLogicalProcessorRunTime)->fixedInputBytes);
static_assert(sizeof(HvOutputGetLogicalProcessorRunTime) == FindHypercallByCode(HypercallCode::HvCallGetLogicalProcessorRunTime)->fixedOutputBytes);
static_assert(sizeof(HvInputNotifyLongSpinWait) == FindHypercallByCode(HypercallCode::HvCallNotifyLongSpinWait)->fixedInputBytes);
static_assert(sizeof(HvInputSendSyntheticClusterIpi) == FindHypercallByCode(HypercallCode::HvCallSendSyntheticClusterIpi)->fixedInputBytes);
static_assert(sizeof(HvInputModifyVtlProtectionMask) == FindHypercallByCode(HypercallCode::HvCallModifyVtlProtectionMask)->fixedInputBytes);
static_assert(sizeof(HvGpaPageNumber) == FindHypercallByCode(HypercallCode::HvCallModifyVtlProtectionMask)->repInputBytes);
static_assert(sizeof(HvInputEnablePartitionVtl) == FindHypercallByCode(HypercallCode::HvCallEnablePartitionVtl)->fixedInputBytes);
static_assert(sizeof(HvInputDisablePartitionVtl) == FindHypercallByCode(HypercallCode::HvCallDisablePartitionVtl)->fixedInputBytes);
static_assert(sizeof(HvInputEnableVpVtl) == FindHypercallByCode(HypercallCode::HvCallEnableVpVtl)->fixedInputBytes);
static_assert(sizeof(HvInputDisableVpVtl) == FindHypercallByCode(HypercallCode::HvCallDisableVpVtl)->fixedInputBytes);
static_assert(sizeof(HvInputFlushVirtualAddressSpaceEx) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressSpaceEx)->fixedInputBytes);
static_assert(sizeof(HvInputFlushVirtualAddressListEx) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressListEx)->fixedInputBytes);
static_assert(sizeof(HvInputSendSyntheticClusterIpiEx) == FindHypercallByCode(HypercallCode::HvCallSendSyntheticClusterIpiEx)->fixedInputBytes);
static_assert(sizeof(HvInputCreatePartition) == FindHypercallByCode(HypercallCode::HvCallCreatePartition)->fixedInputBytes);
static_assert(sizeof(HvOutputCreatePartition) == FindHypercallByCode(HypercallCode::HvCallCreatePartition)->fixedOutputBytes);
static_assert(sizeof(HvInputInitializePartition) == FindHypercallByCode(HypercallCode::HvCallInitializePartition)->fixedInputBytes);
static_assert(sizeof(HvInputFinalizePartition) == FindHypercallByCode(HypercallCode::HvCallFinalizePartition)->fixedInputBytes);
static_assert(sizeof(HvInputDeletePartition) == FindHypercallByCode(HypercallCode::HvCallDeletePartition)->fixedInputBytes);
static_assert(sizeof(HvInputGetPartitionProperty) == FindHypercallByCode(HypercallCode::HvCallGetPartitionProperty)->fixedInputBytes);
static_assert(sizeof(HvOutputGetPartitionProperty) == FindHypercallByCode(HypercallCode::HvCallGetPartitionProperty)->fixedOutputBytes);
static_assert(sizeof(HvInputSetPartitionProperty) == FindHypercallByCode(HypercallCode::HvCallSetPartitionProperty)->fixedInputBytes);
static_assert(sizeof(HvOutputGetPartitionId) == FindHypercallByCode(HypercallCode::HvCallGetPartitionId)->fixedOutputBytes);
static_assert(sizeof(HvInputGetNextChildPartition) == FindHypercallByCode(HypercallCode::HvCallGetNextChildPartition)->fixedInputBytes);
static_assert(sizeof(HvOutputGetNextChildPartition) == FindHypercallByCode(HypercallCode::HvCallGetNextChildPartition)->fixedOutputBytes);
static_assert(sizeof(HvInputDepositMemory) == FindHypercallByCode(HypercallCode::HvCallDepositMemory)->fixedInputBytes);
static_assert(sizeof(HvSpaPageNumber) == FindHypercallByCode(HypercallCode::HvCallDepositMemory)->repInputBytes);
static_assert(sizeof(HvInputWithdrawMemory) == FindHypercallByCode(HypercallCode::HvCallWithdrawMemory)->fixedInputBytes);
static_assert(sizeof(HvSpaPageNumber) == FindHypercallByCode(HypercallCode::HvCallWithdrawMemory)->repOutputBytes);
static_assert(sizeof(HvInputGetMemoryBalance) == FindHypercallByCode(HypercallCode::HvCallGetMemoryBalance)->fixedInputBytes);
static_assert(sizeof(HvOutputGetMemoryBalance) == FindHypercallByCode(HypercallCode::HvCallGetMemoryBalance)->fixedOutputBytes);
static_assert(sizeof(HvInputMapGpaPages) == FindHypercallByCode(HypercallCode::HvCallMapGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputUnmapGpaPages) == FindHypercallByCode(HypercallCode::HvCallUnmapGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputInstallIntercept) == FindHypercallByCode(HypercallCode::HvCallInstallIntercept)->fixedInputBytes);
static_assert(sizeof(HvInputCreateVp) == FindHypercallByCode(HypercallCode::HvCallCreateVp)->fixedInputBytes);
static_assert(sizeof(HvInputDeleteVp) == FindHypercallByCode(HypercallCode::HvCallDeleteVp)->fixedInputBytes);
static_assert(sizeof(HvInputGetVpRegisters) == FindHypercallByCode(HypercallCode::HvCallGetVpRegisters)->fixedInputBytes);
static_assert(sizeof(HvRegisterName) == FindHypercallByCode(HypercallCode::HvCallGetVpRegisters)->repInputBytes);
static_assert(sizeof(HvRegisterValue) == FindHypercallByCode(HypercallCode::HvCallGetVpRegisters)->repOutputBytes);
static_assert(sizeof(HvInputSetVpRegisters) == FindHypercallByCode(HypercallCode::HvCallSetVpRegisters)->fixedInputBytes);
static_assert(sizeof(HvRegisterAssoc) == FindHypercallByCode(HypercallCode::HvCallSetVpRegisters)->repInputBytes);
static_assert(sizeof(HvInputTranslateVirtualAddress) == FindHypercallByCode(HypercallCode::HvCallTranslateVirtualAddress)->fixedInputBytes);
static_assert(sizeof(HvOutputTranslateVirtualAddress) == FindHypercallByCode(HypercallCode::HvCallTranslateVirtualAddress)->fixedOutputBytes);
static_assert(sizeof(HvOutputTranslateVirtualAddressEx) == FindHypercallByCode(HypercallCode::HvCallTranslateVirtualAddressEx)->fixedOutputBytes);
static_assert(sizeof(HvInputPostMessage) == FindHypercallByCode(HypercallCode::HvCallPostMessage)->fixedInputBytes);
static_assert(sizeof(HvInputSignalEvent) == FindHypercallByCode(HypercallCode::HvCallSignalEvent)->fixedInputBytes);
static_assert(sizeof(HvInputStartVirtualProcessor) == FindHypercallByCode(HypercallCode::HvCallStartVirtualProcessor)->fixedInputBytes);
static_assert(sizeof(HvInputGetVpIndexFromApicId) == FindHypercallByCode(HypercallCode::HvCallGetVpIndexFromApicId)->fixedInputBytes);
static_assert(sizeof(HvInputFlushGuestPhysicalAddressSpace) == FindHypercallByCode(HypercallCode::HvCallFlushGuestPhysicalAddressSpace)->fixedInputBytes);
static_assert(sizeof(HvInputFlushGuestPhysicalAddressList) == FindHypercallByCode(HypercallCode::HvCallFlushGuestPhysicalAddressList)->fixedInputBytes);
static_assert(sizeof(HvOutputCreateCpuGroup) == FindHypercallByCode(HypercallCode::HvCallCreateCpuGroup)->fixedOutputBytes);
static_assert(sizeof(HvInputDeleteCpuGroup) == FindHypercallByCode(HypercallCode::HvCallDeleteCpuGroup)->fixedInputBytes);
static_assert(sizeof(HvInputGetCpuGroupProperty) == FindHypercallByCode(HypercallCode::HvCallGetCpuGroupProperty)->fixedInputBytes);
static_assert(sizeof(HvOutputGetCpuGroupProperty) == FindHypercallByCode(HypercallCode::HvCallGetCpuGroupProperty)->fixedOutputBytes);
static_assert(sizeof(HvInputSetCpuGroupProperty) == FindHypercallByCode(HypercallCode::HvCallSetCpuGroupProperty)->fixedInputBytes);
static_assert(sizeof(HvInputSignalEventDirect) == FindHypercallByCode(HypercallCode::HvCallSignalEventDirect)->fixedInputBytes);
static_assert(sizeof(HvOutputSignalEventDirect) == FindHypercallByCode(HypercallCode::HvCallSignalEventDirect)->fixedOutputBytes);
static_assert(sizeof(HvInputPostMessageDirect) == FindHypercallByCode(HypercallCode::HvCallPostMessageDirect)->fixedInputBytes);
static_assert(sizeof(HvInputModifySparseGpaPageHostVisibility) == FindHypercallByCode(HypercallCode::HvCallModifySparseGpaPageHostVisibility)->fixedInputBytes);
static_assert(sizeof(HvInputMapVpStatePage) == FindHypercallByCode(HypercallCode::HvCallMapVpStatePage)->fixedInputBytes);
static_assert(sizeof(HvOutputMapVpStatePage) == FindHypercallByCode(HypercallCode::HvCallMapVpStatePage)->fixedOutputBytes);
static_assert(sizeof(HvInputUnmapVpStatePage) == FindHypercallByCode(HypercallCode::HvCallUnmapVpStatePage)->fixedInputBytes);
static_assert(sizeof(HvInputGetVpCpuidValues) == FindHypercallByCode(HypercallCode::HvCallGetVpCpuidValues)->fixedInputBytes);
static_assert(sizeof(HvCpuidLeafInfo) == FindHypercallByCode(HypercallCode::HvCallGetVpCpuidValues)->repInputBytes);
static_assert(sizeof(HvCpuidResult) == FindHypercallByCode(HypercallCode::HvCallGetVpCpuidValues)->repOutputBytes);
static_assert(sizeof(HvInputSetHwWatchdogConfig) == FindHypercallByCode(HypercallCode::HvCallSetHwWatchdogConfig)->fixedInputBytes);
static_assert(sizeof(HvInputPinUnpinGpaPageRanges) == FindHypercallByCode(HypercallCode::HvCallPinGpaPageRanges)->fixedInputBytes);
static_assert(sizeof(HvGpaPageRange) == FindHypercallByCode(HypercallCode::HvCallPinGpaPageRanges)->repInputBytes);
static_assert(sizeof(HvInputPinUnpinGpaPageRanges) == FindHypercallByCode(HypercallCode::HvCallUnpinGpaPageRanges)->fixedInputBytes);
static_assert(sizeof(HvInputReadGpa) == FindHypercallByCode(HypercallCode::HvCallReadGpa)->fixedInputBytes);
static_assert(sizeof(HvOutputReadGpa) == FindHypercallByCode(HypercallCode::HvCallReadGpa)->fixedOutputBytes);
static_assert(sizeof(HvInputWriteGpa) == FindHypercallByCode(HypercallCode::HvCallWriteGpa)->fixedInputBytes);
static_assert(sizeof(HvOutputWriteGpa) == FindHypercallByCode(HypercallCode::HvCallWriteGpa)->fixedOutputBytes);
static_assert(sizeof(HvInputClearVirtualInterrupt) == FindHypercallByCode(HypercallCode::HvCallClearVirtualInterrupt)->fixedInputBytes);
static_assert(sizeof(HvInputCreatePort) == FindHypercallByCode(HypercallCode::HvCallCreatePort)->fixedInputBytes);
static_assert(sizeof(HvInputDeletePort) == FindHypercallByCode(HypercallCode::HvCallDeletePort)->fixedInputBytes);
static_assert(sizeof(HvInputConnectPort) == FindHypercallByCode(HypercallCode::HvCallConnectPort)->fixedInputBytes);
static_assert(sizeof(HvInputGetPortProperty) == FindHypercallByCode(HypercallCode::HvCallGetPortProperty)->fixedInputBytes);
static_assert(sizeof(HvOutputGetPortProperty) == FindHypercallByCode(HypercallCode::HvCallGetPortProperty)->fixedOutputBytes);
static_assert(sizeof(HvInputSetPortProperty) == FindHypercallByCode(HypercallCode::HvCallSetPortProperty)->fixedInputBytes);
static_assert(sizeof(HvInputDisconnectPort) == FindHypercallByCode(HypercallCode::HvCallDisconnectPort)->fixedInputBytes);
static_assert(sizeof(HvInputInitializeEventLogBufferGroup) == FindHypercallByCode(HypercallCode::HvCallInitializeEventLogBufferGroup)->fixedInputBytes);
static_assert(sizeof(HvInputFinalizeEventLogBufferGroup) == FindHypercallByCode(HypercallCode::HvCallFinalizeEventLogBufferGroup)->fixedInputBytes);
static_assert(sizeof(HvInputCreateEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallCreateEventLogBuffer)->fixedInputBytes);
static_assert(sizeof(HvInputDeleteEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallDeleteEventLogBuffer)->fixedInputBytes);
static_assert(sizeof(HvInputUnmapEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallUnmapEventLogBuffer)->fixedInputBytes);
static_assert(sizeof(HvInputReleaseEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallReleaseEventLogBuffer)->fixedInputBytes);
static_assert(sizeof(HvInputFlushEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallFlushEventLogBuffer)->fixedInputBytes);
static_assert(sizeof(HvInputMapStatsPage) == FindHypercallByCode(HypercallCode::HvCallMapStatsPage)->fixedInputBytes);
static_assert(sizeof(HvOutputMapStatsPage) == FindHypercallByCode(HypercallCode::HvCallMapStatsPage)->fixedOutputBytes);
static_assert(sizeof(HvInputUnmapStatsPage) == FindHypercallByCode(HypercallCode::HvCallUnmapStatsPage)->fixedInputBytes);
static_assert(sizeof(HvInputMapSparseGpaPages) == FindHypercallByCode(HypercallCode::HvCallMapSparseGpaPages)->fixedInputBytes);
static_assert(sizeof(HvGpaMappingElement) == FindHypercallByCode(HypercallCode::HvCallMapSparseGpaPages)->repInputBytes);
static_assert(sizeof(HvInputAddLogicalProcessor) == FindHypercallByCode(HypercallCode::HvCallAddLogicalProcessor)->fixedInputBytes);
static_assert(sizeof(HvOutputAddLogicalProcessor) == FindHypercallByCode(HypercallCode::HvCallAddLogicalProcessor)->fixedOutputBytes);
static_assert(sizeof(HvInputRemoveLogicalProcessor) == FindHypercallByCode(HypercallCode::HvCallRemoveLogicalProcessor)->fixedInputBytes);
static_assert(sizeof(HvInputQueryNumaDistance) == FindHypercallByCode(HypercallCode::HvCallQueryNumaDistance)->fixedInputBytes);
static_assert(sizeof(HvOutputQueryNumaDistance) == FindHypercallByCode(HypercallCode::HvCallQueryNumaDistance)->fixedOutputBytes);
static_assert(sizeof(HvInputSetLogicalProcessorProperty) == FindHypercallByCode(HypercallCode::HvCallSetLogicalProcessorProperty)->fixedInputBytes);
static_assert(sizeof(HvInputGetLogicalProcessorProperty) == FindHypercallByCode(HypercallCode::HvCallGetLogicalProcessorProperty)->fixedInputBytes);
static_assert(sizeof(HvOutputGetLogicalProcessorProperty) == FindHypercallByCode(HypercallCode::HvCallGetLogicalProcessorProperty)->fixedOutputBytes);
static_assert(sizeof(HvInputAttachDevice) == FindHypercallByCode(HypercallCode::HvCallAttachDevice)->fixedInputBytes);
static_assert(sizeof(HvInputDetachDevice) == FindHypercallByCode(HypercallCode::HvCallDetachDevice)->fixedInputBytes);
static_assert(sizeof(HvInputEnterSleepState) == FindHypercallByCode(HypercallCode::HvCallEnterSleepState)->fixedInputBytes);
static_assert(sizeof(HvInputNotifyStandbyTransition) == FindHypercallByCode(HypercallCode::HvCallNotifyStandbyTransition)->fixedInputBytes);
static_assert(sizeof(HvInputNotifyPartitionEvent) == FindHypercallByCode(HypercallCode::HvCallNotifyPartitionEvent)->fixedInputBytes);
static_assert(sizeof(HvInputCreateDeviceDomain) == FindHypercallByCode(HypercallCode::HvCallCreateDeviceDomain)->fixedInputBytes);
static_assert(sizeof(HvInputAttachDeviceDomain) == FindHypercallByCode(HypercallCode::HvCallAttachDeviceDomain)->fixedInputBytes);
static_assert(sizeof(HvInputDetachDeviceDomain) == FindHypercallByCode(HypercallCode::HvCallDetachDeviceDomain)->fixedInputBytes);
static_assert(sizeof(HvInputDeleteDeviceDomain) == FindHypercallByCode(HypercallCode::HvCallDeleteDeviceDomain)->fixedInputBytes);
static_assert(sizeof(HvInputFlushDeviceDomain) == FindHypercallByCode(HypercallCode::HvCallFlushDeviceDomain)->fixedInputBytes);
static_assert(sizeof(HvInputAddPhysicalMemory) == FindHypercallByCode(HypercallCode::HvCallAddPhysicalMemory)->fixedInputBytes);
static_assert(sizeof(HvInputRemovePhysicalMemory) == FindHypercallByCode(HypercallCode::HvCallRemovePhysicalMemory)->fixedInputBytes);
static_assert(sizeof(HvInputCompleteIntercept) == FindHypercallByCode(HypercallCode::HvCallCompleteIntercept)->fixedInputBytes);
static_assert(sizeof(HvInputDispatchVp) == FindHypercallByCode(HypercallCode::HvCallDispatchVp)->fixedInputBytes);
static_assert(sizeof(HvOutputDispatchVp) == FindHypercallByCode(HypercallCode::HvCallDispatchVp)->fixedOutputBytes);
static_assert(sizeof(HvInputUpdatePerformanceStateCountersForLp) == FindHypercallByCode(HypercallCode::HvCallUpdatePerformanceStateCountersForLp)->fixedInputBytes);
static_assert(sizeof(HvInputWakeVirtualProcessors) == FindHypercallByCode(HypercallCode::HvCallWakeVirtualProcessors)->fixedInputBytes);
static_assert(sizeof(HvInputGetVpSetFromMda) == FindHypercallByCode(HypercallCode::HvCallGetVpSetFromMda)->fixedInputBytes);
static_assert(sizeof(HvOutputGetVpSetFromMda) == FindHypercallByCode(HypercallCode::HvCallGetVpSetFromMda)->fixedOutputBytes);
static_assert(sizeof(HvInputMemoryMappedIoRead) == FindHypercallByCode(HypercallCode::HvCallMemoryMappedIoRead)->fixedInputBytes);
static_assert(sizeof(HvOutputMemoryMappedIoRead) == FindHypercallByCode(HypercallCode::HvCallMemoryMappedIoRead)->fixedOutputBytes);
static_assert(sizeof(HvInputMemoryMappedIoWrite) == FindHypercallByCode(HypercallCode::HvCallMemoryMappedIoWrite)->fixedInputBytes);
static_assert(sizeof(HvInputSetPartitionPropertyEx) == FindHypercallByCode(HypercallCode::HvCallSetPartitionPropertyEx)->fixedInputBytes);
static_assert(sizeof(HvInputDisableHypEx) == FindHypercallByCode(HypercallCode::HvCallDisableHypEx)->fixedInputBytes);
static_assert(sizeof(HvInputFlushVirtualAddressListElement) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressList)->repInputBytes);
static_assert(sizeof(HvInputUpdateHvClock) == FindHypercallByCode(HypercallCode::HvCallUpdateHvClock)->fixedInputBytes);
static_assert(sizeof(HvInputUpdateSecFw) == FindHypercallByCode(HypercallCode::HvCallUpdateSecFw)->fixedInputBytes);
static_assert(sizeof(HvInputParkLogicalProcessors) == FindHypercallByCode(HypercallCode::HvCallParkLogicalProcessors)->fixedInputBytes);
static_assert(sizeof(HvInputInvokeHypervisorDebugger) == FindHypercallByCode(HypercallCode::HvCallInvokeHypervisorDebugger)->fixedInputBytes);
static_assert(sizeof(HvInputModifyVtlProtectionMaskElement) == FindHypercallByCode(HypercallCode::HvCallModifyVtlProtectionMask)->repInputBytes);
static_assert(sizeof(HvInputFlushVirtualAddressListExElement) == FindHypercallByCode(HypercallCode::HvCallFlushVirtualAddressListEx)->repInputBytes);
static_assert(sizeof(HvInputGetHypervisorPatchInformation) == FindHypercallByCode(HypercallCode::HvCallGetHypervisorPatchInformation)->fixedInputBytes);
static_assert(sizeof(HvOutputGetHypervisorPatchInformation) == FindHypercallByCode(HypercallCode::HvCallGetHypervisorPatchInformation)->fixedOutputBytes);
static_assert(sizeof(HvInputMapImagePages) == FindHypercallByCode(HypercallCode::HvCallMapImagePages)->fixedInputBytes);
static_assert(sizeof(HvInputMapImagePagesElement) == FindHypercallByCode(HypercallCode::HvCallMapImagePages)->repInputBytes);
static_assert(sizeof(HvInputCommitImagePages) == FindHypercallByCode(HypercallCode::HvCallCommitImagePages)->fixedInputBytes);
static_assert(sizeof(HvInputWritePerfRegister) == FindHypercallByCode(HypercallCode::HvCallWritePerfRegister)->fixedInputBytes);
static_assert(sizeof(HvInputReadPerfRegister) == FindHypercallByCode(HypercallCode::HvCallReadPerfRegister)->fixedInputBytes);
static_assert(sizeof(HvOutputReadPerfRegister) == FindHypercallByCode(HypercallCode::HvCallReadPerfRegister)->fixedOutputBytes);
static_assert(sizeof(HvInputDepositMemoryElement) == FindHypercallByCode(HypercallCode::HvCallDepositMemory)->repInputBytes);
static_assert(sizeof(HvOutputWithdrawMemoryElement) == FindHypercallByCode(HypercallCode::HvCallWithdrawMemory)->repOutputBytes);
static_assert(sizeof(HvInputMapGpaPagesElement) == FindHypercallByCode(HypercallCode::HvCallMapGpaPages)->repInputBytes);
static_assert(sizeof(HvInputGetVpRegistersElement) == FindHypercallByCode(HypercallCode::HvCallGetVpRegisters)->repInputBytes);
static_assert(sizeof(HvOutputGetVpRegistersElement) == FindHypercallByCode(HypercallCode::HvCallGetVpRegisters)->repOutputBytes);
static_assert(sizeof(HvInputSetVpRegistersElement) == FindHypercallByCode(HypercallCode::HvCallSetVpRegisters)->repInputBytes);
static_assert(sizeof(HvInputAssertVirtualInterruptLegacy) == FindHypercallByCode(HypercallCode::HvCallAssertVirtualInterruptLegacy)->fixedInputBytes);
static_assert(sizeof(HvInputSavePartitionState) == FindHypercallByCode(HypercallCode::HvCallSavePartitionState)->fixedInputBytes);
static_assert(sizeof(HvOutputSavePartitionState) == FindHypercallByCode(HypercallCode::HvCallSavePartitionState)->fixedOutputBytes);
static_assert(sizeof(HvInputRestorePartitionState) == FindHypercallByCode(HypercallCode::HvCallRestorePartitionState)->fixedInputBytes);
static_assert(sizeof(HvOutputRestorePartitionState) == FindHypercallByCode(HypercallCode::HvCallRestorePartitionState)->fixedOutputBytes);
static_assert(sizeof(HvInputMapEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallMapEventLogBuffer)->fixedInputBytes);
static_assert(sizeof(HvOutputMapEventLogBuffer) == FindHypercallByCode(HypercallCode::HvCallMapEventLogBuffer)->fixedOutputBytes);
static_assert(sizeof(HvInputSetEventLogGroupSources) == FindHypercallByCode(HypercallCode::HvCallSetEventLogGroupSources)->fixedInputBytes);
static_assert(sizeof(HvInputPostDebugData) == FindHypercallByCode(HypercallCode::HvCallPostDebugData)->fixedInputBytes);
static_assert(sizeof(HvOutputPostDebugData) == FindHypercallByCode(HypercallCode::HvCallPostDebugData)->fixedOutputBytes);
static_assert(sizeof(HvInputRetrieveDebugData) == FindHypercallByCode(HypercallCode::HvCallRetrieveDebugData)->fixedInputBytes);
static_assert(sizeof(HvOutputRetrieveDebugData) == FindHypercallByCode(HypercallCode::HvCallRetrieveDebugData)->fixedOutputBytes);
static_assert(sizeof(HvInputResetDebugSession) == FindHypercallByCode(HypercallCode::HvCallResetDebugSession)->fixedInputBytes);
static_assert(sizeof(HvOutputResetDebugSession) == FindHypercallByCode(HypercallCode::HvCallResetDebugSession)->fixedOutputBytes);
static_assert(sizeof(HvInputMapSparseGpaPagesElement) == FindHypercallByCode(HypercallCode::HvCallMapSparseGpaPages)->repInputBytes);
static_assert(sizeof(HvInputSetHvDebugProperty) == FindHypercallByCode(HypercallCode::HvCallSetHvDebugProperty)->fixedInputBytes);
static_assert(sizeof(HvInputGetSystemInformation) == FindHypercallByCode(HypercallCode::HvCallGetSystemInformation)->fixedInputBytes);
static_assert(sizeof(HvOutputGetSystemInformation) == FindHypercallByCode(HypercallCode::HvCallGetSystemInformation)->fixedOutputBytes);
static_assert(sizeof(HvInputMapDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallMapDeviceInterrupt)->fixedInputBytes);
static_assert(sizeof(HvOutputMapDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallMapDeviceInterrupt)->fixedOutputBytes);
static_assert(sizeof(HvInputUnmapDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallUnmapDeviceInterrupt)->fixedInputBytes);
static_assert(sizeof(HvInputRetargetDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallRetargetDeviceInterrupt)->fixedInputBytes);
static_assert(sizeof(HvInputRetargetDeviceInterruptEx) == FindHypercallByCode(HypercallCode::HvCallRetargetDeviceInterruptEx)->fixedInputBytes);
static_assert(sizeof(HvOutputRetargetDeviceInterruptEx) == FindHypercallByCode(HypercallCode::HvCallRetargetDeviceInterruptEx)->fixedOutputBytes);
static_assert(sizeof(HvInputAssertDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallAssertDeviceInterrupt)->fixedInputBytes);
static_assert(sizeof(HvInputPrepareForHibernate) == FindHypercallByCode(HypercallCode::HvCallPrepareForHibernate)->fixedInputBytes);
static_assert(sizeof(HvOutputPrepareForHibernate) == FindHypercallByCode(HypercallCode::HvCallPrepareForHibernate)->fixedOutputBytes);
static_assert(sizeof(HvInputGetLogicalProcessorRegistersElement) == FindHypercallByCode(HypercallCode::HvCallGetLogicalProcessorRegisters)->repInputBytes);
static_assert(sizeof(HvOutputGetLogicalProcessorRegistersElement) == FindHypercallByCode(HypercallCode::HvCallGetLogicalProcessorRegisters)->repOutputBytes);
static_assert(sizeof(HvInputSetLogicalProcessorRegistersElement) == FindHypercallByCode(HypercallCode::HvCallSetLogicalProcessorRegisters)->repInputBytes);
static_assert(sizeof(HvInputQueryAssociatedLpsForMda) == FindHypercallByCode(HypercallCode::HvCallQueryAssociatedLpsForMda)->fixedInputBytes);
static_assert(sizeof(HvOutputQueryAssociatedLpsForMda) == FindHypercallByCode(HypercallCode::HvCallQueryAssociatedLpsForMda)->fixedOutputBytes);
static_assert(sizeof(HvInputNotifyPortRingEmpty) == FindHypercallByCode(HypercallCode::HvCallNotifyPortRingEmpty)->fixedInputBytes);
static_assert(sizeof(HvInputInjectSyntheticMachineCheckEvent) == FindHypercallByCode(HypercallCode::HvCallInjectSyntheticMachineCheckEvent)->fixedInputBytes);
static_assert(sizeof(HvInputScrubPartition) == FindHypercallByCode(HypercallCode::HvCallScrubPartition)->fixedInputBytes);
static_assert(sizeof(HvInputCollectLivedump) == FindHypercallByCode(HypercallCode::HvCallCollectLivedump)->fixedInputBytes);
static_assert(sizeof(HvOutputCollectLivedump) == FindHypercallByCode(HypercallCode::HvCallCollectLivedump)->fixedOutputBytes);
static_assert(sizeof(HvInputDisableHypervisor) == FindHypercallByCode(HypercallCode::HvCallDisableHypervisor)->fixedInputBytes);
static_assert(sizeof(HvInputModifySparseGpaPages) == FindHypercallByCode(HypercallCode::HvCallModifySparseGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputModifySparseGpaPagesElement) == FindHypercallByCode(HypercallCode::HvCallModifySparseGpaPages)->repInputBytes);
static_assert(sizeof(HvInputRegisterInterceptResult) == FindHypercallByCode(HypercallCode::HvCallRegisterInterceptResult)->fixedInputBytes);
static_assert(sizeof(HvInputUnregisterInterceptResult) == FindHypercallByCode(HypercallCode::HvCallUnregisterInterceptResult)->fixedInputBytes);
static_assert(sizeof(HvInputAssertVirtualInterrupt) == FindHypercallByCode(HypercallCode::HvCallAssertVirtualInterrupt)->fixedInputBytes);
static_assert(sizeof(HvInputCreatePortV2) == FindHypercallByCode(HypercallCode::HvCallCreatePortV2)->fixedInputBytes);
static_assert(sizeof(HvInputConnectPortV2) == FindHypercallByCode(HypercallCode::HvCallConnectPortV2)->fixedInputBytes);
static_assert(sizeof(HvInputGetSpaPageList) == FindHypercallByCode(HypercallCode::HvCallGetSpaPageList)->fixedInputBytes);
static_assert(sizeof(HvOutputGetSpaPageList) == FindHypercallByCode(HypercallCode::HvCallGetSpaPageList)->fixedOutputBytes);
static_assert(sizeof(HvInputGetVpIndexFromApicIdElement) == FindHypercallByCode(HypercallCode::HvCallGetVpIndexFromApicId)->repInputBytes);
static_assert(sizeof(HvOutputGetVpIndexFromApicIdElement) == FindHypercallByCode(HypercallCode::HvCallGetVpIndexFromApicId)->repOutputBytes);
static_assert(sizeof(HvInputInitializePowerStatistics) == FindHypercallByCode(HypercallCode::HvCallInitializePowerStatistics)->fixedInputBytes);
static_assert(sizeof(HvOutputInitializePowerStatistics) == FindHypercallByCode(HypercallCode::HvCallInitializePowerStatistics)->fixedOutputBytes);
static_assert(sizeof(HvInputSetPowerProperty) == FindHypercallByCode(HypercallCode::HvCallSetPowerProperty)->fixedInputBytes);
static_assert(sizeof(HvInputCreatePasidSpace) == FindHypercallByCode(HypercallCode::HvCallCreatePasidSpace)->fixedInputBytes);
static_assert(sizeof(HvInputSlot_0x009E) == FindHypercallByCode(HypercallCode::HvCallSlot_0x009E)->fixedInputBytes);
static_assert(sizeof(HvInputSetPasidAddressSpace) == FindHypercallByCode(HypercallCode::HvCallSetPasidAddressSpace)->fixedInputBytes);
static_assert(sizeof(HvInputFlushPasidAddressSpace) == FindHypercallByCode(HypercallCode::HvCallFlushPasidAddressSpace)->fixedInputBytes);
static_assert(sizeof(HvInputFlushPasidAddressList) == FindHypercallByCode(HypercallCode::HvCallFlushPasidAddressList)->fixedInputBytes);
static_assert(sizeof(HvInputFlushPasidAddressListElement) == FindHypercallByCode(HypercallCode::HvCallFlushPasidAddressList)->repInputBytes);
static_assert(sizeof(HvInputAttachPasidSpace) == FindHypercallByCode(HypercallCode::HvCallAttachPasidSpace)->fixedInputBytes);
static_assert(sizeof(HvInputDetachPasidSpace) == FindHypercallByCode(HypercallCode::HvCallDetachPasidSpace)->fixedInputBytes);
static_assert(sizeof(HvInputEnablePasid) == FindHypercallByCode(HypercallCode::HvCallEnablePasid)->fixedInputBytes);
static_assert(sizeof(HvInputDisablePasid) == FindHypercallByCode(HypercallCode::HvCallDisablePasid)->fixedInputBytes);
static_assert(sizeof(HvInputAcknowledgePageRequestElement) == FindHypercallByCode(HypercallCode::HvCallAcknowledgePageRequest)->repInputBytes);
static_assert(sizeof(HvInputCreatePrQueue) == FindHypercallByCode(HypercallCode::HvCallCreatePrQueue)->fixedInputBytes);
static_assert(sizeof(HvInputDeletePrQueue) == FindHypercallByCode(HypercallCode::HvCallDeletePrQueue)->fixedInputBytes);
static_assert(sizeof(HvInputClearPrqStalled) == FindHypercallByCode(HypercallCode::HvCallClearPrqStalled)->fixedInputBytes);
static_assert(sizeof(HvInputGetDeviceCapabilities) == FindHypercallByCode(HypercallCode::HvCallGetDeviceCapabilities)->fixedInputBytes);
static_assert(sizeof(HvOutputGetDeviceCapabilities) == FindHypercallByCode(HypercallCode::HvCallGetDeviceCapabilities)->fixedOutputBytes);
static_assert(sizeof(HvInputSetPhysicalDeviceProperty) == FindHypercallByCode(HypercallCode::HvCallSetPhysicalDeviceProperty)->fixedInputBytes);
static_assert(sizeof(HvInputTranslateVirtualAddressEx) == FindHypercallByCode(HypercallCode::HvCallTranslateVirtualAddressEx)->fixedInputBytes);
static_assert(sizeof(HvInputCheckForIoIntercept) == FindHypercallByCode(HypercallCode::HvCallCheckForIoIntercept)->fixedInputBytes);
static_assert(sizeof(HvOutputCheckForIoIntercept) == FindHypercallByCode(HypercallCode::HvCallCheckForIoIntercept)->fixedOutputBytes);
static_assert(sizeof(HvInputSetGpaPageAttributes) == FindHypercallByCode(HypercallCode::HvCallSetGpaPageAttributes)->fixedInputBytes);
static_assert(sizeof(HvInputSetGpaPageAttributesElement) == FindHypercallByCode(HypercallCode::HvCallSetGpaPageAttributes)->repInputBytes);
static_assert(sizeof(HvInputFlushGuestPhysicalAddressListElement) == FindHypercallByCode(HypercallCode::HvCallFlushGuestPhysicalAddressList)->repInputBytes);
static_assert(sizeof(HvInputMapDeviceGpaPages) == FindHypercallByCode(HypercallCode::HvCallMapDeviceGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputMapDeviceGpaPagesElement) == FindHypercallByCode(HypercallCode::HvCallMapDeviceGpaPages)->repInputBytes);
static_assert(sizeof(HvInputUnmapDeviceGpaPages) == FindHypercallByCode(HypercallCode::HvCallUnmapDeviceGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputGetCpuGroupAffinity) == FindHypercallByCode(HypercallCode::HvCallGetCpuGroupAffinity)->fixedInputBytes);
static_assert(sizeof(HvOutputGetCpuGroupAffinity) == FindHypercallByCode(HypercallCode::HvCallGetCpuGroupAffinity)->fixedOutputBytes);
static_assert(sizeof(HvInputGetNextCpuGroup) == FindHypercallByCode(HypercallCode::HvCallGetNextCpuGroup)->fixedInputBytes);
static_assert(sizeof(HvOutputGetNextCpuGroup) == FindHypercallByCode(HypercallCode::HvCallGetNextCpuGroup)->fixedOutputBytes);
static_assert(sizeof(HvInputGetNextCpuGroupPartition) == FindHypercallByCode(HypercallCode::HvCallGetNextCpuGroupPartition)->fixedInputBytes);
static_assert(sizeof(HvOutputGetNextCpuGroupPartition) == FindHypercallByCode(HypercallCode::HvCallGetNextCpuGroupPartition)->fixedOutputBytes);
static_assert(sizeof(HvInputPrecommitGpaPages) == FindHypercallByCode(HypercallCode::HvCallPrecommitGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputUncommitGpaPages) == FindHypercallByCode(HypercallCode::HvCallUncommitGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputProcessIommuPrq) == FindHypercallByCode(HypercallCode::HvCallProcessIommuPrq)->fixedInputBytes);
static_assert(sizeof(HvInputMapDeviceSparsePages) == FindHypercallByCode(HypercallCode::HvCallMapDeviceSparsePages)->fixedInputBytes);
static_assert(sizeof(HvInputMapDeviceSparsePagesElement) == FindHypercallByCode(HypercallCode::HvCallMapDeviceSparsePages)->repInputBytes);
static_assert(sizeof(HvInputUnmapDeviceSparsePages) == FindHypercallByCode(HypercallCode::HvCallUnmapDeviceSparsePages)->fixedInputBytes);
static_assert(sizeof(HvInputUnmapDeviceSparsePagesElement) == FindHypercallByCode(HypercallCode::HvCallUnmapDeviceSparsePages)->repInputBytes);
static_assert(sizeof(HvInputGetGpaPagesAccessState) == FindHypercallByCode(HypercallCode::HvCallGetGpaPagesAccessState)->fixedInputBytes);
static_assert(sizeof(HvOutputGetGpaPagesAccessStateElement) == FindHypercallByCode(HypercallCode::HvCallGetGpaPagesAccessState)->repOutputBytes);
static_assert(sizeof(HvInputGetSparseGpaPagesAccessState) == FindHypercallByCode(HypercallCode::HvCallGetSparseGpaPagesAccessState)->fixedInputBytes);
static_assert(sizeof(HvInputGetSparseGpaPagesAccessStateElement) == FindHypercallByCode(HypercallCode::HvCallGetSparseGpaPagesAccessState)->repInputBytes);
static_assert(sizeof(HvOutputGetSparseGpaPagesAccessStateElement) == FindHypercallByCode(HypercallCode::HvCallGetSparseGpaPagesAccessState)->repOutputBytes);
static_assert(sizeof(HvInputQueryVtlProtectionMaskRange) == FindHypercallByCode(HypercallCode::HvCallQueryVtlProtectionMaskRange)->fixedInputBytes);
static_assert(sizeof(HvOutputQueryVtlProtectionMaskRangeElement) == FindHypercallByCode(HypercallCode::HvCallQueryVtlProtectionMaskRange)->repOutputBytes);
static_assert(sizeof(HvInputModifyVtlProtectionMaskRange) == FindHypercallByCode(HypercallCode::HvCallModifyVtlProtectionMaskRange)->fixedInputBytes);
static_assert(sizeof(HvInputModifyVtlProtectionMaskRangeElement) == FindHypercallByCode(HypercallCode::HvCallModifyVtlProtectionMaskRange)->repInputBytes);
static_assert(sizeof(HvInputConfigureDeviceDomain) == FindHypercallByCode(HypercallCode::HvCallConfigureDeviceDomain)->fixedInputBytes);
static_assert(sizeof(HvInputFlushDeviceDomainVaList) == FindHypercallByCode(HypercallCode::HvCallFlushDeviceDomainVaList)->fixedInputBytes);
static_assert(sizeof(HvInputFlushDeviceDomainVaListElement) == FindHypercallByCode(HypercallCode::HvCallFlushDeviceDomainVaList)->repInputBytes);
static_assert(sizeof(HvInputAcquireSparseGpaPageHostAccess) == FindHypercallByCode(HypercallCode::HvCallAcquireSparseGpaPageHostAccess)->fixedInputBytes);
static_assert(sizeof(HvInputAcquireSparseGpaPageHostAccessElement) == FindHypercallByCode(HypercallCode::HvCallAcquireSparseGpaPageHostAccess)->repInputBytes);
static_assert(sizeof(HvInputReleaseSparseGpaPageHostAccess) == FindHypercallByCode(HypercallCode::HvCallReleaseSparseGpaPageHostAccess)->fixedInputBytes);
static_assert(sizeof(HvInputReleaseSparseGpaPageHostAccessElement) == FindHypercallByCode(HypercallCode::HvCallReleaseSparseGpaPageHostAccess)->repInputBytes);
static_assert(sizeof(HvInputCheckSparseGpaPageVtlAccess) == FindHypercallByCode(HypercallCode::HvCallCheckSparseGpaPageVtlAccess)->fixedInputBytes);
static_assert(sizeof(HvInputCheckSparseGpaPageVtlAccessElement) == FindHypercallByCode(HypercallCode::HvCallCheckSparseGpaPageVtlAccess)->repInputBytes);
static_assert(sizeof(HvOutputCheckSparseGpaPageVtlAccessElement) == FindHypercallByCode(HypercallCode::HvCallCheckSparseGpaPageVtlAccess)->repOutputBytes);
static_assert(sizeof(HvInputAcquireSparseSpaPageHostAccess) == FindHypercallByCode(HypercallCode::HvCallAcquireSparseSpaPageHostAccess)->fixedInputBytes);
static_assert(sizeof(HvInputAcquireSparseSpaPageHostAccessElement) == FindHypercallByCode(HypercallCode::HvCallAcquireSparseSpaPageHostAccess)->repInputBytes);
static_assert(sizeof(HvInputReleaseSparseSpaPageHostAccess) == FindHypercallByCode(HypercallCode::HvCallReleaseSparseSpaPageHostAccess)->fixedInputBytes);
static_assert(sizeof(HvInputReleaseSparseSpaPageHostAccessElement) == FindHypercallByCode(HypercallCode::HvCallReleaseSparseSpaPageHostAccess)->repInputBytes);
static_assert(sizeof(HvInputAcceptGpaPages) == FindHypercallByCode(HypercallCode::HvCallAcceptGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputUnacceptGpaPages) == FindHypercallByCode(HypercallCode::HvCallUnacceptGpaPages)->fixedInputBytes);
static_assert(sizeof(HvInputModifySparseGpaPageHostVisibilityElement) == FindHypercallByCode(HypercallCode::HvCallModifySparseGpaPageHostVisibility)->repInputBytes);
static_assert(sizeof(HvInputLockSparseGpaPageMapping) == FindHypercallByCode(HypercallCode::HvCallLockSparseGpaPageMapping)->fixedInputBytes);
static_assert(sizeof(HvInputLockSparseGpaPageMappingElement) == FindHypercallByCode(HypercallCode::HvCallLockSparseGpaPageMapping)->repInputBytes);
static_assert(sizeof(HvOutputLockSparseGpaPageMappingElement) == FindHypercallByCode(HypercallCode::HvCallLockSparseGpaPageMapping)->repOutputBytes);
static_assert(sizeof(HvInputUnlockSparseGpaPageMapping) == FindHypercallByCode(HypercallCode::HvCallUnlockSparseGpaPageMapping)->fixedInputBytes);
static_assert(sizeof(HvInputUnlockSparseGpaPageMappingElement) == FindHypercallByCode(HypercallCode::HvCallUnlockSparseGpaPageMapping)->repInputBytes);
static_assert(sizeof(HvInputRequestProcessorHalt) == FindHypercallByCode(HypercallCode::HvCallRequestProcessorHalt)->fixedInputBytes);
static_assert(sizeof(HvInputGetInterceptData) == FindHypercallByCode(HypercallCode::HvCallGetInterceptData)->fixedInputBytes);
static_assert(sizeof(HvOutputGetInterceptDataElement) == FindHypercallByCode(HypercallCode::HvCallGetInterceptData)->repOutputBytes);
static_assert(sizeof(HvInputQueryDeviceInterruptTarget) == FindHypercallByCode(HypercallCode::HvCallQueryDeviceInterruptTarget)->fixedInputBytes);
static_assert(sizeof(HvOutputQueryDeviceInterruptTarget) == FindHypercallByCode(HypercallCode::HvCallQueryDeviceInterruptTarget)->fixedOutputBytes);
static_assert(sizeof(HvInputGetVpState) == FindHypercallByCode(HypercallCode::HvCallGetVpState)->fixedInputBytes);
static_assert(sizeof(HvOutputGetVpState) == FindHypercallByCode(HypercallCode::HvCallGetVpState)->fixedOutputBytes);
static_assert(sizeof(HvInputSetVpState) == FindHypercallByCode(HypercallCode::HvCallSetVpState)->fixedInputBytes);
static_assert(sizeof(HvInputCreateIptBuffers) == FindHypercallByCode(HypercallCode::HvCallCreateIptBuffers)->fixedInputBytes);
static_assert(sizeof(HvOutputCreateIptBuffers) == FindHypercallByCode(HypercallCode::HvCallCreateIptBuffers)->fixedOutputBytes);
static_assert(sizeof(HvInputDeleteIptBuffers) == FindHypercallByCode(HypercallCode::HvCallDeleteIptBuffers)->fixedInputBytes);
static_assert(sizeof(HvInputControlHypervisorIptTrace) == FindHypercallByCode(HypercallCode::HvCallControlHypervisorIptTrace)->fixedInputBytes);
static_assert(sizeof(HvOutputControlHypervisorIptTrace) == FindHypercallByCode(HypercallCode::HvCallControlHypervisorIptTrace)->fixedOutputBytes);
static_assert(sizeof(HvInputReserveDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallReserveDeviceInterrupt)->fixedInputBytes);
static_assert(sizeof(HvInputPersistDevice) == FindHypercallByCode(HypercallCode::HvCallPersistDevice)->fixedInputBytes);
static_assert(sizeof(HvInputUnpersistDevice) == FindHypercallByCode(HypercallCode::HvCallUnpersistDevice)->fixedInputBytes);
static_assert(sizeof(HvInputPersistDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallPersistDeviceInterrupt)->fixedInputBytes);
static_assert(sizeof(HvOutputPersistDeviceInterrupt) == FindHypercallByCode(HypercallCode::HvCallPersistDeviceInterrupt)->fixedOutputBytes);
static_assert(sizeof(HvInputImportIsolatedPages) == FindHypercallByCode(HypercallCode::HvCallImportIsolatedPages)->fixedInputBytes);
static_assert(sizeof(HvInputImportIsolatedPagesElement) == FindHypercallByCode(HypercallCode::HvCallImportIsolatedPages)->repInputBytes);
static_assert(sizeof(HvInputCompleteIsolatedImport) == FindHypercallByCode(HypercallCode::HvCallCompleteIsolatedImport)->fixedInputBytes);
static_assert(sizeof(HvInputIssueSnpPspGuestRequest) == FindHypercallByCode(HypercallCode::HvCallIssueSnpPspGuestRequest)->fixedInputBytes);
static_assert(sizeof(HvInputSignalEventWithSchedulerAssist) == FindHypercallByCode(HypercallCode::HvCallSignalEventWithSchedulerAssist)->fixedInputBytes);
static_assert(sizeof(HvOutputSignalEventWithSchedulerAssist) == FindHypercallByCode(HypercallCode::HvCallSignalEventWithSchedulerAssist)->fixedOutputBytes);
static_assert(sizeof(HvInputGetVpCpuidValuesElement) == FindHypercallByCode(HypercallCode::HvCallGetVpCpuidValues)->repInputBytes);
static_assert(sizeof(HvOutputGetVpCpuidValuesElement) == FindHypercallByCode(HypercallCode::HvCallGetVpCpuidValues)->repOutputBytes);
static_assert(sizeof(HvInputSlot_0x00F5Element) == FindHypercallByCode(HypercallCode::HvCallSlot_0x00F5)->repInputBytes);
static_assert(sizeof(HvOutputSlot_0x00F5Element) == FindHypercallByCode(HypercallCode::HvCallSlot_0x00F5)->repOutputBytes);
static_assert(sizeof(HvInputSubsumeInitializedMemory) == FindHypercallByCode(HypercallCode::HvCallSubsumeInitializedMemory)->fixedInputBytes);
static_assert(sizeof(HvInputSubsumeInitializedMemoryElement) == FindHypercallByCode(HypercallCode::HvCallSubsumeInitializedMemory)->repInputBytes);
static_assert(sizeof(HvInputSubsumeVp) == FindHypercallByCode(HypercallCode::HvCallSubsumeVp)->fixedInputBytes);
static_assert(sizeof(HvInputSlot_0x00FF) == FindHypercallByCode(HypercallCode::HvCallSlot_0x00FF)->fixedInputBytes);
static_assert(sizeof(HvInputSlot_0x00FFElement) == FindHypercallByCode(HypercallCode::HvCallSlot_0x00FF)->repInputBytes);
static_assert(sizeof(HvInputSetDeviceCapabilities) == FindHypercallByCode(HypercallCode::HvCallSetDeviceCapabilities)->fixedInputBytes);
static_assert(sizeof(HvInputGetPartitionPropertyEx) == FindHypercallByCode(HypercallCode::HvCallGetPartitionPropertyEx)->fixedInputBytes);
static_assert(sizeof(HvOutputGetPartitionPropertyEx) == FindHypercallByCode(HypercallCode::HvCallGetPartitionPropertyEx)->fixedOutputBytes);
static_assert(sizeof(HvInputGetGpaRangesAccessState) == FindHypercallByCode(HypercallCode::HvCallGetGpaRangesAccessState)->fixedInputBytes);
static_assert(sizeof(HvOutputGetGpaRangesAccessStateElement) == FindHypercallByCode(HypercallCode::HvCallGetGpaRangesAccessState)->repOutputBytes);
static_assert(sizeof(HvInputRestoreTime) == FindHypercallByCode(HypercallCode::HvCallRestoreTime)->fixedInputBytes);
static_assert(sizeof(HvInputQueryAssociatedProcessors) == FindHypercallByCode(HypercallCode::HvCallQueryAssociatedProcessors)->fixedInputBytes);
static_assert(sizeof(HvOutputQueryAssociatedProcessors) == FindHypercallByCode(HypercallCode::HvCallQueryAssociatedProcessors)->fixedOutputBytes);
static_assert(sizeof(HvInputQueryPartitionReservedPages) == FindHypercallByCode(HypercallCode::HvCallQueryPartitionReservedPages)->fixedInputBytes);
static_assert(sizeof(HvOutputQueryPartitionReservedPages) == FindHypercallByCode(HypercallCode::HvCallQueryPartitionReservedPages)->fixedOutputBytes);
static_assert(sizeof(HvInputMapDmaRangesElement) == FindHypercallByCode(HypercallCode::HvCallMapDmaRanges)->repInputBytes);
static_assert(sizeof(HvInputUnmapDmaRangesElement) == FindHypercallByCode(HypercallCode::HvCallUnmapDmaRanges)->repInputBytes);
static_assert(sizeof(HvInputAttachPrQueue) == FindHypercallByCode(HypercallCode::HvCallAttachPrQueue)->fixedInputBytes);
static_assert(sizeof(HvInputDetachPrQueue) == FindHypercallByCode(HypercallCode::HvCallDetachPrQueue)->fixedInputBytes);
static_assert(sizeof(HvInputReserveDeviceDomainAttachment) == FindHypercallByCode(HypercallCode::HvCallReserveDeviceDomainAttachment)->fixedInputBytes);
static_assert(sizeof(HvInputUnreserveDeviceDomainAttachment) == FindHypercallByCode(HypercallCode::HvCallUnreserveDeviceDomainAttachment)->fixedInputBytes);
static_assert(sizeof(HvInputPinGpaPageRanges) == FindHypercallByCode(HypercallCode::HvCallPinGpaPageRanges)->fixedInputBytes);
static_assert(sizeof(HvInputPinGpaPageRangesElement) == FindHypercallByCode(HypercallCode::HvCallPinGpaPageRanges)->repInputBytes);
static_assert(sizeof(HvInputUnpinGpaPageRanges) == FindHypercallByCode(HypercallCode::HvCallUnpinGpaPageRanges)->fixedInputBytes);
static_assert(sizeof(HvInputUnpinGpaPageRangesElement) == FindHypercallByCode(HypercallCode::HvCallUnpinGpaPageRanges)->repInputBytes);
static_assert(sizeof(HvInputSetCpuGroupAffinity) == FindHypercallByCode(HypercallCode::HvCallSetCpuGroupAffinity)->fixedInputBytes);
static_assert(ExtendedHypercalls.size() == HypercallsSummary::ExtendedHypercalls);
} // namespace CbNt::Native::Builds::Win11_26340_10032

#include "NtMacroGuardPop.inc"
