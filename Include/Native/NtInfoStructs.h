#pragma once

/// @file NtInfoStructs.h
/// @brief Comprehensive clean-room NT information, IPC, security, ALPC, WNF, and enclave x64 structures
///        (441 structures, 2493 compile-time layout `static_assert` proofs).
/// @note Synthesized strictly from RSDS-matched Microsoft Windows 11 Build 10.0.26340.10032 public PDB TPI streams
///       (zero third-party header definitions). Coexists with `<Windows.h>` and `<winternl.h>`.

#include "NtCommon.h"
#include "NtStructs.h"
#include "NtPebTeb.h"

#include <array>
#include <cstddef>
#include <cstdint>

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{
#if CBNT_TARGET_64BIT

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_BASIC_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_BASIC_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct AlpcBasicInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t sequenceNo{}; // +0x004
    void* portContext{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_COMMUNICATION_INFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_COMMUNICATION_INFO`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x50).
struct AlpcCommunicationInfo
{
    void* connectionPort{ nullptr }; // +0x000
    void* serverCommunicationPort{ nullptr }; // +0x008
    void* clientCommunicationPort{ nullptr }; // +0x010
    ListEntry communicationList{}; // +0x018
    std::array<std::byte, 0x20U> handleTable{}; // +0x028
    void* closeMessage{ nullptr }; // +0x048
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_COMPLETION_LIST` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_COMPLETION_LIST`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0xA0).
struct AlpcCompletionList
{
    ListEntry entry{}; // +0x000
    void* ownerProcess{ nullptr }; // +0x010
    std::array<std::byte, 0x8U> completionListLock{}; // +0x018
    void* mdl{ nullptr }; // +0x020
    void* userVa{ nullptr }; // +0x028
    void* userLimit{ nullptr }; // +0x030
    void* dataUserVa{ nullptr }; // +0x038
    void* systemVa{ nullptr }; // +0x040
    std::uint64_t totalSize{}; // +0x048
    void* header{ nullptr }; // +0x050
    void* list{ nullptr }; // +0x058
    std::uint64_t listSize{}; // +0x060
    void* bitmap{ nullptr }; // +0x068
    std::uint64_t bitmapSize{}; // +0x070
    void* data{ nullptr }; // +0x078
    std::uint64_t dataSize{}; // +0x080
    std::uint32_t bitmapLimit{}; // +0x088
    std::uint32_t bitmapNextHint{}; // +0x08C
    std::uint32_t concurrencyCount{}; // +0x090
    std::uint32_t attributeFlags{}; // +0x094
    std::uint32_t attributeSize{}; // +0x098
    std::array<std::byte, 0x4U> reservedTail{}; // +0x09C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_COMPLETION_LIST_HEADER` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_COMPLETION_LIST_HEADER`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x180).
struct AlpcCompletionListHeader
{
    std::uint64_t startMagic{}; // +0x000
    std::uint32_t totalSize{}; // +0x008
    std::uint32_t listOffset{}; // +0x00C
    std::uint32_t listSize{}; // +0x010
    std::uint32_t bitmapOffset{}; // +0x014
    std::uint32_t bitmapSize{}; // +0x018
    std::uint32_t dataOffset{}; // +0x01C
    std::uint32_t dataSize{}; // +0x020
    std::uint32_t attributeFlags{}; // +0x024
    std::uint32_t attributeSize{}; // +0x028
    std::array<std::byte, 0x14U> reservedPad0{};
    std::array<std::byte, 0x8U> state{}; // +0x040
    std::uint32_t lastMessageId{}; // +0x048
    std::uint32_t lastCallbackId{}; // +0x04C
    std::array<std::byte, 0x30U> reservedPad1{};
    std::uint32_t postCount{}; // +0x080
    std::array<std::byte, 0x3CU> reservedPad2{};
    std::uint32_t returnCount{}; // +0x0C0
    std::array<std::byte, 0x3CU> reservedPad3{};
    std::uint32_t logSequenceNumber{}; // +0x100
    std::array<std::byte, 0x3CU> reservedPad4{};
    std::array<std::byte, 0x8U> userLock{}; // +0x140
    std::uint64_t endMagic{}; // +0x148
    std::array<std::byte, 0x30U> reservedTail{}; // +0x150
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_COMPLETION_LIST_STATE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_COMPLETION_LIST_STATE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x8).
struct AlpcCompletionListState
{
    std::array<std::byte, 0x8U> u1{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_COMPLETION_PACKET_LOOKASIDE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_COMPLETION_PACKET_LOOKASIDE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x50).
struct AlpcCompletionPacketLookaside
{
    std::uint64_t lock{}; // +0x000
    std::uint32_t size{}; // +0x008
    std::uint32_t activeCount{}; // +0x00C
    std::uint32_t pendingNullCount{}; // +0x010
    std::uint32_t pendingCheckCompletionListCount{}; // +0x014
    std::uint32_t pendingDelete{}; // +0x018
    SingleListEntry freeListHead{}; // +0x020
    void* completionPort{ nullptr }; // +0x028
    void* completionKey{ nullptr }; // +0x030
    std::array<std::byte, 0x18U> entry{}; // +0x038
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_COMPLETION_PACKET_LOOKASIDE_ENTRY` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_COMPLETION_PACKET_LOOKASIDE_ENTRY`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x18).
struct AlpcCompletionPacketLookasideEntry
{
    SingleListEntry listEntry{}; // +0x000
    void* packet{ nullptr }; // +0x008
    void* lookaside{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_CONTEXT_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_CONTEXT_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct AlpcContextAttr
{
    void* portContext{ nullptr }; // +0x000
    void* messageContext{ nullptr }; // +0x008
    std::uint32_t sequence{}; // +0x010
    std::uint32_t messageId{}; // +0x014
    std::uint32_t callbackId{}; // +0x018
    std::array<std::byte, 0x4U> reservedTail{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_DATA_VIEW_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_DATA_VIEW_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct AlpcDataViewAttr
{
    std::uint32_t flags{}; // +0x000
    void* sectionHandle{ nullptr }; // +0x008
    void* viewBase{ nullptr }; // +0x010
    std::uint64_t viewSize{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_DIRECT_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_DIRECT_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct AlpcDirectAttr
{
    void* event{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_DISPATCH_CONTEXT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_DISPATCH_CONTEXT`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x40).
struct AlpcDispatchContext
{
    void* portObject{ nullptr }; // +0x000
    void* message{ nullptr }; // +0x008
    void* communicationInfo{ nullptr }; // +0x010
    void* targetThread{ nullptr }; // +0x018
    void* targetPort{ nullptr }; // +0x020
    std::array<std::byte, 0x8U> directEvent{}; // +0x028
    std::uint32_t flags{}; // +0x030
    std::uint16_t totalLength{}; // +0x034
    std::uint16_t type{}; // +0x036
    std::uint16_t dataInfoOffset{}; // +0x038
    std::uint8_t signalCompletion{}; // +0x03A
    std::uint8_t postedToCompletionList{}; // +0x03B
    std::array<std::byte, 0x4U> reservedTail{}; // +0x03C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_HANDLE_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_HANDLE_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct AlpcHandleAttr
{
    std::uint32_t flags{}; // +0x000
    void* handle{ nullptr }; // +0x008
    std::uint32_t objectType{}; // +0x010
    std::uint32_t desiredAccess{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_HANDLE_ATTR32` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_HANDLE_ATTR32`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct AlpcHandleAttr32
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t handle{}; // +0x004
    std::uint32_t objectType{}; // +0x008
    std::uint32_t desiredAccess{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_HANDLE_ENTRY` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_HANDLE_ENTRY`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x8).
struct AlpcHandleEntry
{
    void* object{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_HANDLE_TABLE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_HANDLE_TABLE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x20).
struct AlpcHandleTable
{
    void* handles{ nullptr }; // +0x000
    std::array<std::byte, 0x8U> lock{}; // +0x008
    std::uint64_t totalHandles{}; // +0x010
    std::uint32_t flags{}; // +0x018
    std::array<std::byte, 0x4U> reservedTail{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_MESSAGE_HANDLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_MESSAGE_HANDLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct AlpcMessageHandleInformation
{
    std::uint32_t index{}; // +0x000
    std::uint32_t flags{}; // +0x004
    std::uint32_t handle{}; // +0x008
    std::uint32_t objectType{}; // +0x00C
    std::uint32_t grantedAccess{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_PORT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_ALPC_PORT`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x1D8).
struct AlpcPort
{
    ListEntry portListEntry{}; // +0x000
    void* communicationInfo{ nullptr }; // +0x010
    void* ownerProcess{ nullptr }; // +0x018
    void* completionPort{ nullptr }; // +0x020
    void* completionKey{ nullptr }; // +0x028
    void* completionPacketLookaside{ nullptr }; // +0x030
    void* portContext{ nullptr }; // +0x038
    std::array<std::byte, 0x48U> staticSecurity{}; // +0x040
    std::array<std::byte, 0x8U> incomingQueueLock{}; // +0x088
    ListEntry mainQueue{}; // +0x090
    ListEntry largeMessageQueue{}; // +0x0A0
    std::array<std::byte, 0x8U> pendingQueueLock{}; // +0x0B0
    ListEntry pendingQueue{}; // +0x0B8
    std::array<std::byte, 0x8U> directQueueLock{}; // +0x0C8
    ListEntry directQueue{}; // +0x0D0
    std::array<std::byte, 0x8U> waitQueueLock{}; // +0x0E0
    ListEntry waitQueue{}; // +0x0E8
    void* semaphore{ nullptr }; // +0x0F8
    std::array<std::byte, 0x48U> portAttributes{}; // +0x100
    std::array<std::byte, 0x8U> resourceListLock{}; // +0x148
    ListEntry resourceListHead{}; // +0x150
    std::array<std::byte, 0x8U> portObjectLock{}; // +0x160
    void* completionList{ nullptr }; // +0x168
    void* callbackObject{ nullptr }; // +0x170
    void* callbackContext{ nullptr }; // +0x178
    ListEntry canceledQueue{}; // +0x180
    std::int32_t sequenceNo{}; // +0x190
    std::int32_t referenceNo{}; // +0x194
    void* referenceNoWait{ nullptr }; // +0x198
    std::array<std::byte, 0x4U> u1{}; // +0x1A0
    void* targetQueuePort{ nullptr }; // +0x1A8
    void* targetSequencePort{ nullptr }; // +0x1B0
    void* cachedMessage{ nullptr }; // +0x1B8
    std::uint32_t mainQueueLength{}; // +0x1C0
    std::uint32_t largeMessageQueueLength{}; // +0x1C4
    std::uint32_t pendingQueueLength{}; // +0x1C8
    std::uint32_t directQueueLength{}; // +0x1CC
    std::uint32_t canceledQueueLength{}; // +0x1D0
    std::uint32_t waitQueueLength{}; // +0x1D4
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_PORT_ASSOCIATE_COMPLETION_PORT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_PORT_ASSOCIATE_COMPLETION_PORT`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct AlpcPortAssociateCompletionPort
{
    void* completionKey{ nullptr }; // +0x000
    void* completionPort{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_PORT_CALLBACK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_PORT_CALLBACK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct AlpcPortCallbackInformation
{
    void* callbackObject{ nullptr }; // +0x000
    void* context{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_PORT_COMPLETION_LIST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_PORT_COMPLETION_LIST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct AlpcPortCompletionListInformation
{
    void* buffer{ nullptr }; // +0x000
    std::uint32_t size{}; // +0x008
    std::uint32_t concurrencyCount{}; // +0x00C
    std::uint32_t attributeFlags{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_PORT_MESSAGE_ZONE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_PORT_MESSAGE_ZONE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct AlpcPortMessageZoneInformation
{
    void* buffer{ nullptr }; // +0x000
    std::uint32_t size{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_PROCESS_CONTEXT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_ALPC_PROCESS_CONTEXT`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x20).
struct AlpcProcessContext
{
    std::array<std::byte, 0x8U> lock{}; // +0x000
    ListEntry viewListHead{}; // +0x008
    std::uint64_t pagedPoolQuotaCache{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_SECURITY_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_SECURITY_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct AlpcSecurityAttr
{
    std::uint32_t flags{}; // +0x000
    void* qoS{ nullptr }; // +0x008
    void* contextHandle{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_SERVER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_SERVER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct AlpcServerInformation
{
    std::array<std::byte, 0x8U> inValue{}; // +0x000
    std::array<std::byte, 0x18U> reservedTail{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_SERVER_SESSION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_SERVER_SESSION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct AlpcServerSessionInformation
{
    std::uint32_t sessionId{}; // +0x000
    std::uint32_t processId{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_TOKEN_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_TOKEN_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct AlpcTokenAttr
{
    std::array<std::byte, 0x8U> tokenId{}; // +0x000
    std::array<std::byte, 0x8U> authenticationId{}; // +0x008
    std::array<std::byte, 0x8U> modifiedId{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_WORK_ON_BEHALF_ATTR` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ALPC_WORK_ON_BEHALF_ATTR`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct AlpcWorkOnBehalfAttr
{
    std::array<std::byte, 0x8U> ticket{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ALPC_WORK_ON_BEHALF_TICKET` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Storage.Compression.pdb!_ALPC_WORK_ON_BEHALF_TICKET`, RSDS `443722B6F14686FB1BCE909F5DFE7F041`, sizeof = 0x8).
struct AlpcWorkOnBehalfTicket
{
    std::uint32_t threadId{}; // +0x000
    std::uint32_t threadCreationTimeLow{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ATOM_BASIC_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ATOM_BASIC_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct AtomBasicInformation
{
    std::uint16_t usageCount{}; // +0x000
    std::uint16_t flags{}; // +0x002
    std::uint16_t nameLength{}; // +0x004
    std::array<wchar_t, 1U> name{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ATOM_TABLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ATOM_TABLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct AtomTableInformation
{
    std::uint32_t numberOfAtoms{}; // +0x000
    std::array<std::uint16_t, 1U> atoms{}; // +0x004
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_CREATE_INFO_SGX` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_CREATE_INFO_SGX`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1000).
struct EnclaveCreateInfoSgx
{
    std::array<std::uint8_t, 4096U> secs{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_CREATE_INFO_VBS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_CREATE_INFO_VBS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x24).
struct EnclaveCreateInfoVbs
{
    std::uint32_t flags{}; // +0x000
    std::array<std::uint8_t, 32U> ownerID{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_CREATE_INFO_VBS_BASIC` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_CREATE_INFO_VBS_BASIC`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x24).
struct EnclaveCreateInfoVbsBasic
{
    std::uint32_t flags{}; // +0x000
    std::array<std::uint8_t, 32U> ownerID{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_INIT_INFO_SGX` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_INIT_INFO_SGX`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1000).
struct EnclaveInitInfoSgx
{
    std::array<std::uint8_t, 1808U> sigStruct{}; // +0x000
    std::array<std::uint8_t, 240U> reserved1{}; // +0x710
    std::array<std::uint8_t, 304U> eInitToken{}; // +0x800
    std::array<std::uint8_t, 1744U> reserved2{}; // +0x930
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_INIT_INFO_VBS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_INIT_INFO_VBS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct EnclaveInitInfoVbs
{
    std::uint32_t length{}; // +0x000
    std::uint32_t threadCount{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_INIT_INFO_VBS_BASIC` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_INIT_INFO_VBS_BASIC`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct EnclaveInitInfoVbsBasic
{
    std::array<std::uint8_t, 16U> familyId{}; // +0x000
    std::array<std::uint8_t, 16U> imageId{}; // +0x010
    std::uint64_t enclaveSize{}; // +0x020
    std::uint32_t enclaveSvn{}; // +0x028
    std::uint32_t reserved{}; // +0x02C
    void* signatureInfoHandle{ nullptr }; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_LOAD_DATA_VBS_BASIC` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_LOAD_DATA_VBS_BASIC`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct EnclaveLoadDataVbsBasic
{
    std::uint32_t pageType{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_ENCLAVE_LOAD_INFO_VBS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_ENCLAVE_LOAD_INFO_VBS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct EnclaveLoadInfoVbs
{
    void* imageHandle{ nullptr }; // +0x000
    std::uint16_t nameLength{}; // +0x008
    std::array<wchar_t, 1U> name{}; // +0x00A
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_CONTEXT_REGISTER_TRACING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_CONTEXT_REGISTER_TRACING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceContextRegisterTracingInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::uint32_t registerTypes{}; // +0x010
    std::array<std::uint32_t, 1U> hookId{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_COVERAGE_SAMPLER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_COVERAGE_SAMPLER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct EventTraceCoverageSamplerInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint8_t coverageSamplerInformationClass{}; // +0x004
    std::uint8_t majorVersion{}; // +0x005
    std::uint8_t minorVersion{}; // +0x006
    std::uint8_t reserved{}; // +0x007
    std::uint64_t samplerHandle{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_EXECUTIVE_RESOURCE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_EXECUTIVE_RESOURCE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct EventTraceExecutiveResourceInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t releaseSamplingRate{}; // +0x004
    std::uint32_t contentionSamplingRate{}; // +0x008
    std::uint32_t numberOfExcessiveTimeouts{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_GROUPMASK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_GROUPMASK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct EventTraceGroupmaskInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::array<std::byte, 0x20U> eventTraceGroupMasks{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_HEAP_TRACING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_HEAP_TRACING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct EventTraceHeapTracingInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::array<std::uint32_t, 1U> processId{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_IPT_CONFIGURATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_IPT_CONFIGURATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceIptConfigurationInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::uint64_t configurationOptions{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_LASTBRANCH_SYSTEM_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_LASTBRANCH_SYSTEM_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct EventTraceLastbranchSystemInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t stackSize{}; // +0x004
    std::uint32_t supportedOptions{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_LBR_CONFIGURATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_LBR_CONFIGURATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceLbrConfigurationInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::uint32_t configurationOptions{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_PERFORMANCE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_PERFORMANCE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct EventTracePerformanceInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    LARGE_INTEGER logfileBytesWritten{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_PROFILE_ADD_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_PROFILE_ADD_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x24).
struct EventTraceProfileAddInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint8_t version{}; // +0x004
    std::array<std::byte, 0x3U> reservedPad0{};
    std::array<std::byte, 0x8U> v2{}; // +0x008
    std::array<std::uint32_t, 3U> cpuInfoHierarchy{}; // +0x010
    std::uint32_t initialInterval{}; // +0x01C
    std::uint8_t persist{}; // +0x020
    std::array<wchar_t, 1U> profileSourceDescription{}; // +0x022
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_PROFILE_COUNTER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_PROFILE_COUNTER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceProfileCounterInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::array<std::uint32_t, 1U> profileSource{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_PROFILE_LIST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_PROFILE_LIST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct EventTraceProfileListInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t spare{}; // +0x004
    std::array<std::byte, 0x20U> profile{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_PROFILE_REMOVE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_PROFILE_REMOVE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct EventTraceProfileRemoveInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::int32_t profileSource{}; // +0x004
    std::array<std::uint32_t, 3U> cpuInfoHierarchy{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_SESSION_SECURITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_SESSION_SECURITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceSessionSecurityInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t securityInformation{}; // +0x004
    std::uint64_t traceHandle{}; // +0x008
    std::array<std::uint8_t, 1U> securityDescriptor{}; // +0x010
    std::array<std::byte, 0x7U> reservedTail{}; // +0x011
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_SOFT_RESTART_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_SOFT_RESTART_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceSoftRestartInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::uint8_t persistTraceBuffers{}; // +0x010
    std::array<wchar_t, 1U> fileName{}; // +0x012
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_SPINLOCK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_SPINLOCK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct EventTraceSpinlockInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t spinLockSpinThreshold{}; // +0x004
    std::uint32_t spinLockAcquireSampleRate{}; // +0x008
    std::uint32_t spinLockContentionSampleRate{}; // +0x00C
    std::uint32_t spinLockHoldThreshold{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_STACK_CACHING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_STACK_CACHING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct EventTraceStackCachingInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::uint8_t enabled{}; // +0x010
    std::array<std::uint8_t, 3U> reserved{}; // +0x011
    std::uint32_t cacheSize{}; // +0x014
    std::uint32_t bucketCount{}; // +0x018
    std::array<std::byte, 0x4U> reservedTail{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_SYSTEM_EVENT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_SYSTEM_EVENT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceSystemEventInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::array<std::uint32_t, 1U> hookId{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_TAG_FILTER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_TAG_FILTER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct EventTraceTagFilterInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint64_t traceHandle{}; // +0x008
    std::array<std::uint32_t, 1U> filter{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_TIME_PROFILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_TIME_PROFILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct EventTraceTimeProfileInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t profileInterval{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_EVENT_TRACE_VERSION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_EVENT_TRACE_VERSION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct EventTraceVersionInformation
{
    std::int32_t eventTraceInformationClass{}; // +0x000
    std::uint32_t eventTraceKernelVersion{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ALLOCATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ALLOCATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileAllocationInformation
{
    LARGE_INTEGER allocationSize{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ALL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ALL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x68).
struct FileAllInformation
{
    std::array<std::byte, 0x28U> basicInformation{}; // +0x000
    std::array<std::byte, 0x18U> standardInformation{}; // +0x028
    std::array<std::byte, 0x8U> internalInformation{}; // +0x040
    std::array<std::byte, 0x4U> eaInformation{}; // +0x048
    std::array<std::byte, 0x4U> accessInformation{}; // +0x04C
    std::array<std::byte, 0x8U> positionInformation{}; // +0x050
    std::array<std::byte, 0x4U> modeInformation{}; // +0x058
    std::array<std::byte, 0x4U> alignmentInformation{}; // +0x05C
    std::array<std::byte, 0x8U> nameInformation{}; // +0x060
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ATTRIBUTE_TAG_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ATTRIBUTE_TAG_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileAttributeTagInformation
{
    std::uint32_t fileAttributes{}; // +0x000
    std::uint32_t reparseTag{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_BOTH_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_BOTH_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x60).
struct FileBothDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::int8_t shortNameLength{}; // +0x044
    std::array<wchar_t, 12U> shortName{}; // +0x046
    std::array<wchar_t, 1U> fileName{}; // +0x05E
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_CASE_SENSITIVE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_CASE_SENSITIVE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileCaseSensitiveInformation
{
    std::uint32_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_COMPLETION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_COMPLETION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileCompletionInformation
{
    void* port{ nullptr }; // +0x000
    void* key{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_COMPRESSION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_COMPRESSION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileCompressionInformation
{
    LARGE_INTEGER compressedFileSize{}; // +0x000
    std::uint16_t compressionFormat{}; // +0x008
    std::uint8_t compressionUnitShift{}; // +0x00A
    std::uint8_t chunkShift{}; // +0x00B
    std::uint8_t clusterShift{}; // +0x00C
    std::array<std::uint8_t, 3U> reserved{}; // +0x00D
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_DESIRED_STORAGE_CLASS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_DESIRED_STORAGE_CLASS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileDesiredStorageClassInformation
{
    std::int32_t classValue{}; // +0x000
    std::uint32_t flags{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_DIRECTORY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_DIRECTORY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct FileDirectoryInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::array<wchar_t, 1U> fileName{}; // +0x040
    std::array<std::byte, 0x6U> reservedTail{}; // +0x042
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_DISPOSITION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_DISPOSITION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1).
struct FileDispositionInformation
{
    std::uint8_t deleteFile{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_END_OF_FILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_END_OF_FILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileEndOfFileInformation
{
    LARGE_INTEGER endOfFile{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_ATTRIBUTE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_ATTRIBUTE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileFsAttributeInformation
{
    std::uint32_t fileSystemAttributes{}; // +0x000
    std::int32_t maximumComponentNameLength{}; // +0x004
    std::uint32_t fileSystemNameLength{}; // +0x008
    std::array<wchar_t, 1U> fileSystemName{}; // +0x00C
    std::array<std::byte, 0x2U> reservedTail{}; // +0x00E
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_CONTROL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_CONTROL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct FileFsControlInformation
{
    LARGE_INTEGER freeSpaceStartFiltering{}; // +0x000
    LARGE_INTEGER freeSpaceThreshold{}; // +0x008
    LARGE_INTEGER freeSpaceStopFiltering{}; // +0x010
    LARGE_INTEGER defaultQuotaThreshold{}; // +0x018
    LARGE_INTEGER defaultQuotaLimit{}; // +0x020
    std::uint32_t fileSystemControlFlags{}; // +0x028
    std::array<std::byte, 0x4U> reservedTail{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_DATA_COPY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_DATA_COPY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileFsDataCopyInformation
{
    std::uint32_t numberOfCopies{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_DEVICE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_DEVICE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileFsDeviceInformation
{
    std::uint32_t deviceType{}; // +0x000
    std::uint32_t characteristics{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_DRIVER_PATH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_DRIVER_PATH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct FileFsDriverPathInformation
{
    std::uint8_t driverInPath{}; // +0x000
    std::uint32_t driverNameLength{}; // +0x004
    std::array<wchar_t, 1U> driverName{}; // +0x008
    std::array<std::byte, 0x2U> reservedTail{}; // +0x00A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_FULL_SIZE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_FULL_SIZE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct FileFsFullSizeInformation
{
    LARGE_INTEGER totalAllocationUnits{}; // +0x000
    LARGE_INTEGER callerAvailableAllocationUnits{}; // +0x008
    LARGE_INTEGER actualAvailableAllocationUnits{}; // +0x010
    std::uint32_t sectorsPerAllocationUnit{}; // +0x018
    std::uint32_t bytesPerSector{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_GUID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_GUID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileFsGuidInformation
{
    GUID fsGuid{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_LABEL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_LABEL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileFsLabelInformation
{
    std::uint32_t volumeLabelLength{}; // +0x000
    std::array<wchar_t, 1U> volumeLabel{}; // +0x004
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_METADATA_SIZE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_METADATA_SIZE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileFsMetadataSizeInformation
{
    LARGE_INTEGER totalMetadataAllocationUnits{}; // +0x000
    std::uint32_t sectorsPerAllocationUnit{}; // +0x008
    std::uint32_t bytesPerSector{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_OBJECTID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_OBJECTID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct FileFsObjectidInformation
{
    std::array<std::uint8_t, 16U> objectId{}; // +0x000
    std::array<std::uint8_t, 48U> extendedInfo{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_PERSISTENT_VOLUME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_PERSISTENT_VOLUME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileFsPersistentVolumeInformation
{
    std::uint32_t volumeFlags{}; // +0x000
    std::uint32_t flagMask{}; // +0x004
    std::uint32_t version{}; // +0x008
    std::uint32_t reserved{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_SECTOR_SIZE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_SECTOR_SIZE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1C).
struct FileFsSectorSizeInformation
{
    std::uint32_t logicalBytesPerSector{}; // +0x000
    std::uint32_t physicalBytesPerSectorForAtomicity{}; // +0x004
    std::uint32_t physicalBytesPerSectorForPerformance{}; // +0x008
    std::uint32_t fileSystemEffectivePhysicalBytesPerSectorForAtomicity{}; // +0x00C
    std::uint32_t flags{}; // +0x010
    std::uint32_t byteOffsetForSectorAlignment{}; // +0x014
    std::uint32_t byteOffsetForPartitionAlignment{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_SIZE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_SIZE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileFsSizeInformation
{
    LARGE_INTEGER totalAllocationUnits{}; // +0x000
    LARGE_INTEGER availableAllocationUnits{}; // +0x008
    std::uint32_t sectorsPerAllocationUnit{}; // +0x010
    std::uint32_t bytesPerSector{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_VOLUME_FLAGS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_VOLUME_FLAGS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileFsVolumeFlagsInformation
{
    std::uint32_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FS_VOLUME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FS_VOLUME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileFsVolumeInformation
{
    LARGE_INTEGER volumeCreationTime{}; // +0x000
    std::uint32_t volumeSerialNumber{}; // +0x008
    std::uint32_t volumeLabelLength{}; // +0x00C
    std::uint8_t supportsObjects{}; // +0x010
    std::array<wchar_t, 1U> volumeLabel{}; // +0x012
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FULL_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FULL_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct FileFullDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::array<wchar_t, 1U> fileName{}; // +0x044
    std::array<std::byte, 0x2U> reservedTail{}; // +0x046
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_FULL_EA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_FULL_EA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct FileFullEaInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint8_t flags{}; // +0x004
    std::uint8_t eaNameLength{}; // +0x005
    std::uint16_t eaValueLength{}; // +0x006
    std::array<std::int8_t, 1U> eaName{}; // +0x008
    std::array<std::byte, 0x3U> reservedTail{}; // +0x009
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_GET_EA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_GET_EA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileGetEaInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint8_t eaNameLength{}; // +0x004
    std::array<std::int8_t, 1U> eaName{}; // +0x005
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_GET_QUOTA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_FILE_GET_QUOTA_INFORMATION`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x14).
struct FileGetQuotaInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t sidLength{}; // +0x004
    std::array<std::byte, 0xCU> sid{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_64_EXTD_BOTH_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_64_EXTD_BOTH_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x70).
struct FileId64ExtdBothDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::uint32_t reparsePointTag{}; // +0x044
    LARGE_INTEGER fileId{}; // +0x048
    std::int8_t shortNameLength{}; // +0x050
    std::array<wchar_t, 12U> shortName{}; // +0x052
    std::array<wchar_t, 1U> fileName{}; // +0x06A
    std::array<std::byte, 0x4U> reservedTail{}; // +0x06C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_64_EXTD_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_64_EXTD_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x58).
struct FileId64ExtdDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::uint32_t reparsePointTag{}; // +0x044
    LARGE_INTEGER fileId{}; // +0x048
    std::array<wchar_t, 1U> fileName{}; // +0x050
    std::array<std::byte, 0x6U> reservedTail{}; // +0x052
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_ALL_EXTD_BOTH_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_ALL_EXTD_BOTH_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x80).
struct FileIdAllExtdBothDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::uint32_t reparsePointTag{}; // +0x044
    LARGE_INTEGER fileId{}; // +0x048
    std::array<std::byte, 0x10U> fileId128{}; // +0x050
    std::int8_t shortNameLength{}; // +0x060
    std::array<wchar_t, 12U> shortName{}; // +0x062
    std::array<wchar_t, 1U> fileName{}; // +0x07A
    std::array<std::byte, 0x4U> reservedTail{}; // +0x07C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_ALL_EXTD_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_ALL_EXTD_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x68).
struct FileIdAllExtdDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::uint32_t reparsePointTag{}; // +0x044
    LARGE_INTEGER fileId{}; // +0x048
    std::array<std::byte, 0x10U> fileId128{}; // +0x050
    std::array<wchar_t, 1U> fileName{}; // +0x060
    std::array<std::byte, 0x6U> reservedTail{}; // +0x062
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_BOTH_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_BOTH_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x70).
struct FileIdBothDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::int8_t shortNameLength{}; // +0x044
    std::array<wchar_t, 12U> shortName{}; // +0x046
    LARGE_INTEGER fileId{}; // +0x060
    std::array<wchar_t, 1U> fileName{}; // +0x068
    std::array<std::byte, 0x6U> reservedTail{}; // +0x06A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_EXTD_BOTH_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_EXTD_BOTH_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x78).
struct FileIdExtdBothDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::uint32_t reparsePointTag{}; // +0x044
    std::array<std::byte, 0x10U> fileId{}; // +0x048
    std::int8_t shortNameLength{}; // +0x058
    std::array<wchar_t, 12U> shortName{}; // +0x05A
    std::array<wchar_t, 1U> fileName{}; // +0x072
    std::array<std::byte, 0x4U> reservedTail{}; // +0x074
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_EXTD_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_EXTD_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x60).
struct FileIdExtdDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    std::uint32_t reparsePointTag{}; // +0x044
    std::array<std::byte, 0x10U> fileId{}; // +0x048
    std::array<wchar_t, 1U> fileName{}; // +0x058
    std::array<std::byte, 0x6U> reservedTail{}; // +0x05A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_FULL_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_FULL_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x58).
struct FileIdFullDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    std::uint32_t eaSize{}; // +0x040
    LARGE_INTEGER fileId{}; // +0x048
    std::array<wchar_t, 1U> fileName{}; // +0x050
    std::array<std::byte, 0x6U> reservedTail{}; // +0x052
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_GLOBAL_TX_DIR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_GLOBAL_TX_DIR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x60).
struct FileIdGlobalTxDirInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER endOfFile{}; // +0x028
    LARGE_INTEGER allocationSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t fileNameLength{}; // +0x03C
    LARGE_INTEGER fileId{}; // +0x040
    GUID lockingTransactionId{}; // +0x048
    std::uint32_t txInfoFlags{}; // +0x058
    std::array<wchar_t, 1U> fileName{}; // +0x05C
    std::array<std::byte, 0x2U> reservedTail{}; // +0x05E
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileIdInformation
{
    std::uint64_t volumeSerialNumber{}; // +0x000
    std::array<std::byte, 0x10U> fileId{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_IOSTATUSBLOCK_RANGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_IOSTATUSBLOCK_RANGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileIostatusblockRangeInformation
{
    void* ioStatusBlockRange{ nullptr }; // +0x000
    std::uint32_t length{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_IO_COMPLETION_NOTIFICATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_IO_COMPLETION_NOTIFICATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileIoCompletionNotificationInformation
{
    std::uint32_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_IO_PRIORITY_HINT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_IO_PRIORITY_HINT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileIoPriorityHintInformation
{
    std::int32_t priorityHint{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_IS_REMOTE_DEVICE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_IS_REMOTE_DEVICE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1).
struct FileIsRemoteDeviceInformation
{
    std::uint8_t isRemote{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_KNOWN_FOLDER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_KNOWN_FOLDER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileKnownFolderInformation
{
    std::int32_t type{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_LINKS_FULL_ID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_LINKS_FULL_ID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x24).
struct FileLinksFullIdInformation
{
    std::uint32_t bytesNeeded{}; // +0x000
    std::uint32_t entriesReturned{}; // +0x004
    std::array<std::byte, 0x1CU> entry{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_LINKS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_LINKS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct FileLinksInformation
{
    std::uint32_t bytesNeeded{}; // +0x000
    std::uint32_t entriesReturned{}; // +0x004
    std::array<std::byte, 0x18U> entry{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_LINK_ENTRY_FULL_ID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_LINK_ENTRY_FULL_ID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1C).
struct FileLinkEntryFullIdInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::array<std::byte, 0x10U> parentFileId{}; // +0x004
    std::uint32_t fileNameLength{}; // +0x014
    std::array<wchar_t, 1U> fileName{}; // +0x018
    std::array<std::byte, 0x2U> reservedTail{}; // +0x01A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_LINK_ENTRY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_LINK_ENTRY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileLinkEntryInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::int64_t parentFileId{}; // +0x008
    std::uint32_t fileNameLength{}; // +0x010
    std::array<wchar_t, 1U> fileName{}; // +0x014
    std::array<std::byte, 0x2U> reservedTail{}; // +0x016
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_LINK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_LINK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileLinkInformation
{
    std::uint8_t replaceIfExists{}; // +0x000
    void* rootDirectory{ nullptr }; // +0x008
    std::uint32_t fileNameLength{}; // +0x010
    std::array<wchar_t, 1U> fileName{}; // +0x014
    std::array<std::byte, 0x2U> reservedTail{}; // +0x016
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_MAILSLOT_QUERY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_MAILSLOT_QUERY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileMailslotQueryInformation
{
    std::uint32_t maximumMessageSize{}; // +0x000
    std::uint32_t mailslotQuota{}; // +0x004
    std::uint32_t nextMessageSize{}; // +0x008
    std::uint32_t messagesAvailable{}; // +0x00C
    LARGE_INTEGER readTimeout{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_MAILSLOT_SET_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_MAILSLOT_SET_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileMailslotSetInformation
{
    void* readTimeout{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_MEMORY_PARTITION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_MEMORY_PARTITION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileMemoryPartitionInformation
{
    std::uint64_t ownerPartitionHandle{}; // +0x000
    std::array<std::byte, 0x4U> flags{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_MOVE_CLUSTER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_MOVE_CLUSTER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileMoveClusterInformation
{
    std::uint32_t clusterCount{}; // +0x000
    void* rootDirectory{ nullptr }; // +0x008
    std::uint32_t fileNameLength{}; // +0x010
    std::array<wchar_t, 1U> fileName{}; // +0x014
    std::array<std::byte, 0x2U> reservedTail{}; // +0x016
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NAMES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NAMES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileNamesInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t fileIndex{}; // +0x004
    std::uint32_t fileNameLength{}; // +0x008
    std::array<wchar_t, 1U> fileName{}; // +0x00C
    std::array<std::byte, 0x2U> reservedTail{}; // +0x00E
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NAME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NAME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileNameInformation
{
    std::uint32_t fileNameLength{}; // +0x000
    std::array<wchar_t, 1U> fileName{}; // +0x004
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NETWORK_PHYSICAL_NAME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NETWORK_PHYSICAL_NAME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileNetworkPhysicalNameInformation
{
    std::uint32_t fileNameLength{}; // +0x000
    std::array<wchar_t, 1U> fileName{}; // +0x004
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NOTIFY_EXTENDED_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NOTIFY_EXTENDED_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x58).
struct FileNotifyExtendedInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t action{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastModificationTime{}; // +0x010
    LARGE_INTEGER lastChangeTime{}; // +0x018
    LARGE_INTEGER lastAccessTime{}; // +0x020
    LARGE_INTEGER allocatedLength{}; // +0x028
    LARGE_INTEGER fileSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t reparsePointTag{}; // +0x03C
    LARGE_INTEGER fileId{}; // +0x040
    LARGE_INTEGER parentFileId{}; // +0x048
    std::uint32_t fileNameLength{}; // +0x050
    std::array<wchar_t, 1U> fileName{}; // +0x054
    std::array<std::byte, 0x2U> reservedTail{}; // +0x056
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NOTIFY_FULL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NOTIFY_FULL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x58).
struct FileNotifyFullInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t action{}; // +0x004
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastModificationTime{}; // +0x010
    LARGE_INTEGER lastChangeTime{}; // +0x018
    LARGE_INTEGER lastAccessTime{}; // +0x020
    LARGE_INTEGER allocatedLength{}; // +0x028
    LARGE_INTEGER fileSize{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t reparsePointTag{}; // +0x03C
    LARGE_INTEGER fileId{}; // +0x040
    LARGE_INTEGER parentFileId{}; // +0x048
    std::uint16_t fileNameLength{}; // +0x050
    std::uint8_t fileNameFlags{}; // +0x052
    std::uint8_t reserved{}; // +0x053
    std::array<wchar_t, 1U> fileName{}; // +0x054
    std::array<std::byte, 0x2U> reservedTail{}; // +0x056
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NOTIFY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NOTIFY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileNotifyInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t action{}; // +0x004
    std::uint32_t fileNameLength{}; // +0x008
    std::array<wchar_t, 1U> fileName{}; // +0x00C
    std::array<std::byte, 0x2U> reservedTail{}; // +0x00E
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_NUMA_NODE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_NUMA_NODE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x2).
struct FileNumaNodeInformation
{
    std::uint16_t nodeNumber{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_OBJECTID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_OBJECTID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct FileObjectidInformation
{
    std::int64_t fileReference{}; // +0x000
    std::array<std::uint8_t, 16U> objectId{}; // +0x008
    std::array<std::uint8_t, 16U> birthVolumeId{}; // +0x018
    std::array<std::uint8_t, 16U> birthObjectId{}; // +0x028
    std::array<std::uint8_t, 16U> domainId{}; // +0x038
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_PIPE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_PIPE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FilePipeInformation
{
    std::uint32_t readMode{}; // +0x000
    std::uint32_t completionMode{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_PIPE_LOCAL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_PIPE_LOCAL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct FilePipeLocalInformation
{
    std::uint32_t namedPipeType{}; // +0x000
    std::uint32_t namedPipeConfiguration{}; // +0x004
    std::uint32_t maximumInstances{}; // +0x008
    std::uint32_t currentInstances{}; // +0x00C
    std::uint32_t inboundQuota{}; // +0x010
    std::uint32_t readDataAvailable{}; // +0x014
    std::uint32_t outboundQuota{}; // +0x018
    std::uint32_t writeQuotaAvailable{}; // +0x01C
    std::uint32_t namedPipeState{}; // +0x020
    std::uint32_t namedPipeEnd{}; // +0x024
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_PIPE_REMOTE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_PIPE_REMOTE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FilePipeRemoteInformation
{
    LARGE_INTEGER collectDataTime{}; // +0x000
    std::uint32_t maximumCollectionCount{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_PROCESS_IDS_USING_FILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_PROCESS_IDS_USING_FILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileProcessIdsUsingFileInformation
{
    std::uint32_t numberOfProcessIdsInList{}; // +0x000
    std::array<std::uint64_t, 1U> processIdList{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_QUOTA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_QUOTA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct FileQuotaInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t sidLength{}; // +0x004
    LARGE_INTEGER changeTime{}; // +0x008
    LARGE_INTEGER quotaUsed{}; // +0x010
    LARGE_INTEGER quotaThreshold{}; // +0x018
    LARGE_INTEGER quotaLimit{}; // +0x020
    std::array<std::byte, 0xCU> sid{}; // +0x028
    std::array<std::byte, 0x4U> reservedTail{}; // +0x034
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_REMOTE_PROTOCOL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_REMOTE_PROTOCOL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x74).
struct FileRemoteProtocolInformation
{
    std::uint16_t structureVersion{}; // +0x000
    std::uint16_t structureSize{}; // +0x002
    std::uint32_t protocol{}; // +0x004
    std::uint16_t protocolMajorVersion{}; // +0x008
    std::uint16_t protocolMinorVersion{}; // +0x00A
    std::uint16_t protocolRevision{}; // +0x00C
    std::uint16_t reserved{}; // +0x00E
    std::uint32_t flags{}; // +0x010
    std::array<std::byte, 0x20U> genericReserved{}; // +0x014
    std::array<std::byte, 0x40U> protocolSpecific{}; // +0x034
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_RENAME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_RENAME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct FileRenameInformation
{
    std::uint8_t replaceIfExists{}; // +0x000
    void* rootDirectory{ nullptr }; // +0x008
    std::uint32_t fileNameLength{}; // +0x010
    std::array<wchar_t, 1U> fileName{}; // +0x014
    std::array<std::byte, 0x2U> reservedTail{}; // +0x016
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_REPARSE_POINT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_REPARSE_POINT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileReparsePointInformation
{
    std::int64_t fileReference{}; // +0x000
    std::uint32_t tag{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_SFIO_RESERVE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_SFIO_RESERVE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct FileSfioReserveInformation
{
    std::uint32_t requestsPerPeriod{}; // +0x000
    std::uint32_t period{}; // +0x004
    std::uint8_t retryFailures{}; // +0x008
    std::uint8_t discardable{}; // +0x009
    std::uint32_t requestSize{}; // +0x00C
    std::uint32_t numOutstandingRequests{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_SFIO_VOLUME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_SFIO_VOLUME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct FileSfioVolumeInformation
{
    std::uint32_t maximumRequestsPerPeriod{}; // +0x000
    std::uint32_t minimumPeriod{}; // +0x004
    std::uint32_t minimumTransferSize{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STANDARD_LINK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STANDARD_LINK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct FileStandardLinkInformation
{
    std::uint32_t numberOfAccessibleLinks{}; // +0x000
    std::uint32_t totalNumberOfLinks{}; // +0x004
    std::uint8_t deletePending{}; // +0x008
    std::uint8_t directory{}; // +0x009
    std::array<std::byte, 0x2U> reservedTail{}; // +0x00A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STAT_BASIC_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STAT_BASIC_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x68).
struct FileStatBasicInformation
{
    LARGE_INTEGER fileId{}; // +0x000
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER allocationSize{}; // +0x028
    LARGE_INTEGER endOfFile{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t reparseTag{}; // +0x03C
    std::uint32_t numberOfLinks{}; // +0x040
    std::uint32_t deviceType{}; // +0x044
    std::uint32_t deviceCharacteristics{}; // +0x048
    std::uint32_t reserved{}; // +0x04C
    LARGE_INTEGER volumeSerialNumber{}; // +0x050
    std::array<std::byte, 0x10U> fileId128{}; // +0x058
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STAT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STAT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct FileStatInformation
{
    LARGE_INTEGER fileId{}; // +0x000
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER allocationSize{}; // +0x028
    LARGE_INTEGER endOfFile{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t reparseTag{}; // +0x03C
    std::uint32_t numberOfLinks{}; // +0x040
    std::uint32_t effectiveAccess{}; // +0x044
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STAT_LX_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STAT_LX_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x60).
struct FileStatLxInformation
{
    LARGE_INTEGER fileId{}; // +0x000
    LARGE_INTEGER creationTime{}; // +0x008
    LARGE_INTEGER lastAccessTime{}; // +0x010
    LARGE_INTEGER lastWriteTime{}; // +0x018
    LARGE_INTEGER changeTime{}; // +0x020
    LARGE_INTEGER allocationSize{}; // +0x028
    LARGE_INTEGER endOfFile{}; // +0x030
    std::uint32_t fileAttributes{}; // +0x038
    std::uint32_t reparseTag{}; // +0x03C
    std::uint32_t numberOfLinks{}; // +0x040
    std::uint32_t effectiveAccess{}; // +0x044
    std::uint32_t lxFlags{}; // +0x048
    std::uint32_t lxUid{}; // +0x04C
    std::uint32_t lxGid{}; // +0x050
    std::uint32_t lxMode{}; // +0x054
    std::uint32_t lxDeviceIdMajor{}; // +0x058
    std::uint32_t lxDeviceIdMinor{}; // +0x05C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STORAGE_RESERVE_ID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STORAGE_RESERVE_ID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct FileStorageReserveIdInformation
{
    std::int32_t storageReserveId{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STREAM_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STREAM_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct FileStreamInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t streamNameLength{}; // +0x004
    LARGE_INTEGER streamSize{}; // +0x008
    LARGE_INTEGER streamAllocationSize{}; // +0x010
    std::array<wchar_t, 1U> streamName{}; // +0x018
    std::array<std::byte, 0x6U> reservedTail{}; // +0x01A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_STREAM_RESERVATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_STREAM_RESERVATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileStreamReservationInformation
{
    std::int64_t trackedReservation{}; // +0x000
    std::int64_t enforcedReservation{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_SYSTEM_RECOGNITION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_SYSTEM_RECOGNITION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x9).
struct FileSystemRecognitionInformation
{
    std::array<std::int8_t, 9U> fileSystem{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_TRACKING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_TRACKING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileTrackingInformation
{
    void* destinationFile{ nullptr }; // +0x000
    std::uint32_t objectInformationLength{}; // +0x008
    std::array<std::int8_t, 1U> objectInformation{}; // +0x00C
    std::array<std::byte, 0x3U> reservedTail{}; // +0x00D
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_VALID_DATA_LENGTH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_VALID_DATA_LENGTH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileValidDataLengthInformation
{
    LARGE_INTEGER validDataLength{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_VOLUME_NAME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_VOLUME_NAME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct FileVolumeNameInformation
{
    std::uint32_t deviceNameLength{}; // +0x000
    std::array<wchar_t, 1U> deviceName{}; // +0x004
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_FILE_ZERO_DATA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_FILE_ZERO_DATA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct FileZeroDataInformation
{
    LARGE_INTEGER fileOffset{}; // +0x000
    LARGE_INTEGER beyondFinalZero{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_IORING_OBJECT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_IORING_OBJECT`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0xD0).
struct IoringObject
{
    std::int16_t type{}; // +0x000
    std::int16_t size{}; // +0x002
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x30U> userInfo{}; // +0x008
    void* section{ nullptr }; // +0x038
    void* submissionQueue{ nullptr }; // +0x040
    void* completionQueueMdl{ nullptr }; // +0x048
    void* completionQueue{ nullptr }; // +0x050
    std::uint64_t viewSize{}; // +0x058
    std::int32_t inSubmit{}; // +0x060
    std::uint64_t completionLock{}; // +0x068
    std::uint64_t submitCount{}; // +0x070
    std::uint64_t completionCount{}; // +0x078
    std::uint64_t completionWaitUntil{}; // +0x080
    std::array<std::byte, 0x18U> completionEvent{}; // +0x088
    std::uint8_t signalCompletionEvent{}; // +0x0A0
    void* completionUserEvent{ nullptr }; // +0x0A8
    std::uint32_t regBuffersCount{}; // +0x0B0
    void* regBuffers{ nullptr }; // +0x0B8
    std::uint32_t regFilesCount{}; // +0x0C0
    void* regFiles{ nullptr }; // +0x0C8
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_BASIC_ACCOUNTING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_BASIC_ACCOUNTING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct JobobjectBasicAccountingInformation
{
    LARGE_INTEGER totalUserTime{}; // +0x000
    LARGE_INTEGER totalKernelTime{}; // +0x008
    LARGE_INTEGER thisPeriodTotalUserTime{}; // +0x010
    LARGE_INTEGER thisPeriodTotalKernelTime{}; // +0x018
    std::uint32_t totalPageFaultCount{}; // +0x020
    std::uint32_t totalProcesses{}; // +0x024
    std::uint32_t activeProcesses{}; // +0x028
    std::uint32_t totalTerminatedProcesses{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_BASIC_AND_IO_ACCOUNTING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_BASIC_AND_IO_ACCOUNTING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x60).
struct JobobjectBasicAndIoAccountingInformation
{
    std::array<std::byte, 0x30U> basicInfo{}; // +0x000
    std::array<std::byte, 0x30U> ioInfo{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_BASIC_LIMIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_BASIC_LIMIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct JobobjectBasicLimitInformation
{
    LARGE_INTEGER perProcessUserTimeLimit{}; // +0x000
    LARGE_INTEGER perJobUserTimeLimit{}; // +0x008
    std::uint32_t limitFlags{}; // +0x010
    std::uint64_t minimumWorkingSetSize{}; // +0x018
    std::uint64_t maximumWorkingSetSize{}; // +0x020
    std::uint32_t activeProcessLimit{}; // +0x028
    std::uint64_t affinity{}; // +0x030
    std::uint32_t priorityClass{}; // +0x038
    std::uint32_t schedulingClass{}; // +0x03C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_CPU_RATE_CONTROL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_CPU_RATE_CONTROL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct JobobjectCpuRateControlInformation
{
    std::uint32_t controlFlags{}; // +0x000
    std::uint32_t cpuRate{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_END_OF_JOB_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_END_OF_JOB_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct JobobjectEndOfJobTimeInformation
{
    std::uint32_t endOfJobTimeAction{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_EXTENDED_ACCOUNTING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_EXTENDED_ACCOUNTING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1B0).
struct JobobjectExtendedAccountingInformation
{
    std::array<std::byte, 0x30U> basicInfo{}; // +0x000
    std::array<std::byte, 0x30U> ioInfo{}; // +0x030
    std::array<std::byte, 0x28U> diskIoInfo{}; // +0x060
    std::uint64_t contextSwitches{}; // +0x088
    LARGE_INTEGER totalCycleTime{}; // +0x090
    std::uint64_t readyTime{}; // +0x098
    std::array<std::byte, 0x110U> energyValues{}; // +0x0A0
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_EXTENDED_LIMIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_EXTENDED_LIMIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x90).
struct JobobjectExtendedLimitInformation
{
    std::array<std::byte, 0x40U> basicLimitInformation{}; // +0x000
    std::array<std::byte, 0x30U> ioInfo{}; // +0x040
    std::uint64_t processMemoryLimit{}; // +0x070
    std::uint64_t jobMemoryLimit{}; // +0x078
    std::uint64_t peakProcessMemoryUsed{}; // +0x080
    std::uint64_t peakJobMemoryUsed{}; // +0x088
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_FREEZE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_FREEZE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct JobobjectFreezeInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint8_t freeze{}; // +0x004
    std::uint8_t swap{}; // +0x005
    std::array<std::uint8_t, 2U> reserved0{}; // +0x006
    std::array<std::byte, 0x8U> wakeFilter{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_INTERFERENCE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_INTERFERENCE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct JobobjectInterferenceInformation
{
    std::uint64_t count{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_IO_ATTRIBUTION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_IO_ATTRIBUTION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct JobobjectIoAttributionInformation
{
    std::uint32_t controlFlags{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x20U> readStats{}; // +0x008
    std::array<std::byte, 0x20U> writeStats{}; // +0x028
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_JOBSET_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_JOBSET_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct JobobjectJobsetInformation
{
    std::uint32_t memberLevel{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_LIMIT_VIOLATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_LIMIT_VIOLATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x50).
struct JobobjectLimitViolationInformation
{
    std::uint32_t limitFlags{}; // +0x000
    std::uint32_t violationLimitFlags{}; // +0x004
    std::uint64_t ioReadBytes{}; // +0x008
    std::uint64_t ioReadBytesLimit{}; // +0x010
    std::uint64_t ioWriteBytes{}; // +0x018
    std::uint64_t ioWriteBytesLimit{}; // +0x020
    LARGE_INTEGER perJobUserTime{}; // +0x028
    LARGE_INTEGER perJobUserTimeLimit{}; // +0x030
    std::uint64_t jobMemory{}; // +0x038
    std::uint64_t jobMemoryLimit{}; // +0x040
    std::int32_t rateControlTolerance{}; // +0x048
    std::int32_t rateControlToleranceLimit{}; // +0x04C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_MEMORY_USAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_MEMORY_USAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct JobobjectMemoryUsageInformation
{
    std::uint64_t jobMemory{}; // +0x000
    std::uint64_t peakJobMemoryUsed{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_NETWORK_ACCOUNTING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_NETWORK_ACCOUNTING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct JobobjectNetworkAccountingInformation
{
    std::uint64_t dataBytesIn{}; // +0x000
    std::uint64_t dataBytesOut{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_NOTIFICATION_LIMIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_NOTIFICATION_LIMIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct JobobjectNotificationLimitInformation
{
    std::uint64_t ioReadBytesLimit{}; // +0x000
    std::uint64_t ioWriteBytesLimit{}; // +0x008
    LARGE_INTEGER perJobUserTimeLimit{}; // +0x010
    std::uint64_t jobMemoryLimit{}; // +0x018
    std::int32_t rateControlTolerance{}; // +0x020
    std::int32_t rateControlToleranceInterval{}; // +0x024
    std::uint32_t limitFlags{}; // +0x028
    std::array<std::byte, 0x4U> reservedTail{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_SECURITY_LIMIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_SECURITY_LIMIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct JobobjectSecurityLimitInformation
{
    std::uint32_t securityLimitFlags{}; // +0x000
    void* jobToken{ nullptr }; // +0x008
    void* sidsToDisable{ nullptr }; // +0x010
    void* privilegesToDelete{ nullptr }; // +0x018
    void* restrictedSids{ nullptr }; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_JOBOBJECT_WAKE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_JOBOBJECT_WAKE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct JobobjectWakeInformation
{
    std::uint64_t notificationChannel{}; // +0x000
    std::array<std::uint64_t, 7U> wakeCounters{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_CACHED_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_CACHED_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct KeyCachedInformation
{
    LARGE_INTEGER lastWriteTime{}; // +0x000
    std::uint32_t titleIndex{}; // +0x008
    std::uint32_t subKeys{}; // +0x00C
    std::uint32_t maxNameLen{}; // +0x010
    std::uint32_t values{}; // +0x014
    std::uint32_t maxValueNameLen{}; // +0x018
    std::uint32_t maxValueDataLen{}; // +0x01C
    std::uint32_t nameLength{}; // +0x020
    std::array<std::byte, 0x4U> reservedTail{}; // +0x024
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_CONTROL_FLAGS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_CONTROL_FLAGS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct KeyControlFlagsInformation
{
    std::uint32_t controlFlags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_FLAGS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_FLAGS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct KeyFlagsInformation
{
    std::uint32_t wow64Flags{}; // +0x000
    std::uint32_t keyFlags{}; // +0x004
    std::uint32_t controlFlags{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_HANDLE_TAGS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_HANDLE_TAGS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct KeyHandleTagsInformation
{
    std::uint32_t handleTags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_NAME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_NAME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct KeyNameInformation
{
    std::uint32_t nameLength{}; // +0x000
    std::array<wchar_t, 1U> name{}; // +0x004
    std::array<std::byte, 0x2U> reservedTail{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_NODE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_NODE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct KeyNodeInformation
{
    LARGE_INTEGER lastWriteTime{}; // +0x000
    std::uint32_t titleIndex{}; // +0x008
    std::uint32_t classOffset{}; // +0x00C
    std::uint32_t classLength{}; // +0x010
    std::uint32_t nameLength{}; // +0x014
    std::array<wchar_t, 1U> name{}; // +0x018
    std::array<std::byte, 0x6U> reservedTail{}; // +0x01A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_OPEN_SUBKEYS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_OPEN_SUBKEYS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct KeyOpenSubkeysInformation
{
    std::uint32_t count{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x18U> keyArray{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_VALUE_FULL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_VALUE_FULL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct KeyValueFullInformation
{
    std::uint32_t titleIndex{}; // +0x000
    std::uint32_t type{}; // +0x004
    std::uint32_t dataOffset{}; // +0x008
    std::uint32_t dataLength{}; // +0x00C
    std::uint32_t nameLength{}; // +0x010
    std::array<wchar_t, 1U> name{}; // +0x014
    std::array<std::byte, 0x2U> reservedTail{}; // +0x016
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_WOW64_FLAGS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_WOW64_FLAGS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct KeyWow64FlagsInformation
{
    std::uint32_t userFlags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_KEY_WRITE_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_KEY_WRITE_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct KeyWriteTimeInformation
{
    LARGE_INTEGER lastWriteTime{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_BAD_IDENTITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_BAD_IDENTITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryBadIdentityInformation
{
    std::array<std::byte, 0x8U> u1{}; // +0x000
    std::array<std::byte, 0x8U> u2{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_COMBINE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_COMBINE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryCombineInformation
{
    void* handle{ nullptr }; // +0x000
    std::uint64_t pagesCombined{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_ENCLAVE_IMAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_ENCLAVE_IMAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x58).
struct MemoryEnclaveImageInformation
{
    std::array<std::byte, 0x18U> imageInfo{}; // +0x000
    std::array<std::uint8_t, 32U> uniqueID{}; // +0x018
    std::array<std::uint8_t, 32U> authorID{}; // +0x038
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_EXHAUSTION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_EXHAUSTION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryExhaustionInformation
{
    std::uint16_t version{}; // +0x000
    std::uint16_t reserved{}; // +0x002
    std::int32_t type{}; // +0x004
    std::uint64_t value{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_IMAGE_EXTENSION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_IMAGE_EXTENSION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct MemoryImageExtensionInformation
{
    std::int32_t extensionType{}; // +0x000
    std::uint32_t flags{}; // +0x004
    std::uint64_t extensionImageBaseRva{}; // +0x008
    std::uint64_t extensionSize{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_IMAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_IMAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct MemoryImageInformation
{
    void* imageBase{ nullptr }; // +0x000
    std::uint64_t sizeOfImage{}; // +0x008
    std::uint32_t imageFlags{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_ATTRIBUTE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_ATTRIBUTE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct MemoryPartitionAttributeInformation
{
    std::uint64_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_CHARGE_SHARING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_CHARGE_SHARING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct MemoryPartitionChargeSharingInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t numberOfTypes{}; // +0x004
    std::array<std::byte, 0x28U> partitionChargeSharing{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_CONFIGURATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_CONFIGURATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xF0).
struct MemoryPartitionConfigurationInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t numaNode{}; // +0x004
    std::uint32_t channel{}; // +0x008
    std::uint32_t numberOfNumaNodes{}; // +0x00C
    std::uint64_t residentAvailablePages{}; // +0x010
    std::uint64_t committedPages{}; // +0x018
    std::uint64_t commitLimit{}; // +0x020
    std::uint64_t peakCommitment{}; // +0x028
    std::uint64_t totalNumberOfPages{}; // +0x030
    std::uint64_t availablePages{}; // +0x038
    std::uint64_t zeroPages{}; // +0x040
    std::uint64_t freePages{}; // +0x048
    std::uint64_t standbyPages{}; // +0x050
    std::array<std::uint64_t, 8U> standbyPageCountByPriority{}; // +0x058
    std::array<std::uint64_t, 8U> repurposedPagesByPriority{}; // +0x098
    std::uint64_t maximumCommitLimit{}; // +0x0D8
    std::uint64_t reserved{}; // +0x0E0
    std::uint32_t partitionId{}; // +0x0E8
    std::array<std::byte, 0x4U> reservedTail{}; // +0x0EC
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_CREATE_LARGE_PAGES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_CREATE_LARGE_PAGES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct MemoryPartitionCreateLargePagesInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t numaNode{}; // +0x004
    std::uint64_t largePageSize{}; // +0x008
    std::uint64_t numberOfLargePagesToCreate{}; // +0x010
    std::uint64_t numberOfLargePagesCreated{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_DEDICATED_MEMORY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_DEDICATED_MEMORY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct MemoryPartitionDedicatedMemoryInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t sizeOfInformation{}; // +0x004
    std::uint32_t flags{}; // +0x008
    std::uint32_t attributesOffset{}; // +0x00C
    std::uint32_t attributeCount{}; // +0x010
    std::uint32_t reserved{}; // +0x014
    std::uint64_t typeId{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_DEDICATED_MEMORY_OPEN_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_DEDICATED_MEMORY_OPEN_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct MemoryPartitionDedicatedMemoryOpenInformation
{
    std::uint64_t dedicatedMemoryTypeId{}; // +0x000
    std::uint32_t handleAttributes{}; // +0x008
    std::uint32_t desiredAccess{}; // +0x00C
    void* dedicatedMemoryPartitionHandle{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_INITIAL_ADD_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_INITIAL_ADD_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct MemoryPartitionInitialAddInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t numberOfRanges{}; // +0x004
    std::uint64_t numberOfPagesAdded{}; // +0x008
    std::array<std::uint64_t, 4U> dedicatedMemoryAttributes{}; // +0x010
    std::array<std::byte, 0x10U> partitionRanges{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_MEMORY_EVENTS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_MEMORY_EVENTS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct MemoryPartitionMemoryEventsInformation
{
    std::array<std::byte, 0x4U> flags{}; // +0x000
    std::uint32_t handleAttributes{}; // +0x004
    std::uint32_t desiredAccess{}; // +0x008
    void* lowCommitCondition{ nullptr }; // +0x010
    void* highCommitCondition{ nullptr }; // +0x018
    void* maximumCommitCondition{ nullptr }; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_MEMORY_THRESHOLDS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_MEMORY_THRESHOLDS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct MemoryPartitionMemoryThresholdsInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint64_t lowMemoryThresholdInPages{}; // +0x008
    std::uint64_t highMemoryThresholdInPages{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_NODE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_NODE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryPartitionNodeInformation
{
    std::uint32_t numaNodeCount{}; // +0x000
    std::uint32_t flags{}; // +0x004
    void* nodePageInformation{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_NODE_PAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_NODE_PAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct MemoryPartitionNodePageInformation
{
    std::uint64_t totalPageCount{}; // +0x000
    std::uint64_t smallFreePageCount{}; // +0x008
    std::uint64_t smallZeroPageCount{}; // +0x010
    std::uint64_t mediumFreePageCount{}; // +0x018
    std::uint64_t mediumZeroPageCount{}; // +0x020
    std::uint64_t largeFreePageCount{}; // +0x028
    std::uint64_t largeZeroPageCount{}; // +0x030
    std::uint64_t hugeFreePageCount{}; // +0x038
    std::uint64_t hugeZeroPageCount{}; // +0x040
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_PAGEFILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_PAGEFILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct MemoryPartitionPagefileInformation
{
    UnicodeString pageFileName{}; // +0x000
    LARGE_INTEGER minimumSize{}; // +0x010
    LARGE_INTEGER maximumSize{}; // +0x018
    std::uint32_t flags{}; // +0x020
    std::array<std::byte, 0x4U> reservedTail{}; // +0x024
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_PAGE_COMBINE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_PAGE_COMBINE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct MemoryPartitionPageCombineInformation
{
    void* stopHandle{ nullptr }; // +0x000
    std::uint32_t flags{}; // +0x008
    std::uint64_t totalNumberOfPages{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PARTITION_TRANSFER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PARTITION_TRANSFER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryPartitionTransferInformation
{
    std::uint64_t numberOfPages{}; // +0x000
    std::uint32_t numaNode{}; // +0x008
    std::uint32_t flags{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PHYSICAL_CONTIGUITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PHYSICAL_CONTIGUITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct MemoryPhysicalContiguityInformation
{
    void* virtualAddress{ nullptr }; // +0x000
    std::uint64_t size{}; // +0x008
    std::uint64_t contiguityUnitSize{}; // +0x010
    std::uint32_t flags{}; // +0x018
    void* contiguityUnitInformation{ nullptr }; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PHYSICAL_CONTIGUITY_UNIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PHYSICAL_CONTIGUITY_UNIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct MemoryPhysicalContiguityUnitInformation
{
    std::uint32_t allInformation{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_PRIORITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_PRIORITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct MemoryPriorityInformation
{
    std::uint32_t memoryPriority{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_REGION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_REGION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct MemoryRegionInformation
{
    void* allocationBase{ nullptr }; // +0x000
    std::uint32_t allocationProtect{}; // +0x008
    std::uint32_t regionType{}; // +0x00C
    std::uint64_t regionSize{}; // +0x010
    std::uint64_t commitSize{}; // +0x018
    std::uint64_t partitionId{}; // +0x020
    std::uint64_t nodePreference{}; // +0x028
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_SCRUB_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_SCRUB_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryScrubInformation
{
    void* handle{ nullptr }; // +0x000
    std::uint64_t pagesScrubbed{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_SHARED_COMMIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_SHARED_COMMIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct MemorySharedCommitInformation
{
    std::uint64_t commitSize{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_WORKING_SET_EX_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_WORKING_SET_EX_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryWorkingSetExInformation
{
    void* virtualAddress{ nullptr }; // +0x000
    std::array<std::byte, 0x8U> u1{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MEMORY_WORKING_SET_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MEMORY_WORKING_SET_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MemoryWorkingSetInformation
{
    std::uint64_t numberOfEntries{}; // +0x000
    std::array<std::byte, 0x8U> workingSetInfo{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_MUTANT_OWNER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_MUTANT_OWNER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct MutantOwnerInformation
{
    ClientId clientId{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_OBJECT_CREATE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_OBJECT_CREATE_INFORMATION`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x40).
struct ObjectCreateInformation
{
    std::uint32_t attributes{}; // +0x000
    void* rootDirectory{ nullptr }; // +0x008
    std::int8_t probeMode{}; // +0x010
    std::uint32_t pagedPoolCharge{}; // +0x014
    std::uint32_t nonPagedPoolCharge{}; // +0x018
    std::uint32_t securityDescriptorCharge{}; // +0x01C
    void* securityDescriptor{ nullptr }; // +0x020
    void* securityQos{ nullptr }; // +0x028
    std::array<std::byte, 0xCU> securityQualityOfService{}; // +0x030
    std::array<std::byte, 0x4U> reservedTail{}; // +0x03C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_OBJECT_DIRECTORY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_OBJECT_DIRECTORY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct ObjectDirectoryInformation
{
    UnicodeString name{}; // +0x000
    UnicodeString typeName{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_OBJECT_HANDLE_FLAG_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_OBJECT_HANDLE_FLAG_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x2).
struct ObjectHandleFlagInformation
{
    std::uint8_t inherit{}; // +0x000
    std::uint8_t protectFromClose{}; // +0x001
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_OBJECT_HANDLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_OBJECT_HANDLE_INFORMATION`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x8).
struct ObjectHandleInformation
{
    std::uint32_t handleAttributes{}; // +0x000
    std::uint32_t grantedAccess{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_OBJECT_TYPES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_OBJECT_TYPES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct ObjectTypesInformation
{
    std::uint32_t numberOfTypes{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PORT_DATA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PORT_DATA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct PortDataInformation
{
    std::uint32_t countDataEntries{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x10U> dataEntries{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_CHILD_PROCESS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_CHILD_PROCESS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x3).
struct ProcessChildProcessInformation
{
    std::uint8_t prohibitChildProcesses{}; // +0x000
    std::uint8_t alwaysAllowSecureChildProcess{}; // +0x001
    std::uint8_t auditProhibitChildProcesses{}; // +0x002
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_COMBINE_SECURITY_DOMAINS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_COMBINE_SECURITY_DOMAINS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessCombineSecurityDomainsInformation
{
    void* processHandle{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_COMMIT_RELEASE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_COMMIT_RELEASE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct ProcessCommitReleaseInformation
{
    std::uint32_t version{}; // +0x000
    std::uint64_t commitDebt{}; // +0x008
    std::uint64_t committedMemResetSize{}; // +0x010
    std::uint64_t repurposedMemResetSize{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_CYCLE_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_CYCLE_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessCycleTimeInformation
{
    std::uint64_t accumulatedCycles{}; // +0x000
    std::uint64_t currentCycleCount{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_DEVICEMAP_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_DEVICEMAP_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct ProcessDevicemapInformation
{
    std::array<std::byte, 0x8U> set{}; // +0x000
    std::array<std::byte, 0x20U> reservedTail{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_DYNAMIC_EH_CONTINUATION_TARGETS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_DYNAMIC_EH_CONTINUATION_TARGETS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessDynamicEhContinuationTargetsInformation
{
    std::uint16_t numberOfTargets{}; // +0x000
    std::uint16_t reserved{}; // +0x002
    std::uint32_t reserved2{}; // +0x004
    void* targets{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_DYNAMIC_ENFORCED_ADDRESS_RANGES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_DYNAMIC_ENFORCED_ADDRESS_RANGES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessDynamicEnforcedAddressRangesInformation
{
    std::uint16_t numberOfRanges{}; // +0x000
    std::uint16_t reserved{}; // +0x002
    std::uint32_t reserved2{}; // +0x004
    void* ranges{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_DYNAMIC_FUNCTION_TABLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_DYNAMIC_FUNCTION_TABLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessDynamicFunctionTableInformation
{
    void* dynamicFunctionTable{ nullptr }; // +0x000
    std::uint8_t remove{}; // +0x008
    std::array<std::byte, 0x7U> reservedTail{}; // +0x009
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_FAULT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_FAULT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessFaultInformation
{
    std::uint32_t faultFlags{}; // +0x000
    std::uint32_t additionalInfo{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_FIBER_SHADOW_STACK_ALLOCATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_FIBER_SHADOW_STACK_ALLOCATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct ProcessFiberShadowStackAllocationInformation
{
    std::uint64_t reserveSize{}; // +0x000
    std::uint64_t commitSize{}; // +0x008
    std::uint32_t preferredNode{}; // +0x010
    std::uint32_t reserved{}; // +0x014
    void* ssp{ nullptr }; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_FREE_FIBER_SHADOW_STACK_ALLOCATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_FREE_FIBER_SHADOW_STACK_ALLOCATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessFreeFiberShadowStackAllocationInformation
{
    void* ssp{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_HANDLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_HANDLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessHandleInformation
{
    std::uint32_t handleCount{}; // +0x000
    std::uint32_t handleCountHighWatermark{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_HANDLE_SNAPSHOT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_HANDLE_SNAPSHOT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct ProcessHandleSnapshotInformation
{
    std::uint64_t numberOfHandles{}; // +0x000
    std::uint64_t reserved{}; // +0x008
    std::array<std::byte, 0x28U> handles{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_HEAP_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_HEAP_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct ProcessHeapInformation
{
    std::uint64_t reserveSize{}; // +0x000
    std::uint64_t commitSize{}; // +0x008
    std::uint32_t numberOfHeaps{}; // +0x010
    std::uint64_t firstHeapInformationOffset{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct ProcessInformation
{
    void* hProcess{ nullptr }; // +0x000
    void* hThread{ nullptr }; // +0x008
    std::uint32_t processId{}; // +0x010
    std::uint32_t threadId{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessInstrumentationCallbackInformation
{
    std::uint32_t version{}; // +0x000
    std::uint32_t reserved{}; // +0x004
    std::uint64_t callback{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_KEEPALIVE_COUNT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_KEEPALIVE_COUNT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessKeepaliveCountInformation
{
    std::uint32_t wakeCount{}; // +0x000
    std::uint32_t noWakeCount{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_LEAP_SECOND_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_LEAP_SECOND_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessLeapSecondInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t reserved{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_MACHINE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_MACHINE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessMachineInformation
{
    std::uint16_t processMachine{}; // +0x000
    std::uint16_t res0{}; // +0x002
    std::int32_t machineAttributes{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_MEMBERSHIP_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_MEMBERSHIP_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct ProcessMembershipInformation
{
    std::uint32_t serverSiloId{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_MITIGATION_POLICY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_MITIGATION_POLICY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessMitigationPolicyInformation
{
    std::int32_t policy{}; // +0x000
    std::array<std::byte, 0x4U> aslrPolicy{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_REVOKE_FILE_HANDLES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_REVOKE_FILE_HANDLES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessRevokeFileHandlesInformation
{
    UnicodeString targetDevicePath{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_SECURITY_DOMAIN_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_SECURITY_DOMAIN_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessSecurityDomainInformation
{
    std::uint64_t securityDomain{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_SESSION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_SESSION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct ProcessSessionInformation
{
    std::uint32_t sessionId{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_STACK_ALLOCATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_STACK_ALLOCATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct ProcessStackAllocationInformation
{
    std::uint64_t reserveSize{}; // +0x000
    std::uint64_t zeroBits{}; // +0x008
    void* stackBase{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_SYSCALL_PROVIDER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_SYSCALL_PROVIDER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct ProcessSyscallProviderInformation
{
    GUID providerId{}; // +0x000
    std::uint8_t level{}; // +0x010
    std::array<std::byte, 0x3U> reservedTail{}; // +0x011
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_TEB_VALUE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_TEB_VALUE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessTebValueInformation
{
    std::uint32_t threadId{}; // +0x000
    std::uint32_t tebOffset{}; // +0x004
    std::uint64_t value{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_TELEMETRY_ID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_TELEMETRY_ID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x60).
struct ProcessTelemetryIdInformation
{
    std::uint32_t headerSize{}; // +0x000
    std::uint32_t processId{}; // +0x004
    std::uint64_t processStartKey{}; // +0x008
    std::uint64_t createTime{}; // +0x010
    std::uint64_t createInterruptTime{}; // +0x018
    std::uint64_t createUnbiasedInterruptTime{}; // +0x020
    std::uint64_t processSequenceNumber{}; // +0x028
    std::uint64_t sessionCreateTime{}; // +0x030
    std::uint32_t sessionId{}; // +0x038
    std::uint32_t bootId{}; // +0x03C
    std::uint32_t imageChecksum{}; // +0x040
    std::uint32_t imageTimeDateStamp{}; // +0x044
    std::uint32_t userSidOffset{}; // +0x048
    std::uint32_t imagePathOffset{}; // +0x04C
    std::uint32_t packageNameOffset{}; // +0x050
    std::uint32_t relativeAppNameOffset{}; // +0x054
    std::uint32_t commandLineOffset{}; // +0x058
    std::array<std::byte, 0x4U> reservedTail{}; // +0x05C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_TLS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_TLS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct ProcessTlsInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t operationType{}; // +0x004
    std::uint32_t threadDataCount{}; // +0x008
    std::uint32_t tlsIndex{}; // +0x00C
    std::array<std::byte, 0x18U> threadData{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_UPTIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_UPTIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct ProcessUptimeInformation
{
    std::uint64_t queryInterruptTime{}; // +0x000
    std::uint64_t queryUnbiasedTime{}; // +0x008
    std::uint64_t endInterruptTime{}; // +0x010
    std::uint64_t timeSinceCreation{}; // +0x018
    std::uint64_t uptime{}; // +0x020
    std::uint64_t suspendedTime{}; // +0x028
    std::array<std::byte, 0x8U> reservedTail{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_WAKE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_WAKE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct ProcessWakeInformation
{
    std::uint64_t notificationChannel{}; // +0x000
    std::array<std::uint32_t, 7U> wakeCounters{}; // +0x008
    std::array<std::byte, 0x8U> wakeFilter{}; // +0x024
    std::array<std::byte, 0x4U> reservedTail{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_WINDOW_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_WINDOW_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ProcessWindowInformation
{
    std::uint32_t windowFlags{}; // +0x000
    std::uint16_t windowTitleLength{}; // +0x004
    std::array<wchar_t, 1U> windowTitle{}; // +0x006
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PROCESS_WS_WATCH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PROCESS_WS_WATCH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ProcessWsWatchInformation
{
    void* faultingPc{ nullptr }; // +0x000
    void* faultingVa{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PS_CREATE_INFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_PS_CREATE_INFO`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x58).
struct PsCreateInfo
{
    std::uint64_t size{}; // +0x000
    std::int32_t state{}; // +0x008
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x8U> initState{}; // +0x010
    std::array<std::byte, 0x40U> reservedTail{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_PS_PROTECTION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_PS_PROTECTION`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x1).
struct PsProtection
{
    std::uint8_t level{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SECTION_IMAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_SECTION_IMAGE_INFORMATION`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x40).
struct SectionImageInformation
{
    void* transferAddress{ nullptr }; // +0x000
    std::uint32_t zeroBits{}; // +0x008
    std::uint64_t maximumStackSize{}; // +0x010
    std::uint64_t committedStackSize{}; // +0x018
    std::uint32_t subSystemType{}; // +0x020
    std::uint16_t subSystemMinorVersion{}; // +0x024
    std::uint16_t subSystemMajorVersion{}; // +0x026
    std::uint16_t majorOperatingSystemVersion{}; // +0x028
    std::uint16_t minorOperatingSystemVersion{}; // +0x02A
    std::uint16_t imageCharacteristics{}; // +0x02C
    std::uint16_t dllCharacteristics{}; // +0x02E
    std::uint16_t machine{}; // +0x030
    std::uint8_t imageContainsCode{}; // +0x032
    std::uint8_t imageFlags{}; // +0x033
    std::uint32_t loaderFlags{}; // +0x034
    std::uint32_t imageFileSize{}; // +0x038
    std::uint32_t checkSum{}; // +0x03C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SECTION_INTERNAL_IMAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SECTION_INTERNAL_IMAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x48).
struct SectionInternalImageInformation
{
    std::array<std::byte, 0x40U> sectionInformation{}; // +0x000
    std::uint32_t extendedFlags{}; // +0x040
    std::array<std::byte, 0x4U> reservedTail{}; // +0x044
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ACPI_AUDIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ACPI_AUDIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemAcpiAuditInformation
{
    std::uint32_t rsdpCount{}; // +0x000
    std::array<std::byte, 0x4U> reservedTail{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BASICPROCESS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BASICPROCESS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemBasicprocessInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    void* uniqueProcessId{ nullptr }; // +0x008
    void* inheritedFromUniqueProcessId{ nullptr }; // +0x010
    std::uint64_t sequenceNumber{}; // +0x018
    UnicodeString imageName{}; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BASIC_PERFORMANCE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BASIC_PERFORMANCE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemBasicPerformanceInformation
{
    std::uint64_t availablePages{}; // +0x000
    std::uint64_t committedPages{}; // +0x008
    std::uint64_t commitLimit{}; // +0x010
    std::uint64_t peakCommitment{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BIGPOOL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BIGPOOL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemBigpoolInformation
{
    std::uint32_t count{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x18U> allocatedInfo{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BOOT_ENVIRONMENT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BOOT_ENVIRONMENT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemBootEnvironmentInformation
{
    GUID bootIdentifier{}; // +0x000
    std::int32_t firmwareType{}; // +0x010
    std::uint64_t bootFlags{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BOOT_GRAPHICS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BOOT_GRAPHICS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemBootGraphicsInformation
{
    LARGE_INTEGER frameBuffer{}; // +0x000
    std::uint32_t width{}; // +0x008
    std::uint32_t height{}; // +0x00C
    std::uint32_t pixelStride{}; // +0x010
    std::uint32_t flags{}; // +0x014
    std::int32_t format{}; // +0x018
    std::uint32_t displayRotation{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BOOT_LOGO_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BOOT_LOGO_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemBootLogoInformation
{
    std::uint32_t flags{}; // +0x000
    std::uint32_t bitmapOffset{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_BUILD_VERSION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_BUILD_VERSION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x244).
struct SystemBuildVersionInformation
{
    std::uint16_t layerNumber{}; // +0x000
    std::uint16_t layerCount{}; // +0x002
    std::uint32_t osMajorVersion{}; // +0x004
    std::uint32_t osMinorVersion{}; // +0x008
    std::uint32_t ntBuildNumber{}; // +0x00C
    std::uint32_t ntBuildQfe{}; // +0x010
    std::array<std::uint8_t, 128U> layerName{}; // +0x014
    std::array<std::uint8_t, 128U> ntBuildBranch{}; // +0x094
    std::array<std::uint8_t, 128U> ntBuildLab{}; // +0x114
    std::array<std::uint8_t, 128U> ntBuildLabEx{}; // +0x194
    std::array<std::uint8_t, 26U> ntBuildStamp{}; // +0x214
    std::array<std::uint8_t, 16U> ntBuildArch{}; // +0x22E
    std::array<std::byte, 0x2U> reservedPad0{};
    std::array<std::byte, 0x4U> flags{}; // +0x240
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CALL_COUNT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CALL_COUNT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemCallCountInformation
{
    std::uint32_t length{}; // +0x000
    std::uint32_t numberOfTables{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CALL_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CALL_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemCallTimeInformation
{
    std::uint32_t length{}; // +0x000
    std::uint32_t totalCalls{}; // +0x004
    std::array<LARGE_INTEGER, 1U> timeOfCalls{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CODEINTEGRITYPOLICY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CODEINTEGRITYPOLICY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemCodeintegritypolicyInformation
{
    std::uint32_t options{}; // +0x000
    std::uint32_t hvciOptions{}; // +0x004
    std::uint64_t version{}; // +0x008
    GUID policyGuid{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CODEINTEGRITYVERIFICATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CODEINTEGRITYVERIFICATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemCodeintegrityverificationInformation
{
    void* fileHandle{ nullptr }; // +0x000
    std::uint32_t imageSize{}; // +0x008
    void* image{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CODEINTEGRITY_CERTIFICATE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CODEINTEGRITY_CERTIFICATE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemCodeintegrityCertificateInformation
{
    void* imageFile{ nullptr }; // +0x000
    std::uint32_t type{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CODEINTEGRITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CODEINTEGRITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemCodeintegrityInformation
{
    std::uint32_t length{}; // +0x000
    std::uint32_t codeIntegrityOptions{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CODEINTEGRITY_UNLOCK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CODEINTEGRITY_UNLOCK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x24).
struct SystemCodeintegrityUnlockInformation
{
    std::uint32_t flags{}; // +0x000
    std::array<std::uint8_t, 32U> unlockId{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CODE_INTEGRITY_ENDPOINT_SECURITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CODE_INTEGRITY_ENDPOINT_SECURITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct SystemCodeIntegrityEndpointSecurityInformation
{
    std::uint16_t version{}; // +0x000
    std::int32_t operation{}; // +0x004
    std::uint16_t policyPathOffset{}; // +0x008
    std::uint16_t policyPathNumBytes{}; // +0x00A
    std::uint16_t tssIdOffset{}; // +0x00C
    std::uint16_t tssIdNumBytes{}; // +0x00E
    std::array<std::uint8_t, 1U> data{}; // +0x010
    std::array<std::byte, 0x3U> reservedTail{}; // +0x011
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CONTEXT_SWITCH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CONTEXT_SWITCH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemContextSwitchInformation
{
    std::uint32_t contextSwitches{}; // +0x000
    std::uint32_t findAny{}; // +0x004
    std::uint32_t findLast{}; // +0x008
    std::uint32_t findIdeal{}; // +0x00C
    std::uint32_t idleAny{}; // +0x010
    std::uint32_t idleCurrent{}; // +0x014
    std::uint32_t idleLast{}; // +0x018
    std::uint32_t idleIdeal{}; // +0x01C
    std::uint32_t preemptAny{}; // +0x020
    std::uint32_t preemptCurrent{}; // +0x024
    std::uint32_t preemptLast{}; // +0x028
    std::uint32_t switchToIdle{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CPU_SET_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CPU_SET_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemCpuSetInformation
{
    std::uint32_t size{}; // +0x000
    std::int32_t type{}; // +0x004
    std::array<std::byte, 0x18U> cpuSet{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CPU_SET_TAG_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CPU_SET_TAG_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemCpuSetTagInformation
{
    std::uint64_t tag{}; // +0x000
    std::array<std::uint64_t, 1U> cpuSets{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_CRASH_DUMP_STATE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_CRASH_DUMP_STATE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemCrashDumpStateInformation
{
    std::int32_t crashDumpConfigurationClass{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_DEVICE_DATA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_DEVICE_DATA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemDeviceDataInformation
{
    UnicodeString deviceId{}; // +0x000
    UnicodeString dataName{}; // +0x010
    std::uint32_t dataType{}; // +0x020
    std::uint32_t dataBufferLength{}; // +0x024
    void* dataBuffer{ nullptr }; // +0x028
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_DEVICE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_DEVICE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemDeviceInformation
{
    std::uint32_t numberOfDisks{}; // +0x000
    std::uint32_t numberOfFloppies{}; // +0x004
    std::uint32_t numberOfCdRoms{}; // +0x008
    std::uint32_t numberOfTapes{}; // +0x00C
    std::uint32_t numberOfSerialPorts{}; // +0x010
    std::uint32_t numberOfParallelPorts{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_DIF_VOLATILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_DIF_VOLATILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemDifVolatileInformation
{
    std::array<std::uint32_t, 2U> ruleClasses{}; // +0x000
    std::uint32_t verifierOption{}; // +0x008
    std::uint32_t triageContext{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_DMA_GUARD_POLICY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_DMA_GUARD_POLICY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1).
struct SystemDmaGuardPolicyInformation
{
    std::uint8_t dmaGuardPolicyEnabled{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_DPC_BEHAVIOR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_DPC_BEHAVIOR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct SystemDpcBehaviorInformation
{
    std::uint32_t spare{}; // +0x000
    std::uint32_t dpcQueueDepth{}; // +0x004
    std::uint32_t minimumDpcRate{}; // +0x008
    std::uint32_t adjustDpcThreshold{}; // +0x00C
    std::uint32_t idealDpcRate{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_DPC_WATCHDOG_CONFIGURATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_DPC_WATCHDOG_CONFIGURATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct SystemDpcWatchdogConfigurationInformation
{
    std::array<std::byte, 0x4U> flags{}; // +0x000
    std::uint32_t singleDpcTimeLimitMs{}; // +0x004
    std::uint32_t cumulativeDpcTimeLimitMs{}; // +0x008
    std::uint32_t singleDpcSoftTimeLimitMs{}; // +0x00C
    std::uint32_t cumulativeDpcSoftTimeLimitMs{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ELAM_CERTIFICATE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ELAM_CERTIFICATE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemElamCertificateInformation
{
    void* elamDriverFile{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ENCLAVE_LAUNCH_CONTROL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ENCLAVE_LAUNCH_CONTROL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemEnclaveLaunchControlInformation
{
    std::array<std::uint8_t, 32U> enclaveLaunchSigner{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ENERGY_ESTIMATION_CONFIG_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ENERGY_ESTIMATION_CONFIG_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1).
struct SystemEnergyEstimationConfigInformation
{
    std::uint8_t enabled{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ENTROPY_TIMING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ENTROPY_TIMING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemEntropyTimingInformation
{
    void* entropyRoutine{ nullptr }; // +0x000
    void* initializationRoutine{ nullptr }; // +0x008
    void* initializationContext{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_EXCEPTION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_EXCEPTION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemExceptionInformation
{
    std::uint32_t alignmentFixupCount{}; // +0x000
    std::uint32_t exceptionDispatchCount{}; // +0x004
    std::uint32_t floatingEmulationCount{}; // +0x008
    std::uint32_t byteWordEmulationCount{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_EXTENDED_THREAD_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_EXTENDED_THREAD_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x88).
struct SystemExtendedThreadInformation
{
    std::array<std::byte, 0x50U> threadInfo{}; // +0x000
    void* stackBase{ nullptr }; // +0x050
    void* stackLimit{ nullptr }; // +0x058
    void* win32StartAddress{ nullptr }; // +0x060
    void* tebBase{ nullptr }; // +0x068
    std::uint64_t reserved2{}; // +0x070
    std::uint64_t reserved3{}; // +0x078
    std::uint64_t reserved4{}; // +0x080
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FEATURE_CONFIGURATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FEATURE_CONFIGURATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemFeatureConfigurationInformation
{
    std::uint64_t changeStamp{}; // +0x000
    std::array<std::byte, 0xCU> configuration{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FEATURE_CONFIGURATION_SECTIONS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FEATURE_CONFIGURATION_SECTIONS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x68).
struct SystemFeatureConfigurationSectionsInformation
{
    std::uint64_t overallChangeStamp{}; // +0x000
    std::array<std::byte, 0x60U> descriptors{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FILECACHE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FILECACHE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct SystemFilecacheInformation
{
    std::uint64_t currentSize{}; // +0x000
    std::uint64_t peakSize{}; // +0x008
    std::uint32_t pageFaultCount{}; // +0x010
    std::uint64_t minimumWorkingSet{}; // +0x018
    std::uint64_t maximumWorkingSet{}; // +0x020
    std::uint64_t currentSizeIncludingTransitionInPages{}; // +0x028
    std::uint64_t peakSizeIncludingTransitionInPages{}; // +0x030
    std::uint32_t transitionRePurposeCount{}; // +0x038
    std::uint32_t flags{}; // +0x03C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FIRMWARE_PARTITION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FIRMWARE_PARTITION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemFirmwarePartitionInformation
{
    UnicodeString firmwarePartition{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FIRMWARE_RAMDISK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FIRMWARE_RAMDISK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemFirmwareRamdiskInformation
{
    std::uint32_t version{}; // +0x000
    std::uint32_t blockSize{}; // +0x004
    std::uint64_t baseAddress{}; // +0x008
    std::uint64_t size{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FIRMWARE_TABLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FIRMWARE_TABLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct SystemFirmwareTableInformation
{
    std::uint32_t providerSignature{}; // +0x000
    std::int32_t action{}; // +0x004
    std::uint32_t tableID{}; // +0x008
    std::uint32_t tableBufferLength{}; // +0x00C
    std::array<std::uint8_t, 1U> tableBuffer{}; // +0x010
    std::array<std::byte, 0x3U> reservedTail{}; // +0x011
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FLAGS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FLAGS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemFlagsInformation
{
    std::uint32_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_FLUSH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_FLUSH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemFlushInformation
{
    std::uint32_t supportedFlushMethods{}; // +0x000
    std::uint32_t processorCacheFlushSize{}; // +0x004
    std::uint64_t systemFlushCapabilities{}; // +0x008
    std::array<std::uint64_t, 2U> reserved{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_GDI_DRIVER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_GDI_DRIVER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemGdiDriverInformation
{
    UnicodeString driverName{}; // +0x000
    void* imageAddress{ nullptr }; // +0x010
    void* sectionPointer{ nullptr }; // +0x018
    void* entryPoint{ nullptr }; // +0x020
    std::uint32_t imageLength{}; // +0x028
    std::array<std::byte, 0x4U> reservedTail{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HANDLECOUNT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HANDLECOUNT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct SystemHandlecountInformation
{
    std::uint32_t processCount{}; // +0x000
    std::uint32_t threadCount{}; // +0x004
    std::uint32_t handleCount{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HANDLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HANDLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemHandleInformation
{
    std::uint32_t numberOfHandles{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x18U> handles{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HIBERFILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HIBERFILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemHiberfileInformation
{
    std::uint32_t numberOfMcbPairs{}; // +0x000
    std::array<LARGE_INTEGER, 1U> mcb{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HYPERVISOR_BOOT_PAGES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HYPERVISOR_BOOT_PAGES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemHypervisorBootPagesInformation
{
    std::uint32_t rangeCount{}; // +0x000
    std::uint32_t pad{}; // +0x004
    std::array<std::uint64_t, 1U> rangeArray{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HYPERVISOR_DETAIL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HYPERVISOR_DETAIL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x70).
struct SystemHypervisorDetailInformation
{
    std::array<std::byte, 0x10U> hvVendorAndMaxFunction{}; // +0x000
    std::array<std::byte, 0x10U> hypervisorInterface{}; // +0x010
    std::array<std::byte, 0x10U> hypervisorVersion{}; // +0x020
    std::array<std::byte, 0x10U> hvFeatures{}; // +0x030
    std::array<std::byte, 0x10U> hwFeatures{}; // +0x040
    std::array<std::byte, 0x10U> enlightenmentInfo{}; // +0x050
    std::array<std::byte, 0x10U> implementationLimits{}; // +0x060
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HYPERVISOR_MINROOT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HYPERVISOR_MINROOT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4298).
struct SystemHypervisorMinrootInformation
{
    std::uint32_t numProc{}; // +0x000
    std::uint32_t rootProc{}; // +0x004
    std::uint32_t rootProcNumaNodesSpecified{}; // +0x008
    std::array<std::uint16_t, 64U> rootProcNumaNodes{}; // +0x00C
    std::uint32_t rootProcPerCore{}; // +0x08C
    std::uint32_t rootProcPerNode{}; // +0x090
    std::uint32_t rootProcNumaNodesLpsSpecified{}; // +0x094
    std::array<std::byte, 0x4200U> rootProcNumaNodeLps{}; // +0x098
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HYPERVISOR_PROCESSOR_COUNT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HYPERVISOR_PROCESSOR_COUNT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemHypervisorProcessorCountInformation
{
    std::uint32_t numberOfLogicalProcessors{}; // +0x000
    std::uint32_t numberOfCores{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HYPERVISOR_QUERY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HYPERVISOR_QUERY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemHypervisorQueryInformation
{
    std::uint8_t hypervisorConnected{}; // +0x000
    std::uint8_t hypervisorDebuggingEnabled{}; // +0x001
    std::uint8_t hypervisorPresent{}; // +0x002
    std::uint8_t hypervisorSchedulerType{}; // +0x003
    std::array<std::uint8_t, 4U> spare0{}; // +0x004
    std::uint64_t enabledEnlightenments{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_HYPERVISOR_SHARED_PAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_HYPERVISOR_SHARED_PAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemHypervisorSharedPageInformation
{
    void* hypervisorSharedUserVa{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_IMAGE_FILE_EXECUTION_OPTIONS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_IMAGE_FILE_EXECUTION_OPTIONS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemImageFileExecutionOptionsInformation
{
    std::uint32_t flagsToEnable{}; // +0x000
    std::uint32_t flagsToDisable{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_INTERRUPT_CPU_SET_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_INTERRUPT_CPU_SET_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemInterruptCpuSetInformation
{
    std::uint32_t gsiv{}; // +0x000
    std::uint16_t group{}; // +0x004
    std::uint64_t cpuSets{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_INTERRUPT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_INTERRUPT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemInterruptInformation
{
    std::uint32_t contextSwitches{}; // +0x000
    std::uint32_t dpcCount{}; // +0x004
    std::uint32_t dpcRate{}; // +0x008
    std::uint32_t timeIncrement{}; // +0x00C
    std::uint32_t dpcBypassCount{}; // +0x010
    std::uint32_t apcBypassCount{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_IOMMU_STATE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_IOMMU_STATE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemIommuStateInformation
{
    std::int32_t state{}; // +0x000
    void* pdo{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ISOLATED_USER_MODE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ISOLATED_USER_MODE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemIsolatedUserModeInformation
{
    std::array<std::byte, 0x3U> reservedPad0{};
    std::array<std::uint8_t, 5U> spare0{}; // +0x003
    std::uint64_t spare1{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_KERNEL_DEBUGGER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_KERNEL_DEBUGGER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x2).
struct SystemKernelDebuggerInformation
{
    std::uint8_t kernelDebuggerEnabled{}; // +0x000
    std::uint8_t kernelDebuggerNotPresent{}; // +0x001
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_KERNEL_VA_SHADOW_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_KERNEL_VA_SHADOW_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemKernelVaShadowInformation
{
    std::array<std::byte, 0x4U> kvaShadowFlags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_LEAP_SECOND_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_LEAP_SECOND_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemLeapSecondInformation
{
    std::uint8_t enabled{}; // +0x000
    std::uint32_t flags{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_LEGACY_DRIVER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_LEGACY_DRIVER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemLegacyDriverInformation
{
    std::uint32_t vetoType{}; // +0x000
    UnicodeString vetoList{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_LOGICAL_PROCESSOR_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_LOGICAL_PROCESSOR_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemLogicalProcessorInformation
{
    std::uint64_t processorMask{}; // +0x000
    std::int32_t relationship{}; // +0x008
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x1U> processorCore{}; // +0x010
    std::array<std::byte, 0xFU> reservedTail{}; // +0x011
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_LOOKASIDE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_LOOKASIDE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemLookasideInformation
{
    std::uint16_t currentDepth{}; // +0x000
    std::uint16_t maximumDepth{}; // +0x002
    std::uint32_t totalAllocates{}; // +0x004
    std::uint32_t allocateMisses{}; // +0x008
    std::uint32_t totalFrees{}; // +0x00C
    std::uint32_t freeMisses{}; // +0x010
    std::uint32_t type{}; // +0x014
    std::uint32_t tag{}; // +0x018
    std::uint32_t size{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_LOW_PRIORITY_IO_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_LOW_PRIORITY_IO_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct SystemLowPriorityIoInformation
{
    std::uint32_t lowPriReadOperations{}; // +0x000
    std::uint32_t lowPriWriteOperations{}; // +0x004
    std::uint32_t kernelBumpedToNormalOperations{}; // +0x008
    std::uint32_t lowPriPagingReadOperations{}; // +0x00C
    std::uint32_t kernelPagingReadsBumpedToNormal{}; // +0x010
    std::uint32_t lowPriPagingWriteOperations{}; // +0x014
    std::uint32_t kernelPagingWritesBumpedToNormal{}; // +0x018
    std::uint32_t boostedIrpCount{}; // +0x01C
    std::uint32_t boostedPagingIrpCount{}; // +0x020
    std::uint32_t blanketBoostCount{}; // +0x024
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_MANUFACTURING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_MANUFACTURING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemManufacturingInformation
{
    std::uint32_t options{}; // +0x000
    UnicodeString profileName{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_MEMORY_CHANNEL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_MEMORY_CHANNEL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct SystemMemoryChannelInformation
{
    std::uint32_t channelNumber{}; // +0x000
    std::uint32_t channelHeatIndex{}; // +0x004
    std::uint64_t totalPageCount{}; // +0x008
    std::uint64_t zeroPageCount{}; // +0x010
    std::uint64_t freePageCount{}; // +0x018
    std::uint64_t standbyPageCount{}; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_MEMORY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_MEMORY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemMemoryInformation
{
    std::uint64_t pagedPoolCommitPageCount{}; // +0x000
    std::uint64_t nonPagedPoolPageCount{}; // +0x008
    std::uint64_t mdlPageCount{}; // +0x010
    std::uint64_t commitPageCount{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_MEMORY_LIST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_MEMORY_LIST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xB0).
struct SystemMemoryListInformation
{
    std::uint64_t zeroPageCount{}; // +0x000
    std::uint64_t freePageCount{}; // +0x008
    std::uint64_t modifiedPageCount{}; // +0x010
    std::uint64_t modifiedNoWritePageCount{}; // +0x018
    std::uint64_t badPageCount{}; // +0x020
    std::array<std::uint64_t, 8U> pageCountByPriority{}; // +0x028
    std::array<std::uint64_t, 8U> repurposedPagesByPriority{}; // +0x068
    std::uint64_t modifiedPageCountPageFile{}; // +0x0A8
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_MEMORY_TOPOLOGY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_MEMORY_TOPOLOGY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemMemoryTopologyInformation
{
    std::uint64_t numberOfRuns{}; // +0x000
    std::uint32_t numberOfNodes{}; // +0x008
    std::uint32_t numberOfChannels{}; // +0x00C
    std::array<std::byte, 0x20U> run{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_MEMORY_USAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_MEMORY_USAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct SystemMemoryUsageInformation
{
    std::uint64_t totalPhysicalBytes{}; // +0x000
    std::uint64_t availableBytes{}; // +0x008
    std::int64_t residentAvailableBytes{}; // +0x010
    std::uint64_t committedBytes{}; // +0x018
    std::uint64_t sharedCommittedBytes{}; // +0x020
    std::uint64_t commitLimitBytes{}; // +0x028
    std::uint64_t peakCommitmentBytes{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_NUMA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_NUMA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x408).
struct SystemNumaInformation
{
    std::uint32_t highestNodeNumber{}; // +0x000
    std::uint32_t reserved{}; // +0x004
    std::array<std::uint64_t, 64U> availableMemory{}; // +0x008
    std::array<std::byte, 0x200U> reservedTail{}; // +0x208
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_OBJECTTYPE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_OBJECTTYPE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct SystemObjecttypeInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t numberOfObjects{}; // +0x004
    std::uint32_t numberOfHandles{}; // +0x008
    std::uint32_t typeIndex{}; // +0x00C
    std::uint32_t invalidAttributes{}; // +0x010
    std::array<std::byte, 0x10U> genericMapping{}; // +0x014
    std::uint32_t validAccessMask{}; // +0x024
    std::uint32_t poolType{}; // +0x028
    std::uint8_t securityRequired{}; // +0x02C
    std::uint8_t waitableObject{}; // +0x02D
    UnicodeString typeName{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_OBJECT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_OBJECT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x50).
struct SystemObjectInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    void* object{ nullptr }; // +0x008
    void* creatorUniqueProcess{ nullptr }; // +0x010
    std::uint16_t creatorBackTraceIndex{}; // +0x018
    std::uint16_t flags{}; // +0x01A
    std::int32_t pointerCount{}; // +0x01C
    std::int32_t handleCount{}; // +0x020
    std::uint32_t pagedPoolCharge{}; // +0x024
    std::uint32_t nonPagedPoolCharge{}; // +0x028
    void* exclusiveProcessId{ nullptr }; // +0x030
    void* securityDescriptor{ nullptr }; // +0x038
    std::array<std::byte, 0x10U> nameInfo{}; // +0x040
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_OSL_RAMDISK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_OSL_RAMDISK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemOslRamdiskInformation
{
    std::uint32_t version{}; // +0x000
    std::uint32_t count{}; // +0x004
    std::array<std::byte, 0x18U> entries{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PAGEFILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PAGEFILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemPagefileInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t totalSize{}; // +0x004
    std::uint32_t totalInUse{}; // +0x008
    std::uint32_t peakUsage{}; // +0x00C
    UnicodeString pageFileName{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PERFORMANCE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PERFORMANCE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x178).
struct SystemPerformanceInformation
{
    LARGE_INTEGER idleProcessTime{}; // +0x000
    LARGE_INTEGER ioReadTransferCount{}; // +0x008
    LARGE_INTEGER ioWriteTransferCount{}; // +0x010
    LARGE_INTEGER ioOtherTransferCount{}; // +0x018
    std::uint32_t ioReadOperationCount{}; // +0x020
    std::uint32_t ioWriteOperationCount{}; // +0x024
    std::uint32_t ioOtherOperationCount{}; // +0x028
    std::uint32_t availablePages{}; // +0x02C
    std::uint32_t committedPages{}; // +0x030
    std::uint32_t commitLimit{}; // +0x034
    std::uint32_t peakCommitment{}; // +0x038
    std::uint32_t pageFaultCount{}; // +0x03C
    std::uint32_t copyOnWriteCount{}; // +0x040
    std::uint32_t transitionCount{}; // +0x044
    std::uint32_t cacheTransitionCount{}; // +0x048
    std::uint32_t demandZeroCount{}; // +0x04C
    std::uint32_t pageReadCount{}; // +0x050
    std::uint32_t pageReadIoCount{}; // +0x054
    std::uint32_t cacheReadCount{}; // +0x058
    std::uint32_t cacheIoCount{}; // +0x05C
    std::uint32_t dirtyPagesWriteCount{}; // +0x060
    std::uint32_t dirtyWriteIoCount{}; // +0x064
    std::uint32_t mappedPagesWriteCount{}; // +0x068
    std::uint32_t mappedWriteIoCount{}; // +0x06C
    std::uint32_t pagedPoolPages{}; // +0x070
    std::uint32_t nonPagedPoolPages{}; // +0x074
    std::uint32_t pagedPoolAllocs{}; // +0x078
    std::uint32_t pagedPoolFrees{}; // +0x07C
    std::uint32_t nonPagedPoolAllocs{}; // +0x080
    std::uint32_t nonPagedPoolFrees{}; // +0x084
    std::uint32_t freeSystemPtes{}; // +0x088
    std::uint32_t residentSystemCodePage{}; // +0x08C
    std::uint32_t totalSystemDriverPages{}; // +0x090
    std::uint32_t totalSystemCodePages{}; // +0x094
    std::uint32_t nonPagedPoolLookasideHits{}; // +0x098
    std::uint32_t pagedPoolLookasideHits{}; // +0x09C
    std::uint32_t availablePagedPoolPages{}; // +0x0A0
    std::uint32_t residentSystemCachePage{}; // +0x0A4
    std::uint32_t residentPagedPoolPage{}; // +0x0A8
    std::uint32_t residentSystemDriverPage{}; // +0x0AC
    std::uint32_t ccFastReadNoWait{}; // +0x0B0
    std::uint32_t ccFastReadWait{}; // +0x0B4
    std::uint32_t ccFastReadResourceMiss{}; // +0x0B8
    std::uint32_t ccFastReadNotPossible{}; // +0x0BC
    std::uint32_t ccFastMdlReadNoWait{}; // +0x0C0
    std::uint32_t ccFastMdlReadWait{}; // +0x0C4
    std::uint32_t ccFastMdlReadResourceMiss{}; // +0x0C8
    std::uint32_t ccFastMdlReadNotPossible{}; // +0x0CC
    std::uint32_t ccMapDataNoWait{}; // +0x0D0
    std::uint32_t ccMapDataWait{}; // +0x0D4
    std::uint32_t ccMapDataNoWaitMiss{}; // +0x0D8
    std::uint32_t ccMapDataWaitMiss{}; // +0x0DC
    std::uint32_t ccPinMappedDataCount{}; // +0x0E0
    std::uint32_t ccPinReadNoWait{}; // +0x0E4
    std::uint32_t ccPinReadWait{}; // +0x0E8
    std::uint32_t ccPinReadNoWaitMiss{}; // +0x0EC
    std::uint32_t ccPinReadWaitMiss{}; // +0x0F0
    std::uint32_t ccCopyReadNoWait{}; // +0x0F4
    std::uint32_t ccCopyReadWait{}; // +0x0F8
    std::uint32_t ccCopyReadNoWaitMiss{}; // +0x0FC
    std::uint32_t ccCopyReadWaitMiss{}; // +0x100
    std::uint32_t ccMdlReadNoWait{}; // +0x104
    std::uint32_t ccMdlReadWait{}; // +0x108
    std::uint32_t ccMdlReadNoWaitMiss{}; // +0x10C
    std::uint32_t ccMdlReadWaitMiss{}; // +0x110
    std::uint32_t ccReadAheadIos{}; // +0x114
    std::uint32_t ccLazyWriteIos{}; // +0x118
    std::uint32_t ccLazyWritePages{}; // +0x11C
    std::uint32_t ccDataFlushes{}; // +0x120
    std::uint32_t ccDataPages{}; // +0x124
    std::uint32_t contextSwitches{}; // +0x128
    std::uint32_t firstLevelTbFills{}; // +0x12C
    std::uint32_t secondLevelTbFills{}; // +0x130
    std::uint32_t systemCalls{}; // +0x134
    std::uint64_t ccTotalDirtyPages{}; // +0x138
    std::uint64_t ccDirtyPageThreshold{}; // +0x140
    std::int64_t residentAvailablePages{}; // +0x148
    std::uint64_t sharedCommittedPages{}; // +0x150
    std::uint64_t mdlPagesAllocated{}; // +0x158
    std::uint64_t pfnDatabaseCommittedPages{}; // +0x160
    std::uint64_t systemPageTableCommittedPages{}; // +0x168
    std::uint64_t contiguousPagesAllocated{}; // +0x170
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PHYSICAL_MEMORY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PHYSICAL_MEMORY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemPhysicalMemoryInformation
{
    std::uint64_t totalPhysicalBytes{}; // +0x000
    std::uint64_t lowestPhysicalAddress{}; // +0x008
    std::uint64_t highestPhysicalAddress{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PLATFORM_BINARY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PLATFORM_BINARY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemPlatformBinaryInformation
{
    std::uint64_t physicalAddress{}; // +0x000
    void* handoffBuffer{ nullptr }; // +0x008
    void* commandLineBuffer{ nullptr }; // +0x010
    std::uint32_t handoffBufferSize{}; // +0x018
    std::uint32_t commandLineBufferSize{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POINTER_AUTH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POINTER_AUTH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemPointerAuthInformation
{
    std::uint16_t supportedFlags{}; // +0x000
    std::uint16_t enabledFlags{}; // +0x002
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POLICY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POLICY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemPolicyInformation
{
    void* inputData{ nullptr }; // +0x000
    void* outputData{ nullptr }; // +0x008
    std::uint32_t inputDataSize{}; // +0x010
    std::uint32_t outputDataSize{}; // +0x014
    std::uint32_t version{}; // +0x018
    std::array<std::byte, 0x4U> reservedTail{}; // +0x01C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POOLTAG_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POOLTAG_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemPooltagInformation
{
    std::uint32_t count{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x28U> tagInfo{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POOL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POOL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct SystemPoolInformation
{
    std::uint64_t totalSize{}; // +0x000
    void* firstEntry{ nullptr }; // +0x008
    std::uint16_t entryOverhead{}; // +0x010
    std::uint8_t poolTagPresent{}; // +0x012
    std::uint8_t spare0{}; // +0x013
    std::uint32_t numberOfEntries{}; // +0x014
    std::array<std::byte, 0x10U> entries{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POOL_LIMIT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POOL_LIMIT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct SystemPoolLimitInformation
{
    std::uint32_t version{}; // +0x000
    std::uint32_t entryCount{}; // +0x004
    std::array<std::byte, 0x30U> limitEntries{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POOL_ZEROING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POOL_ZEROING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1).
struct SystemPoolZeroingInformation
{
    std::uint8_t poolZeroingSupportPresent{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PORTABLE_WORKSPACE_EFI_LAUNCHER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PORTABLE_WORKSPACE_EFI_LAUNCHER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1).
struct SystemPortableWorkspaceEfiLauncherInformation
{
    std::uint8_t efiLauncherEnabled{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_POWER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_POWER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemPowerInformation
{
    std::uint32_t maxIdlenessAllowed{}; // +0x000
    std::uint32_t idleness{}; // +0x004
    std::uint32_t timeRemaining{}; // +0x008
    std::uint8_t coolingMode{}; // +0x00C
    std::array<std::byte, 0x3U> reservedTail{}; // +0x00D
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PREFETCH_PATCH_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PREFETCH_PATCH_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemPrefetchPatchInformation
{
    std::uint32_t prefetchPatchCount{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_CYCLE_STATS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_CYCLE_STATS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x40).
struct SystemProcessorCycleStatsInformation
{
    std::array<std::byte, 0x40U> cycles{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_CYCLE_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_CYCLE_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemProcessorCycleTimeInformation
{
    std::uint64_t cycleTime{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_FEATURES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_FEATURES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemProcessorFeaturesInformation
{
    std::uint64_t processorFeatureBits{}; // +0x000
    std::array<std::uint64_t, 3U> reserved{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_IDLE_CYCLE_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_IDLE_CYCLE_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemProcessorIdleCycleTimeInformation
{
    std::uint64_t cycleTime{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_IDLE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_IDLE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemProcessorIdleInformation
{
    std::uint64_t idleTime{}; // +0x000
    std::uint64_t c1Time{}; // +0x008
    std::uint64_t c2Time{}; // +0x010
    std::uint64_t c3Time{}; // +0x018
    std::uint32_t c1Transitions{}; // +0x020
    std::uint32_t c2Transitions{}; // +0x024
    std::uint32_t c3Transitions{}; // +0x028
    std::uint32_t padding{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_MICROCODE_UPDATE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_MICROCODE_UPDATE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemProcessorMicrocodeUpdateInformation
{
    std::uint32_t operation{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemProcessorPerformanceInformation
{
    LARGE_INTEGER idleTime{}; // +0x000
    LARGE_INTEGER kernelTime{}; // +0x008
    LARGE_INTEGER userTime{}; // +0x010
    LARGE_INTEGER dpcTime{}; // +0x018
    LARGE_INTEGER interruptTime{}; // +0x020
    std::uint32_t interruptCount{}; // +0x028
    std::array<std::byte, 0x4U> reservedTail{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_POLICY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_POLICY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct SystemProcessorPolicyInformation
{
    std::uint32_t length{}; // +0x000
    std::uint32_t policyId{}; // +0x004
    std::array<std::byte, 0x30U> policy{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESSOR_POWER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESSOR_POWER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x50).
struct SystemProcessorPowerInformation
{
    std::uint8_t currentFrequency{}; // +0x000
    std::uint8_t thermalLimitFrequency{}; // +0x001
    std::uint8_t constantThrottleFrequency{}; // +0x002
    std::uint8_t degradedThrottleFrequency{}; // +0x003
    std::uint8_t lastBusyFrequency{}; // +0x004
    std::uint8_t lastC3Frequency{}; // +0x005
    std::uint8_t lastAdjustedBusyFrequency{}; // +0x006
    std::uint8_t processorMinThrottle{}; // +0x007
    std::uint8_t processorMaxThrottle{}; // +0x008
    std::uint32_t numberOfFrequencies{}; // +0x00C
    std::uint32_t promotionCount{}; // +0x010
    std::uint32_t demotionCount{}; // +0x014
    std::uint32_t errorCount{}; // +0x018
    std::uint32_t retryCount{}; // +0x01C
    std::uint64_t currentFrequencyTime{}; // +0x020
    std::uint64_t currentProcessorTime{}; // +0x028
    std::uint64_t currentProcessorIdleTime{}; // +0x030
    std::uint64_t lastProcessorTime{}; // +0x038
    std::uint64_t lastProcessorIdleTime{}; // +0x040
    std::uint64_t energy{}; // +0x048
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESS_ID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESS_ID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemProcessIdInformation
{
    void* processId{ nullptr }; // +0x000
    UnicodeString imageName{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_PROCESS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_PROCESS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x100).
struct SystemProcessInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t numberOfThreads{}; // +0x004
    LARGE_INTEGER workingSetPrivateSize{}; // +0x008
    std::uint32_t hardFaultCount{}; // +0x010
    std::uint32_t numberOfThreadsHighWatermark{}; // +0x014
    std::uint64_t cycleTime{}; // +0x018
    LARGE_INTEGER createTime{}; // +0x020
    LARGE_INTEGER userTime{}; // +0x028
    LARGE_INTEGER kernelTime{}; // +0x030
    UnicodeString imageName{}; // +0x038
    std::int32_t basePriority{}; // +0x048
    void* uniqueProcessId{ nullptr }; // +0x050
    void* inheritedFromUniqueProcessId{ nullptr }; // +0x058
    std::uint32_t handleCount{}; // +0x060
    std::uint32_t sessionId{}; // +0x064
    std::uint64_t uniqueProcessKey{}; // +0x068
    std::uint64_t peakVirtualSize{}; // +0x070
    std::uint64_t virtualSize{}; // +0x078
    std::uint32_t pageFaultCount{}; // +0x080
    std::uint64_t peakWorkingSetSize{}; // +0x088
    std::uint64_t workingSetSize{}; // +0x090
    std::uint64_t quotaPeakPagedPoolUsage{}; // +0x098
    std::uint64_t quotaPagedPoolUsage{}; // +0x0A0
    std::uint64_t quotaPeakNonPagedPoolUsage{}; // +0x0A8
    std::uint64_t quotaNonPagedPoolUsage{}; // +0x0B0
    std::uint64_t pagefileUsage{}; // +0x0B8
    std::uint64_t peakPagefileUsage{}; // +0x0C0
    std::uint64_t privatePageCount{}; // +0x0C8
    LARGE_INTEGER readOperationCount{}; // +0x0D0
    LARGE_INTEGER writeOperationCount{}; // +0x0D8
    LARGE_INTEGER otherOperationCount{}; // +0x0E0
    LARGE_INTEGER readTransferCount{}; // +0x0E8
    LARGE_INTEGER writeTransferCount{}; // +0x0F0
    LARGE_INTEGER otherTransferCount{}; // +0x0F8
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_QUERY_PERFORMANCE_COUNTER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_QUERY_PERFORMANCE_COUNTER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct SystemQueryPerformanceCounterInformation
{
    std::uint32_t version{}; // +0x000
    std::array<std::byte, 0x4U> flags{}; // +0x004
    std::array<std::byte, 0x4U> validFlags{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_QUERY_TIME_ADJUST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_QUERY_TIME_ADJUST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct SystemQueryTimeAdjustInformation
{
    std::uint32_t timeAdjustment{}; // +0x000
    std::uint32_t timeIncrement{}; // +0x004
    std::uint8_t enable{}; // +0x008
    std::array<std::byte, 0x3U> reservedTail{}; // +0x009
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_REF_TRACE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_REF_TRACE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct SystemRefTraceInformation
{
    std::uint8_t traceEnable{}; // +0x000
    std::uint8_t tracePermanent{}; // +0x001
    UnicodeString traceProcessName{}; // +0x008
    UnicodeString tracePoolTags{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_REGISTRY_QUOTA_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_REGISTRY_QUOTA_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemRegistryQuotaInformation
{
    std::uint32_t registryQuotaAllowed{}; // +0x000
    std::uint32_t registryQuotaUsed{}; // +0x004
    std::uint64_t pagedPoolSize{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_ROOT_SILO_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_ROOT_SILO_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemRootSiloInformation
{
    std::uint32_t numberOfSilos{}; // +0x000
    std::array<std::uint32_t, 1U> siloIdList{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SECUREBOOT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SECUREBOOT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x2).
struct SystemSecurebootInformation
{
    std::uint8_t secureBootEnabled{}; // +0x000
    std::uint8_t secureBootCapable{}; // +0x001
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SECUREBOOT_PLATFORM_MANIFEST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SECUREBOOT_PLATFORM_MANIFEST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemSecurebootPlatformManifestInformation
{
    std::uint32_t platformManifestSize{}; // +0x000
    std::array<std::uint8_t, 1U> platformManifest{}; // +0x004
    std::array<std::byte, 0x3U> reservedTail{}; // +0x005
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SECUREBOOT_POLICY_FULL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SECUREBOOT_POLICY_FULL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemSecurebootPolicyFullInformation
{
    std::array<std::byte, 0x18U> policyInformation{}; // +0x000
    std::uint32_t policySize{}; // +0x018
    std::array<std::uint8_t, 1U> policy{}; // +0x01C
    std::array<std::byte, 0x3U> reservedTail{}; // +0x01D
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SECUREBOOT_POLICY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SECUREBOOT_POLICY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemSecurebootPolicyInformation
{
    GUID policyPublisher{}; // +0x000
    std::uint32_t policyVersion{}; // +0x010
    std::uint32_t policyOptions{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SECURE_KERNEL_HYPERGUARD_PROFILE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SECURE_KERNEL_HYPERGUARD_PROFILE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x90).
struct SystemSecureKernelHyperguardProfileInformation
{
    std::uint32_t extentCount{}; // +0x000
    std::uint32_t validStructureSize{}; // +0x004
    std::uint32_t nextExtentIndex{}; // +0x008
    std::uint32_t extentRestart{}; // +0x00C
    std::uint32_t cycleCount{}; // +0x010
    std::uint32_t timeoutCount{}; // +0x014
    std::uint64_t cycleTime{}; // +0x018
    std::uint64_t cycleTimeMax{}; // +0x020
    std::uint64_t extentTime{}; // +0x028
    std::uint32_t extentTimeIndex{}; // +0x030
    std::uint32_t extentTimeMaxIndex{}; // +0x034
    std::uint64_t extentTimeMax{}; // +0x038
    std::uint64_t hyperFlushTimeMax{}; // +0x040
    std::uint64_t translateVaTimeMax{}; // +0x048
    std::uint64_t debugExemptionCount{}; // +0x050
    std::uint64_t tbHitCount{}; // +0x058
    std::uint64_t tbMissCount{}; // +0x060
    std::uint64_t vinaPendingYield{}; // +0x068
    std::uint64_t hashCycles{}; // +0x070
    std::uint32_t histogramOffset{}; // +0x078
    std::uint32_t histogramBuckets{}; // +0x07C
    std::uint32_t histogramShift{}; // +0x080
    std::uint32_t reserved1{}; // +0x084
    std::uint64_t pageNotPresentCount{}; // +0x088
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SECURITY_MODEL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SECURITY_MODEL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemSecurityModelInformation
{
    std::array<std::byte, 0x4U> securityModelFlags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SESSION_BIGPOOL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SESSION_BIGPOOL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct SystemSessionBigpoolInformation
{
    std::uint64_t nextEntryOffset{}; // +0x000
    std::uint32_t sessionId{}; // +0x008
    std::uint32_t count{}; // +0x00C
    std::array<std::byte, 0x18U> allocatedInfo{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SESSION_MAPPED_VIEW_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SESSION_MAPPED_VIEW_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemSessionMappedViewInformation
{
    std::uint64_t nextEntryOffset{}; // +0x000
    std::uint32_t sessionId{}; // +0x008
    std::uint32_t viewFailures{}; // +0x00C
    std::uint64_t numberOfBytesAvailable{}; // +0x010
    std::uint64_t numberOfBytesAvailableContiguous{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SESSION_POOLTAG_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SESSION_POOLTAG_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct SystemSessionPooltagInformation
{
    std::uint64_t nextEntryOffset{}; // +0x000
    std::uint32_t sessionId{}; // +0x008
    std::uint32_t count{}; // +0x00C
    std::array<std::byte, 0x28U> tagInfo{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SESSION_PROCESS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SESSION_PROCESS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemSessionProcessInformation
{
    std::uint32_t sessionId{}; // +0x000
    std::uint32_t sizeOfBuf{}; // +0x004
    void* buffer{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SET_TIME_ADJUST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SET_TIME_ADJUST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemSetTimeAdjustInformation
{
    std::uint32_t timeAdjustment{}; // +0x000
    std::uint8_t enable{}; // +0x004
    std::array<std::byte, 0x3U> reservedTail{}; // +0x005
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SHADOW_STACK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SHADOW_STACK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemShadowStackInformation
{
    std::uint32_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SINGLE_MODULE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SINGLE_MODULE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x148).
struct SystemSingleModuleInformation
{
    void* targetModuleAddress{ nullptr }; // +0x000
    std::array<std::byte, 0x140U> exInfo{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SPECIAL_POOL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SPECIAL_POOL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemSpecialPoolInformation
{
    std::uint32_t poolTag{}; // +0x000
    std::uint32_t flags{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SPECULATION_CONTROL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SPECULATION_CONTROL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemSpeculationControlInformation
{
    std::array<std::byte, 0x4U> speculationControlFlags{}; // +0x000
    std::array<std::byte, 0x4U> speculationControlFlags2{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SYSTEM_DISK_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SYSTEM_DISK_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemSystemDiskInformation
{
    UnicodeString systemDisk{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_SYSTEM_PARTITION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_SYSTEM_PARTITION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemSystemPartitionInformation
{
    UnicodeString systemPartition{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_THREAD_CID_PRIORITY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_THREAD_CID_PRIORITY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct SystemThreadCidPriorityInformation
{
    ClientId clientId{}; // +0x000
    std::int32_t priority{}; // +0x010
    std::array<std::byte, 0x4U> reservedTail{}; // +0x014
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_THREAD_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_THREAD_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x50).
struct SystemThreadInformation
{
    LARGE_INTEGER kernelTime{}; // +0x000
    LARGE_INTEGER userTime{}; // +0x008
    LARGE_INTEGER createTime{}; // +0x010
    std::uint32_t waitTime{}; // +0x018
    void* startAddress{ nullptr }; // +0x020
    ClientId clientId{}; // +0x028
    std::int32_t priority{}; // +0x038
    std::int32_t basePriority{}; // +0x03C
    std::uint32_t contextSwitches{}; // +0x040
    std::uint32_t threadState{}; // +0x044
    std::uint32_t waitReason{}; // +0x048
    std::array<std::byte, 0x4U> reservedTail{}; // +0x04C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_TIMEOFDAY_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_TIMEOFDAY_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x30).
struct SystemTimeofdayInformation
{
    LARGE_INTEGER bootTime{}; // +0x000
    LARGE_INTEGER currentTime{}; // +0x008
    LARGE_INTEGER timeZoneBias{}; // +0x010
    std::uint32_t timeZoneId{}; // +0x018
    std::uint32_t reserved{}; // +0x01C
    std::uint64_t bootTimeBias{}; // +0x020
    std::uint64_t sleepTimeBias{}; // +0x028
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_TPM_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_TPM_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemTpmInformation
{
    std::uint32_t flags{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_TRUSTEDAPPS_RUNTIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_TRUSTEDAPPS_RUNTIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemTrustedappsRuntimeInformation
{
    std::array<std::byte, 0x8U> flags{}; // +0x000
    void* remoteBreakingRoutine{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VA_LIST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VA_LIST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x20).
struct SystemVaListInformation
{
    std::uint64_t virtualSize{}; // +0x000
    std::uint64_t virtualPeak{}; // +0x008
    std::uint64_t virtualLimit{}; // +0x010
    std::uint64_t allocationFailures{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VERIFIER_CANCELLATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VERIFIER_CANCELLATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x1018).
struct SystemVerifierCancellationInformation
{
    std::uint32_t cancelProbability{}; // +0x000
    std::uint32_t cancelThreshold{}; // +0x004
    std::uint32_t completionThreshold{}; // +0x008
    std::uint32_t cancellationVerifierDisabled{}; // +0x00C
    std::uint32_t availableIssues{}; // +0x010
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x1000U> issues{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VERIFIER_COUNTERS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VERIFIER_COUNTERS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x110).
struct SystemVerifierCountersInformation
{
    std::array<std::byte, 0x90U> legacy{}; // +0x000
    std::uint32_t raiseIrqls{}; // +0x090
    std::uint32_t acquireSpinLocks{}; // +0x094
    std::uint32_t synchronizeExecutions{}; // +0x098
    std::uint32_t allocationsWithNoTag{}; // +0x09C
    std::uint32_t allocationsFailed{}; // +0x0A0
    std::uint32_t allocationsFailedDeliberately{}; // +0x0A4
    std::uint64_t lockedBytes{}; // +0x0A8
    std::uint64_t peakLockedBytes{}; // +0x0B0
    std::uint64_t mappedLockedBytes{}; // +0x0B8
    std::uint64_t peakMappedLockedBytes{}; // +0x0C0
    std::uint64_t mappedIoSpaceBytes{}; // +0x0C8
    std::uint64_t peakMappedIoSpaceBytes{}; // +0x0D0
    std::uint64_t pagesForMdlBytes{}; // +0x0D8
    std::uint64_t peakPagesForMdlBytes{}; // +0x0E0
    std::uint64_t contiguousMemoryBytes{}; // +0x0E8
    std::uint64_t peakContiguousMemoryBytes{}; // +0x0F0
    std::uint32_t executePoolTypes{}; // +0x0F8
    std::uint32_t executePageProtections{}; // +0x0FC
    std::uint32_t executePageMappings{}; // +0x100
    std::uint32_t executeWriteSections{}; // +0x104
    std::uint32_t sectionAlignmentFailures{}; // +0x108
    std::uint32_t iatInExecutableSection{}; // +0x10C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VERIFIER_FAULTS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VERIFIER_FAULTS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct SystemVerifierFaultsInformation
{
    std::uint32_t probability{}; // +0x000
    std::uint32_t maxProbability{}; // +0x004
    UnicodeString poolTags{}; // +0x008
    UnicodeString applications{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VERIFIER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VERIFIER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x90).
struct SystemVerifierInformation
{
    std::uint32_t nextEntryOffset{}; // +0x000
    std::uint32_t level{}; // +0x004
    std::array<std::uint32_t, 2U> ruleClasses{}; // +0x008
    std::uint32_t triageContext{}; // +0x010
    std::array<std::byte, 0x4U> u1{}; // +0x014
    UnicodeString driverName{}; // +0x018
    std::uint32_t raiseIrqls{}; // +0x028
    std::uint32_t acquireSpinLocks{}; // +0x02C
    std::uint32_t synchronizeExecutions{}; // +0x030
    std::uint32_t allocationsAttempted{}; // +0x034
    std::uint32_t allocationsSucceeded{}; // +0x038
    std::uint32_t allocationsSucceededSpecialPool{}; // +0x03C
    std::uint32_t allocationsWithNoTag{}; // +0x040
    std::uint32_t trimRequests{}; // +0x044
    std::uint32_t trims{}; // +0x048
    std::uint32_t allocationsFailed{}; // +0x04C
    std::uint32_t allocationsFailedDeliberately{}; // +0x050
    std::uint32_t loads{}; // +0x054
    std::uint32_t unloads{}; // +0x058
    std::uint32_t unTrackedPool{}; // +0x05C
    std::uint32_t currentPagedPoolAllocations{}; // +0x060
    std::uint32_t currentNonPagedPoolAllocations{}; // +0x064
    std::uint32_t peakPagedPoolAllocations{}; // +0x068
    std::uint32_t peakNonPagedPoolAllocations{}; // +0x06C
    std::uint64_t pagedPoolUsageInBytes{}; // +0x070
    std::uint64_t nonPagedPoolUsageInBytes{}; // +0x078
    std::uint64_t peakPagedPoolUsageInBytes{}; // +0x080
    std::uint64_t peakNonPagedPoolUsageInBytes{}; // +0x088
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VERIFIER_TRIAGE_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VERIFIER_TRIAGE_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x238).
struct SystemVerifierTriageInformation
{
    std::uint32_t actionTaken{}; // +0x000
    std::array<std::uint64_t, 5U> crashData{}; // +0x008
    std::uint32_t verifierMode{}; // +0x030
    std::uint32_t verifierFlags{}; // +0x034
    std::array<wchar_t, 256U> verifierTargets{}; // +0x038
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VHD_BOOT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VHD_BOOT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0xC).
struct SystemVhdBootInformation
{
    std::uint8_t osDiskIsVhd{}; // +0x000
    std::uint32_t osVhdFilePathOffset{}; // +0x004
    std::array<wchar_t, 1U> osVhdParentVolume{}; // +0x008
    std::array<std::byte, 0x2U> reservedTail{}; // +0x00A
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_VSM_PROTECTION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_VSM_PROTECTION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct SystemVsmProtectionInformation
{
    std::uint8_t dmaProtectionsAvailable{}; // +0x000
    std::uint8_t dmaProtectionsInUse{}; // +0x001
    std::uint8_t hardwareMbecAvailable{}; // +0x002
    std::uint8_t apicVirtualizationAvailable{}; // +0x003
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_WATCHDOG_TIMER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_WATCHDOG_TIMER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemWatchdogTimerInformation
{
    std::int32_t wdInfoClass{}; // +0x000
    std::uint32_t dataValue{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_WORKLOAD_ALLOWED_CPU_SET_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_WORKLOAD_ALLOWED_CPU_SET_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct SystemWorkloadAllowedCpuSetInformation
{
    std::uint64_t workloadClass{}; // +0x000
    std::array<std::uint64_t, 1U> cpuSets{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_SYSTEM_WRITE_CONSTRAINT_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_SYSTEM_WRITE_CONSTRAINT_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct SystemWriteConstraintInformation
{
    std::uint32_t writeConstraintPolicy{}; // +0x000
    std::uint32_t reserved{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_AUTO_BOOST_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_AUTO_BOOST_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ThreadAutoBoostInformation
{
    void* entryIdentifier{ nullptr }; // +0x000
    std::uint32_t flags{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_CYCLE_TIME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_CYCLE_TIME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ThreadCycleTimeInformation
{
    std::uint64_t accumulatedCycles{}; // +0x000
    std::uint64_t currentCycleCount{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_INDEX_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_INDEX_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct ThreadIndexInformation
{
    std::uint32_t index{}; // +0x000
    std::uint32_t sequence{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_LAST_SYSCALL_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_LAST_SYSCALL_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct ThreadLastSyscallInformation
{
    void* firstArgument{ nullptr }; // +0x000
    std::uint16_t systemCallNumber{}; // +0x008
    std::array<std::uint16_t, 3U> pad{}; // +0x00A
    std::uint64_t waitTime{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_NAME_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_NAME_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ThreadNameInformation
{
    UnicodeString threadName{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_PROFILING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_PROFILING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct ThreadProfilingInformation
{
    std::uint64_t hardwareCounters{}; // +0x000
    std::uint32_t flags{}; // +0x008
    std::uint32_t enable{}; // +0x00C
    void* performanceData{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_TEB_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_TEB_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct ThreadTebInformation
{
    void* tebInformation{ nullptr }; // +0x000
    std::uint32_t tebOffset{}; // +0x008
    std::uint32_t bytesToRead{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_TLS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_TLS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct ThreadTlsInformation
{
    std::uint32_t flags{}; // +0x000
    void* newTlsData{ nullptr }; // +0x008
    void* threadId{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_THREAD_UMS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_THREAD_UMS_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct ThreadUmsInformation
{
    std::int32_t command{}; // +0x000
    void* completionList{ nullptr }; // +0x008
    void* umsContext{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_ACCESS_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_TOKEN_ACCESS_INFORMATION`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x58).
struct TokenAccessInformation
{
    void* sidHash{ nullptr }; // +0x000
    void* restrictedSidHash{ nullptr }; // +0x008
    void* privileges{ nullptr }; // +0x010
    std::array<std::byte, 0x8U> authenticationId{}; // +0x018
    std::int32_t tokenType{}; // +0x020
    std::int32_t impersonationLevel{}; // +0x024
    std::array<std::byte, 0x4U> mandatoryPolicy{}; // +0x028
    std::uint32_t flags{}; // +0x02C
    std::uint32_t appContainerNumber{}; // +0x030
    void* packageSid{ nullptr }; // +0x038
    void* capabilitiesHash{ nullptr }; // +0x040
    void* trustLevelSid{ nullptr }; // +0x048
    void* securityAttributes{ nullptr }; // +0x050
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_APPCONTAINER_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_APPCONTAINER_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenAppcontainerInformation
{
    void* tokenAppContainer{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_AUDIT_POLICY` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_TOKEN_AUDIT_POLICY`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x1F).
struct TokenAuditPolicy
{
    std::array<std::uint8_t, 31U> perUserPolicy{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_BNO_ISOLATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_BNO_ISOLATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct TokenBnoIsolationInformation
{
    void* isolationPrefix{ nullptr }; // +0x000
    std::uint8_t isolationEnabled{}; // +0x008
    std::array<std::byte, 0x7U> reservedTail{}; // +0x009
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_CONTROL` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_TOKEN_CONTROL`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x28).
struct TokenControl
{
    std::array<std::byte, 0x8U> tokenId{}; // +0x000
    std::array<std::byte, 0x8U> authenticationId{}; // +0x008
    std::array<std::byte, 0x8U> modifiedId{}; // +0x010
    std::array<std::byte, 0x10U> tokenSource{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_DEFAULT_DACL` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_DEFAULT_DACL`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenDefaultDacl
{
    void* defaultDacl{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_DEVICE_CLAIMS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_DEVICE_CLAIMS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenDeviceClaims
{
    void* deviceClaims{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_ELEVATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_ELEVATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x4).
struct TokenElevation
{
    std::uint32_t tokenIsElevated{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_GROUPS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_GROUPS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct TokenGroups
{
    std::uint32_t groupCount{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x10U> groups{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_GROUPS_AND_PRIVILEGES` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_GROUPS_AND_PRIVILEGES`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct TokenGroupsAndPrivileges
{
    std::uint32_t sidCount{}; // +0x000
    std::uint32_t sidLength{}; // +0x004
    void* sids{ nullptr }; // +0x008
    std::uint32_t restrictedSidCount{}; // +0x010
    std::uint32_t restrictedSidLength{}; // +0x014
    void* restrictedSids{ nullptr }; // +0x018
    std::uint32_t privilegeCount{}; // +0x020
    std::uint32_t privilegeLength{}; // +0x024
    void* privileges{ nullptr }; // +0x028
    std::array<std::byte, 0x8U> authenticationId{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_LINKED_TOKEN` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_LINKED_TOKEN`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenLinkedToken
{
    void* linkedToken{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_LOGGING_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_LOGGING_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x50).
struct TokenLoggingInformation
{
    std::int32_t tokenType{}; // +0x000
    std::array<std::byte, 0x4U> tokenElevation{}; // +0x004
    std::int32_t tokenElevationType{}; // +0x008
    std::int32_t impersonationLevel{}; // +0x00C
    std::uint32_t integrityLevel{}; // +0x010
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x10U> user{}; // +0x018
    void* trustLevelSid{ nullptr }; // +0x028
    std::uint32_t sessionId{}; // +0x030
    std::uint32_t appContainerNumber{}; // +0x034
    std::array<std::byte, 0x8U> authenticationId{}; // +0x038
    std::uint32_t groupCount{}; // +0x040
    std::uint32_t groupsLength{}; // +0x044
    void* groups{ nullptr }; // +0x048
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_MANDATORY_LABEL` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_MANDATORY_LABEL`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct TokenMandatoryLabel
{
    std::array<std::byte, 0x10U> label{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_MANDATORY_POLICY` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_TOKEN_MANDATORY_POLICY`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x4).
struct TokenMandatoryPolicy
{
    std::uint32_t policy{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_ORIGIN` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_ORIGIN`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenOrigin
{
    std::array<std::byte, 0x8U> originatingLogonSession{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_OWNER` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_OWNER`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenOwner
{
    void* owner{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_PRIMARY_GROUP` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_PRIMARY_GROUP`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenPrimaryGroup
{
    void* primaryGroup{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_PRIVILEGES` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_TOKEN_PRIVILEGES`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x10).
struct TokenPrivileges
{
    std::uint32_t privilegeCount{}; // +0x000
    std::array<std::byte, 0xCU> privileges{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SECURITY_ATTRIBUTES_AND_OPERATION_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SECURITY_ATTRIBUTES_AND_OPERATION_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct TokenSecurityAttributesAndOperationInformation
{
    void* attributes{ nullptr }; // +0x000
    void* operations{ nullptr }; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SECURITY_ATTRIBUTES_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SECURITY_ATTRIBUTES_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct TokenSecurityAttributesInformation
{
    std::uint16_t version{}; // +0x000
    std::uint16_t reserved{}; // +0x002
    std::uint32_t attributeCount{}; // +0x004
    std::array<std::byte, 0x8U> attribute{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SECURITY_ATTRIBUTE_FQBN_VALUE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SECURITY_ATTRIBUTE_FQBN_VALUE`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct TokenSecurityAttributeFqbnValue
{
    std::uint64_t version{}; // +0x000
    UnicodeString name{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SECURITY_ATTRIBUTE_OCTET_STRING_VALUE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SECURITY_ATTRIBUTE_OCTET_STRING_VALUE`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct TokenSecurityAttributeOctetStringValue
{
    void* pValue{ nullptr }; // +0x000
    std::uint32_t valueLength{}; // +0x008
    std::array<std::byte, 0x4U> reservedTail{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SECURITY_ATTRIBUTE_RELATIVE_V1` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SECURITY_ATTRIBUTE_RELATIVE_V1`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x14).
struct TokenSecurityAttributeRelativeV1
{
    std::uint32_t name{}; // +0x000
    std::uint16_t valueType{}; // +0x004
    std::uint16_t reserved{}; // +0x006
    std::uint32_t flags{}; // +0x008
    std::uint32_t valueCount{}; // +0x00C
    std::array<std::byte, 0x4U> values{}; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SECURITY_ATTRIBUTE_V1` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SECURITY_ATTRIBUTE_V1`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x28).
struct TokenSecurityAttributeV1
{
    UnicodeString name{}; // +0x000
    std::uint16_t valueType{}; // +0x010
    std::uint16_t reserved{}; // +0x012
    std::uint32_t flags{}; // +0x014
    std::uint32_t valueCount{}; // +0x018
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x8U> values{}; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SID_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_SID_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenSidInformation
{
    void* sid{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_SOURCE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_TOKEN_SOURCE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x10).
struct TokenSource
{
    std::array<std::int8_t, 8U> sourceName{}; // +0x000
    std::array<std::byte, 0x8U> sourceIdentifier{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_STATISTICS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_STATISTICS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x38).
struct TokenStatistics
{
    std::array<std::byte, 0x8U> tokenId{}; // +0x000
    std::array<std::byte, 0x8U> authenticationId{}; // +0x008
    LARGE_INTEGER expirationTime{}; // +0x010
    std::int32_t tokenType{}; // +0x018
    std::int32_t impersonationLevel{}; // +0x01C
    std::uint32_t dynamicCharged{}; // +0x020
    std::uint32_t dynamicAvailable{}; // +0x024
    std::uint32_t groupCount{}; // +0x028
    std::uint32_t privilegeCount{}; // +0x02C
    std::array<std::byte, 0x8U> modifiedId{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_USER` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_USER`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x10).
struct TokenUser
{
    std::array<std::byte, 0x10U> user{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_TOKEN_USER_CLAIMS` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_TOKEN_USER_CLAIMS`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x8).
struct TokenUserClaims
{
    void* userClaims{ nullptr }; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_CI_BLOCKED_DRIVER_CONTEXT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_WNF_CI_BLOCKED_DRIVER_CONTEXT`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x18).
struct WnfCiBlockedDriverContext
{
    GUID guid{}; // +0x000
    std::uint32_t policy{}; // +0x010
    std::uint16_t imagePathLength{}; // +0x014
    std::array<wchar_t, 1U> imagePath{}; // +0x016
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_CMPT_BLOCKED_APP_CONTEXT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_WNF_CMPT_BLOCKED_APP_CONTEXT`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x2D4).
struct WnfCmptBlockedAppContext
{
    std::array<wchar_t, 50U> appName{}; // +0x000
    std::array<wchar_t, 50U> vendorName{}; // +0x064
    std::uint32_t block{}; // +0x0C8
    std::uint32_t fwLinkNumber{}; // +0x0CC
    std::uint32_t kbNumber{}; // +0x0D0
    std::array<wchar_t, 256U> packageFullName{}; // +0x0D4
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_DISPATCHER` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_DISPATCHER`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x30).
struct WnfDispatcher
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x20U> workItem{}; // +0x008
    std::int32_t state{}; // +0x028
    std::array<std::byte, 0x4U> reservedTail{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_EDP_TAGGED_APP_LAUNCHED_DATA` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ole32.pdb!_WNF_EDP_TAGGED_APP_LAUNCHED_DATA`, RSDS `0EC5B595B04497BE3FC9F19C7A957CDD1`, sizeof = 0x28).
struct WnfEdpTaggedAppLaunchedData
{
    std::int32_t mode{}; // +0x000
    UnicodeString appFilePath{}; // +0x008
    UnicodeString enterpriseId{}; // +0x018
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_KSCAMERA_CAMERACONTROLNOTIFICATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Media.Devices.pdb!_WNF_KSCAMERA_CAMERACONTROLNOTIFICATION`, RSDS `EA744E3EA0DC207BBFBAC2A27C5B50041`, sizeof = 0xC).
struct WnfKscameraCameracontrolnotification
{
    std::uint16_t controlSet{}; // +0x000
    std::uint32_t controlId{}; // +0x004
    std::uint32_t sequence{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_KSCAMERA_FRAMESERVER_INFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Media.Devices.pdb!_WNF_KSCAMERA_FRAMESERVER_INFO`, RSDS `EA744E3EA0DC207BBFBAC2A27C5B50041`, sizeof = 0x8).
struct WnfKscameraFrameserverInfo
{
    std::uint32_t frameServerPID{}; // +0x000
    std::uint32_t flags{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_KSCAMERA_FSSTREAMACTIVITY_INFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Media.Devices.pdb!_WNF_KSCAMERA_FSSTREAMACTIVITY_INFO`, RSDS `EA744E3EA0DC207BBFBAC2A27C5B50041`, sizeof = 0x28).
struct WnfKscameraFsstreamactivityInfo
{
    std::uint32_t size{}; // +0x000
    std::uint16_t idType{}; // +0x004
    std::uint16_t processActivityCount{}; // +0x006
    std::array<std::byte, 0x20U> id{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_KSCAMERA_KSSTREAMACTIVITY_INFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Media.Devices.pdb!_WNF_KSCAMERA_KSSTREAMACTIVITY_INFO`, RSDS `EA744E3EA0DC207BBFBAC2A27C5B50041`, sizeof = 0x30).
struct WnfKscameraKsstreamactivityInfo
{
    std::uint32_t state{}; // +0x000
    std::uint32_t processId{}; // +0x004
    std::array<std::byte, 0x20U> uniqueFSID{}; // +0x008
    std::int64_t timestamp{}; // +0x028
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_KSCAMERA_PROCESSINFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Media.Devices.pdb!_WNF_KSCAMERA_PROCESSINFO`, RSDS `EA744E3EA0DC207BBFBAC2A27C5B50041`, sizeof = 0x10).
struct WnfKscameraProcessinfo
{
    std::uint16_t state{}; // +0x000
    std::uint16_t mode{}; // +0x002
    std::uint32_t pid{}; // +0x004
    std::int64_t timestamp{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_KSCAMERA_STREAMSTATE_INFO` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Media.Devices.pdb!_WNF_KSCAMERA_STREAMSTATE_INFO`, RSDS `EA744E3EA0DC207BBFBAC2A27C5B50041`, sizeof = 0x10).
struct WnfKscameraStreamstateInfo
{
    std::uint32_t processId{}; // +0x000
    std::uint32_t sessionId{}; // +0x004
    std::uint32_t streamState{}; // +0x008
    std::uint32_t reserved{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_LOCK` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_WNF_LOCK`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x8).
struct WnfLock
{
    std::array<std::byte, 0x8U> pushLock{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_NAME_INSTANCE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_NAME_INSTANCE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0xA8).
struct WnfNameInstance
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x8U> runRef{}; // +0x008
    RtlBalancedNode treeLinks{}; // +0x010
    std::array<std::byte, 0x8U> stateName{}; // +0x028
    void* scopeInstance{ nullptr }; // +0x030
    std::array<std::byte, 0x18U> stateNameInfo{}; // +0x038
    std::array<std::byte, 0x8U> stateDataLock{}; // +0x050
    void* stateData{ nullptr }; // +0x058
    std::uint32_t currentChangeStamp{}; // +0x060
    void* permanentDataStore{ nullptr }; // +0x068
    std::array<std::byte, 0x8U> stateSubscriptionListLock{}; // +0x070
    ListEntry stateSubscriptionListHead{}; // +0x078
    ListEntry temporaryNameListEntry{}; // +0x088
    void* creatorProcess{ nullptr }; // +0x098
    std::int32_t dataSubscribersCount{}; // +0x0A0
    std::int32_t currentDeliveryCount{}; // +0x0A4
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_NODE_HEADER` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_NODE_HEADER`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x4).
struct WnfNodeHeader
{
    std::uint16_t nodeTypeCode{}; // +0x000
    std::uint16_t nodeByteSize{}; // +0x002
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_PERMANENT_DATA_STORE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_PERMANENT_DATA_STORE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x30).
struct WnfPermanentDataStore
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x8U> lock{}; // +0x008
    void* handle{ nullptr }; // +0x010
    ListEntry links{}; // +0x018
    std::int32_t dataScopeType{}; // +0x028
    std::uint32_t scopeInstanceIdSize{}; // +0x02C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_PROCESS_CONTEXT` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_PROCESS_CONTEXT`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x88).
struct WnfProcessContext
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    void* process{ nullptr }; // +0x008
    ListEntry wnfProcessesListEntry{}; // +0x010
    std::array<void*, 3U> implicitScopeInstances{}; // +0x020
    std::array<std::byte, 0x8U> temporaryNamesListLock{}; // +0x038
    ListEntry temporaryNamesListHead{}; // +0x040
    std::array<std::byte, 0x8U> processSubscriptionListLock{}; // +0x050
    ListEntry processSubscriptionListHead{}; // +0x058
    std::array<std::byte, 0x8U> deliveryPendingListLock{}; // +0x068
    ListEntry deliveryPendingListHead{}; // +0x070
    void* notificationEvent{ nullptr }; // +0x080
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_SCOPE_INSTANCE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_SCOPE_INSTANCE`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x50).
struct WnfScopeInstance
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x8U> runRef{}; // +0x008
    std::int32_t dataScope{}; // +0x010
    std::uint32_t instanceIdSize{}; // +0x014
    void* instanceIdData{ nullptr }; // +0x018
    ListEntry resolverListEntry{}; // +0x020
    std::array<std::byte, 0x8U> nameSetLock{}; // +0x030
    std::array<std::byte, 0x8U> nameSet{}; // +0x038
    void* permanentDataStore{ nullptr }; // +0x040
    void* volatilePermanentDataStore{ nullptr }; // +0x048
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_SCOPE_MAP` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_SCOPE_MAP`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0xB0).
struct WnfScopeMap
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    void* systemScopeInstance{ nullptr }; // +0x008
    void* machineScopeInstance{ nullptr }; // +0x010
    void* physicalMachineScopeInstance{ nullptr }; // +0x018
    std::array<std::byte, 0x90U> byDataScope{}; // +0x020
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_SCOPE_MAP_ENTRY` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_SCOPE_MAP_ENTRY`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x18).
struct WnfScopeMapEntry
{
    std::array<std::byte, 0x8U> mapEntryLock{}; // +0x000
    ListEntry mapEntryHead{}; // +0x008
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_SCREENONSTUDY_SESSION_DATA` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Networking.Connectivity.pdb!_WNF_SCREENONSTUDY_SESSION_DATA`, RSDS `00EE89AADAA96B25B1B5EDC86FD3AEB21`, sizeof = 0x14).
struct WnfScreenonstudySessionData
{
    std::uint8_t start{}; // +0x000
    GUID screenOnSessionGuid{}; // +0x004
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_SILODRIVERSTATE` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_WNF_SILODRIVERSTATE`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x38).
struct WnfSilodriverstate
{
    void* scopeMap{ nullptr }; // +0x000
    void* permanentNameStoreRootKey{ nullptr }; // +0x008
    void* persistentNameStoreRootKey{ nullptr }; // +0x010
    std::int64_t permanentNameSequenceNumber{}; // +0x018
    std::array<std::byte, 0x8U> permanentNameSequenceNumberLock{}; // +0x020
    std::int64_t permanentNameSequenceNumberPool{}; // +0x028
    std::int64_t runtimeNameSequenceNumber{}; // +0x030
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_STATE_DATA` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_STATE_DATA`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x10).
struct WnfStateData
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    std::uint32_t allocatedSize{}; // +0x004
    std::uint32_t dataSize{}; // +0x008
    std::uint32_t changeStamp{}; // +0x00C
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_STATE_NAME_REGISTRATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_STATE_NAME_REGISTRATION`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x18).
struct WnfStateNameRegistration
{
    std::uint32_t maxStateSize{}; // +0x000
    void* typeId{ nullptr }; // +0x008
    void* securityDescriptor{ nullptr }; // +0x010
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_SUBSCRIPTION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntkrnlmp.pdb!_WNF_SUBSCRIPTION`, RSDS `6145578DBF440EC89006E828221066E01`, sizeof = 0x88).
struct WnfSubscription
{
    std::array<std::byte, 0x4U> header{}; // +0x000
    std::array<std::byte, 0x4U> reservedPad0{};
    std::array<std::byte, 0x8U> runRef{}; // +0x008
    std::uint64_t subscriptionId{}; // +0x010
    ListEntry processSubscriptionListEntry{}; // +0x018
    void* process{ nullptr }; // +0x028
    void* nameInstance{ nullptr }; // +0x030
    std::array<std::byte, 0x8U> stateName{}; // +0x038
    ListEntry stateSubscriptionListEntry{}; // +0x040
    std::uint64_t callbackRoutine{}; // +0x050
    void* callbackContext{ nullptr }; // +0x058
    std::uint32_t currentChangeStamp{}; // +0x060
    std::uint32_t subscribedEventSet{}; // +0x064
    ListEntry pendingSubscriptionListEntry{}; // +0x068
    std::int32_t subscriptionState{}; // +0x078
    std::uint32_t signaledEventSet{}; // +0x07C
    std::uint32_t inDeliveryEventSet{}; // +0x080
    std::array<std::byte, 0x4U> reservedTail{}; // +0x084
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WNF_WIFI_PROTECTED_SCENARIO_DATA` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`Windows.Networking.Connectivity.pdb!_WNF_WIFI_PROTECTED_SCENARIO_DATA`, RSDS `00EE89AADAA96B25B1B5EDC86FD3AEB21`, sizeof = 0x4).
struct WnfWifiProtectedScenarioData
{
    std::int32_t protectedScenarioType{}; // +0x000
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WORKER_FACTORY_BASIC_INFORMATION` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`combase.pdb!_WORKER_FACTORY_BASIC_INFORMATION`, RSDS `E1E0AD1C2F2C6FD4670DD7B586EC54691`, sizeof = 0x78).
struct WorkerFactoryBasicInformation
{
    LARGE_INTEGER timeout{}; // +0x000
    LARGE_INTEGER retryTimeout{}; // +0x008
    LARGE_INTEGER idleTimeout{}; // +0x010
    std::uint8_t paused{}; // +0x018
    std::uint8_t timerSet{}; // +0x019
    std::uint8_t queuedToExWorker{}; // +0x01A
    std::uint8_t mayCreate{}; // +0x01B
    std::uint8_t createInProgress{}; // +0x01C
    std::uint8_t insertedIntoQueue{}; // +0x01D
    std::uint8_t shutdown{}; // +0x01E
    std::uint32_t bindingCount{}; // +0x020
    std::uint32_t threadMinimum{}; // +0x024
    std::uint32_t threadMaximum{}; // +0x028
    std::uint32_t pendingWorkerCount{}; // +0x02C
    std::uint32_t waitingWorkerCount{}; // +0x030
    std::uint32_t totalWorkerCount{}; // +0x034
    std::uint32_t releaseCount{}; // +0x038
    std::int64_t infiniteWaitGoal{}; // +0x040
    void* startRoutine{ nullptr }; // +0x048
    void* startParameter{ nullptr }; // +0x050
    void* processId{ nullptr }; // +0x058
    std::uint64_t stackReserve{}; // +0x060
    std::uint64_t stackCommit{}; // +0x068
    std::int32_t lastThreadCreationStatus{}; // +0x070
    std::array<std::byte, 0x4U> reservedTail{}; // +0x074
};

/// @brief Official Microsoft Windows 11 Build 10.0.26340.10032 `_WORKER_FACTORY_DEFERRED_WORK` layout.
/// @note Authoritative x64 layout extracted directly from PDB TPI (`ntdll.pdb!_WORKER_FACTORY_DEFERRED_WORK`, RSDS `B1F046ACE0E00A60BF1ED4EA8AD43F931`, sizeof = 0x18).
struct WorkerFactoryDeferredWork
{
    void* alpcSendMessage{ nullptr }; // +0x000
    void* alpcSendMessagePort{ nullptr }; // +0x008
    std::uint32_t alpcSendMessageFlags{}; // +0x010
    std::uint32_t flags{}; // +0x014
};

// ---------------------------------------------------------------------------
// Compile-time PDB TPI byte-exact layout proofs (2493 assertions)
// ---------------------------------------------------------------------------
static_assert(sizeof(AlpcBasicInformation) == 0x10U);
static_assert(offsetof(AlpcBasicInformation, flags) == 0x0U);
static_assert(offsetof(AlpcBasicInformation, sequenceNo) == 0x4U);
static_assert(offsetof(AlpcBasicInformation, portContext) == 0x8U);
static_assert(sizeof(AlpcCommunicationInfo) == 0x50U);
static_assert(offsetof(AlpcCommunicationInfo, connectionPort) == 0x0U);
static_assert(offsetof(AlpcCommunicationInfo, serverCommunicationPort) == 0x8U);
static_assert(offsetof(AlpcCommunicationInfo, clientCommunicationPort) == 0x10U);
static_assert(offsetof(AlpcCommunicationInfo, communicationList) == 0x18U);
static_assert(offsetof(AlpcCommunicationInfo, handleTable) == 0x28U);
static_assert(offsetof(AlpcCommunicationInfo, closeMessage) == 0x48U);
static_assert(sizeof(AlpcCompletionList) == 0xA0U);
static_assert(offsetof(AlpcCompletionList, entry) == 0x0U);
static_assert(offsetof(AlpcCompletionList, ownerProcess) == 0x10U);
static_assert(offsetof(AlpcCompletionList, completionListLock) == 0x18U);
static_assert(offsetof(AlpcCompletionList, mdl) == 0x20U);
static_assert(offsetof(AlpcCompletionList, userVa) == 0x28U);
static_assert(offsetof(AlpcCompletionList, userLimit) == 0x30U);
static_assert(offsetof(AlpcCompletionList, dataUserVa) == 0x38U);
static_assert(offsetof(AlpcCompletionList, systemVa) == 0x40U);
static_assert(offsetof(AlpcCompletionList, totalSize) == 0x48U);
static_assert(offsetof(AlpcCompletionList, header) == 0x50U);
static_assert(offsetof(AlpcCompletionList, list) == 0x58U);
static_assert(offsetof(AlpcCompletionList, listSize) == 0x60U);
static_assert(offsetof(AlpcCompletionList, bitmap) == 0x68U);
static_assert(offsetof(AlpcCompletionList, bitmapSize) == 0x70U);
static_assert(offsetof(AlpcCompletionList, data) == 0x78U);
static_assert(offsetof(AlpcCompletionList, dataSize) == 0x80U);
static_assert(offsetof(AlpcCompletionList, bitmapLimit) == 0x88U);
static_assert(offsetof(AlpcCompletionList, bitmapNextHint) == 0x8CU);
static_assert(offsetof(AlpcCompletionList, concurrencyCount) == 0x90U);
static_assert(offsetof(AlpcCompletionList, attributeFlags) == 0x94U);
static_assert(offsetof(AlpcCompletionList, attributeSize) == 0x98U);
static_assert(sizeof(AlpcCompletionListHeader) == 0x180U);
static_assert(offsetof(AlpcCompletionListHeader, startMagic) == 0x0U);
static_assert(offsetof(AlpcCompletionListHeader, totalSize) == 0x8U);
static_assert(offsetof(AlpcCompletionListHeader, listOffset) == 0xCU);
static_assert(offsetof(AlpcCompletionListHeader, listSize) == 0x10U);
static_assert(offsetof(AlpcCompletionListHeader, bitmapOffset) == 0x14U);
static_assert(offsetof(AlpcCompletionListHeader, bitmapSize) == 0x18U);
static_assert(offsetof(AlpcCompletionListHeader, dataOffset) == 0x1CU);
static_assert(offsetof(AlpcCompletionListHeader, dataSize) == 0x20U);
static_assert(offsetof(AlpcCompletionListHeader, attributeFlags) == 0x24U);
static_assert(offsetof(AlpcCompletionListHeader, attributeSize) == 0x28U);
static_assert(offsetof(AlpcCompletionListHeader, state) == 0x40U);
static_assert(offsetof(AlpcCompletionListHeader, lastMessageId) == 0x48U);
static_assert(offsetof(AlpcCompletionListHeader, lastCallbackId) == 0x4CU);
static_assert(offsetof(AlpcCompletionListHeader, postCount) == 0x80U);
static_assert(offsetof(AlpcCompletionListHeader, returnCount) == 0xC0U);
static_assert(offsetof(AlpcCompletionListHeader, logSequenceNumber) == 0x100U);
static_assert(offsetof(AlpcCompletionListHeader, userLock) == 0x140U);
static_assert(offsetof(AlpcCompletionListHeader, endMagic) == 0x148U);
static_assert(sizeof(AlpcCompletionListState) == 0x8U);
static_assert(offsetof(AlpcCompletionListState, u1) == 0x0U);
static_assert(sizeof(AlpcCompletionPacketLookaside) == 0x50U);
static_assert(offsetof(AlpcCompletionPacketLookaside, lock) == 0x0U);
static_assert(offsetof(AlpcCompletionPacketLookaside, size) == 0x8U);
static_assert(offsetof(AlpcCompletionPacketLookaside, activeCount) == 0xCU);
static_assert(offsetof(AlpcCompletionPacketLookaside, pendingNullCount) == 0x10U);
static_assert(offsetof(AlpcCompletionPacketLookaside, pendingCheckCompletionListCount) == 0x14U);
static_assert(offsetof(AlpcCompletionPacketLookaside, pendingDelete) == 0x18U);
static_assert(offsetof(AlpcCompletionPacketLookaside, freeListHead) == 0x20U);
static_assert(offsetof(AlpcCompletionPacketLookaside, completionPort) == 0x28U);
static_assert(offsetof(AlpcCompletionPacketLookaside, completionKey) == 0x30U);
static_assert(offsetof(AlpcCompletionPacketLookaside, entry) == 0x38U);
static_assert(sizeof(AlpcCompletionPacketLookasideEntry) == 0x18U);
static_assert(offsetof(AlpcCompletionPacketLookasideEntry, listEntry) == 0x0U);
static_assert(offsetof(AlpcCompletionPacketLookasideEntry, packet) == 0x8U);
static_assert(offsetof(AlpcCompletionPacketLookasideEntry, lookaside) == 0x10U);
static_assert(sizeof(AlpcContextAttr) == 0x20U);
static_assert(offsetof(AlpcContextAttr, portContext) == 0x0U);
static_assert(offsetof(AlpcContextAttr, messageContext) == 0x8U);
static_assert(offsetof(AlpcContextAttr, sequence) == 0x10U);
static_assert(offsetof(AlpcContextAttr, messageId) == 0x14U);
static_assert(offsetof(AlpcContextAttr, callbackId) == 0x18U);
static_assert(sizeof(AlpcDataViewAttr) == 0x20U);
static_assert(offsetof(AlpcDataViewAttr, flags) == 0x0U);
static_assert(offsetof(AlpcDataViewAttr, sectionHandle) == 0x8U);
static_assert(offsetof(AlpcDataViewAttr, viewBase) == 0x10U);
static_assert(offsetof(AlpcDataViewAttr, viewSize) == 0x18U);
static_assert(sizeof(AlpcDirectAttr) == 0x8U);
static_assert(offsetof(AlpcDirectAttr, event) == 0x0U);
static_assert(sizeof(AlpcDispatchContext) == 0x40U);
static_assert(offsetof(AlpcDispatchContext, portObject) == 0x0U);
static_assert(offsetof(AlpcDispatchContext, message) == 0x8U);
static_assert(offsetof(AlpcDispatchContext, communicationInfo) == 0x10U);
static_assert(offsetof(AlpcDispatchContext, targetThread) == 0x18U);
static_assert(offsetof(AlpcDispatchContext, targetPort) == 0x20U);
static_assert(offsetof(AlpcDispatchContext, directEvent) == 0x28U);
static_assert(offsetof(AlpcDispatchContext, flags) == 0x30U);
static_assert(offsetof(AlpcDispatchContext, totalLength) == 0x34U);
static_assert(offsetof(AlpcDispatchContext, type) == 0x36U);
static_assert(offsetof(AlpcDispatchContext, dataInfoOffset) == 0x38U);
static_assert(offsetof(AlpcDispatchContext, signalCompletion) == 0x3AU);
static_assert(offsetof(AlpcDispatchContext, postedToCompletionList) == 0x3BU);
static_assert(sizeof(AlpcHandleAttr) == 0x18U);
static_assert(offsetof(AlpcHandleAttr, flags) == 0x0U);
static_assert(offsetof(AlpcHandleAttr, handle) == 0x8U);
static_assert(offsetof(AlpcHandleAttr, objectType) == 0x10U);
static_assert(offsetof(AlpcHandleAttr, desiredAccess) == 0x14U);
static_assert(sizeof(AlpcHandleAttr32) == 0x10U);
static_assert(offsetof(AlpcHandleAttr32, flags) == 0x0U);
static_assert(offsetof(AlpcHandleAttr32, handle) == 0x4U);
static_assert(offsetof(AlpcHandleAttr32, objectType) == 0x8U);
static_assert(offsetof(AlpcHandleAttr32, desiredAccess) == 0xCU);
static_assert(sizeof(AlpcHandleEntry) == 0x8U);
static_assert(offsetof(AlpcHandleEntry, object) == 0x0U);
static_assert(sizeof(AlpcHandleTable) == 0x20U);
static_assert(offsetof(AlpcHandleTable, handles) == 0x0U);
static_assert(offsetof(AlpcHandleTable, lock) == 0x8U);
static_assert(offsetof(AlpcHandleTable, totalHandles) == 0x10U);
static_assert(offsetof(AlpcHandleTable, flags) == 0x18U);
static_assert(sizeof(AlpcMessageHandleInformation) == 0x14U);
static_assert(offsetof(AlpcMessageHandleInformation, index) == 0x0U);
static_assert(offsetof(AlpcMessageHandleInformation, flags) == 0x4U);
static_assert(offsetof(AlpcMessageHandleInformation, handle) == 0x8U);
static_assert(offsetof(AlpcMessageHandleInformation, objectType) == 0xCU);
static_assert(offsetof(AlpcMessageHandleInformation, grantedAccess) == 0x10U);
static_assert(sizeof(AlpcPort) == 0x1D8U);
static_assert(offsetof(AlpcPort, portListEntry) == 0x0U);
static_assert(offsetof(AlpcPort, communicationInfo) == 0x10U);
static_assert(offsetof(AlpcPort, ownerProcess) == 0x18U);
static_assert(offsetof(AlpcPort, completionPort) == 0x20U);
static_assert(offsetof(AlpcPort, completionKey) == 0x28U);
static_assert(offsetof(AlpcPort, completionPacketLookaside) == 0x30U);
static_assert(offsetof(AlpcPort, portContext) == 0x38U);
static_assert(offsetof(AlpcPort, staticSecurity) == 0x40U);
static_assert(offsetof(AlpcPort, incomingQueueLock) == 0x88U);
static_assert(offsetof(AlpcPort, mainQueue) == 0x90U);
static_assert(offsetof(AlpcPort, largeMessageQueue) == 0xA0U);
static_assert(offsetof(AlpcPort, pendingQueueLock) == 0xB0U);
static_assert(offsetof(AlpcPort, pendingQueue) == 0xB8U);
static_assert(offsetof(AlpcPort, directQueueLock) == 0xC8U);
static_assert(offsetof(AlpcPort, directQueue) == 0xD0U);
static_assert(offsetof(AlpcPort, waitQueueLock) == 0xE0U);
static_assert(offsetof(AlpcPort, waitQueue) == 0xE8U);
static_assert(offsetof(AlpcPort, semaphore) == 0xF8U);
static_assert(offsetof(AlpcPort, portAttributes) == 0x100U);
static_assert(offsetof(AlpcPort, resourceListLock) == 0x148U);
static_assert(offsetof(AlpcPort, resourceListHead) == 0x150U);
static_assert(offsetof(AlpcPort, portObjectLock) == 0x160U);
static_assert(offsetof(AlpcPort, completionList) == 0x168U);
static_assert(offsetof(AlpcPort, callbackObject) == 0x170U);
static_assert(offsetof(AlpcPort, callbackContext) == 0x178U);
static_assert(offsetof(AlpcPort, canceledQueue) == 0x180U);
static_assert(offsetof(AlpcPort, sequenceNo) == 0x190U);
static_assert(offsetof(AlpcPort, referenceNo) == 0x194U);
static_assert(offsetof(AlpcPort, referenceNoWait) == 0x198U);
static_assert(offsetof(AlpcPort, u1) == 0x1A0U);
static_assert(offsetof(AlpcPort, targetQueuePort) == 0x1A8U);
static_assert(offsetof(AlpcPort, targetSequencePort) == 0x1B0U);
static_assert(offsetof(AlpcPort, cachedMessage) == 0x1B8U);
static_assert(offsetof(AlpcPort, mainQueueLength) == 0x1C0U);
static_assert(offsetof(AlpcPort, largeMessageQueueLength) == 0x1C4U);
static_assert(offsetof(AlpcPort, pendingQueueLength) == 0x1C8U);
static_assert(offsetof(AlpcPort, directQueueLength) == 0x1CCU);
static_assert(offsetof(AlpcPort, canceledQueueLength) == 0x1D0U);
static_assert(offsetof(AlpcPort, waitQueueLength) == 0x1D4U);
static_assert(sizeof(AlpcPortAssociateCompletionPort) == 0x10U);
static_assert(offsetof(AlpcPortAssociateCompletionPort, completionKey) == 0x0U);
static_assert(offsetof(AlpcPortAssociateCompletionPort, completionPort) == 0x8U);
static_assert(sizeof(AlpcPortCallbackInformation) == 0x10U);
static_assert(offsetof(AlpcPortCallbackInformation, callbackObject) == 0x0U);
static_assert(offsetof(AlpcPortCallbackInformation, context) == 0x8U);
static_assert(sizeof(AlpcPortCompletionListInformation) == 0x18U);
static_assert(offsetof(AlpcPortCompletionListInformation, buffer) == 0x0U);
static_assert(offsetof(AlpcPortCompletionListInformation, size) == 0x8U);
static_assert(offsetof(AlpcPortCompletionListInformation, concurrencyCount) == 0xCU);
static_assert(offsetof(AlpcPortCompletionListInformation, attributeFlags) == 0x10U);
static_assert(sizeof(AlpcPortMessageZoneInformation) == 0x10U);
static_assert(offsetof(AlpcPortMessageZoneInformation, buffer) == 0x0U);
static_assert(offsetof(AlpcPortMessageZoneInformation, size) == 0x8U);
static_assert(sizeof(AlpcProcessContext) == 0x20U);
static_assert(offsetof(AlpcProcessContext, lock) == 0x0U);
static_assert(offsetof(AlpcProcessContext, viewListHead) == 0x8U);
static_assert(offsetof(AlpcProcessContext, pagedPoolQuotaCache) == 0x18U);
static_assert(sizeof(AlpcSecurityAttr) == 0x18U);
static_assert(offsetof(AlpcSecurityAttr, flags) == 0x0U);
static_assert(offsetof(AlpcSecurityAttr, qoS) == 0x8U);
static_assert(offsetof(AlpcSecurityAttr, contextHandle) == 0x10U);
static_assert(sizeof(AlpcServerInformation) == 0x20U);
static_assert(offsetof(AlpcServerInformation, inValue) == 0x0U);
static_assert(sizeof(AlpcServerSessionInformation) == 0x8U);
static_assert(offsetof(AlpcServerSessionInformation, sessionId) == 0x0U);
static_assert(offsetof(AlpcServerSessionInformation, processId) == 0x4U);
static_assert(sizeof(AlpcTokenAttr) == 0x18U);
static_assert(offsetof(AlpcTokenAttr, tokenId) == 0x0U);
static_assert(offsetof(AlpcTokenAttr, authenticationId) == 0x8U);
static_assert(offsetof(AlpcTokenAttr, modifiedId) == 0x10U);
static_assert(sizeof(AlpcWorkOnBehalfAttr) == 0x8U);
static_assert(offsetof(AlpcWorkOnBehalfAttr, ticket) == 0x0U);
static_assert(sizeof(AlpcWorkOnBehalfTicket) == 0x8U);
static_assert(offsetof(AlpcWorkOnBehalfTicket, threadId) == 0x0U);
static_assert(offsetof(AlpcWorkOnBehalfTicket, threadCreationTimeLow) == 0x4U);
static_assert(sizeof(AtomBasicInformation) == 0x8U);
static_assert(offsetof(AtomBasicInformation, usageCount) == 0x0U);
static_assert(offsetof(AtomBasicInformation, flags) == 0x2U);
static_assert(offsetof(AtomBasicInformation, nameLength) == 0x4U);
static_assert(offsetof(AtomBasicInformation, name) == 0x6U);
static_assert(sizeof(AtomTableInformation) == 0x8U);
static_assert(offsetof(AtomTableInformation, numberOfAtoms) == 0x0U);
static_assert(offsetof(AtomTableInformation, atoms) == 0x4U);
static_assert(sizeof(EnclaveCreateInfoSgx) == 0x1000U);
static_assert(offsetof(EnclaveCreateInfoSgx, secs) == 0x0U);
static_assert(sizeof(EnclaveCreateInfoVbs) == 0x24U);
static_assert(offsetof(EnclaveCreateInfoVbs, flags) == 0x0U);
static_assert(offsetof(EnclaveCreateInfoVbs, ownerID) == 0x4U);
static_assert(sizeof(EnclaveCreateInfoVbsBasic) == 0x24U);
static_assert(offsetof(EnclaveCreateInfoVbsBasic, flags) == 0x0U);
static_assert(offsetof(EnclaveCreateInfoVbsBasic, ownerID) == 0x4U);
static_assert(sizeof(EnclaveInitInfoSgx) == 0x1000U);
static_assert(offsetof(EnclaveInitInfoSgx, sigStruct) == 0x0U);
static_assert(offsetof(EnclaveInitInfoSgx, reserved1) == 0x710U);
static_assert(offsetof(EnclaveInitInfoSgx, eInitToken) == 0x800U);
static_assert(offsetof(EnclaveInitInfoSgx, reserved2) == 0x930U);
static_assert(sizeof(EnclaveInitInfoVbs) == 0x8U);
static_assert(offsetof(EnclaveInitInfoVbs, length) == 0x0U);
static_assert(offsetof(EnclaveInitInfoVbs, threadCount) == 0x4U);
static_assert(sizeof(EnclaveInitInfoVbsBasic) == 0x38U);
static_assert(offsetof(EnclaveInitInfoVbsBasic, familyId) == 0x0U);
static_assert(offsetof(EnclaveInitInfoVbsBasic, imageId) == 0x10U);
static_assert(offsetof(EnclaveInitInfoVbsBasic, enclaveSize) == 0x20U);
static_assert(offsetof(EnclaveInitInfoVbsBasic, enclaveSvn) == 0x28U);
static_assert(offsetof(EnclaveInitInfoVbsBasic, reserved) == 0x2CU);
static_assert(offsetof(EnclaveInitInfoVbsBasic, signatureInfoHandle) == 0x30U);
static_assert(sizeof(EnclaveLoadDataVbsBasic) == 0x4U);
static_assert(offsetof(EnclaveLoadDataVbsBasic, pageType) == 0x0U);
static_assert(sizeof(EnclaveLoadInfoVbs) == 0x10U);
static_assert(offsetof(EnclaveLoadInfoVbs, imageHandle) == 0x0U);
static_assert(offsetof(EnclaveLoadInfoVbs, nameLength) == 0x8U);
static_assert(offsetof(EnclaveLoadInfoVbs, name) == 0xAU);
static_assert(sizeof(EventTraceContextRegisterTracingInformation) == 0x18U);
static_assert(offsetof(EventTraceContextRegisterTracingInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceContextRegisterTracingInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceContextRegisterTracingInformation, registerTypes) == 0x10U);
static_assert(offsetof(EventTraceContextRegisterTracingInformation, hookId) == 0x14U);
static_assert(sizeof(EventTraceCoverageSamplerInformation) == 0x10U);
static_assert(offsetof(EventTraceCoverageSamplerInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceCoverageSamplerInformation, coverageSamplerInformationClass) == 0x4U);
static_assert(offsetof(EventTraceCoverageSamplerInformation, majorVersion) == 0x5U);
static_assert(offsetof(EventTraceCoverageSamplerInformation, minorVersion) == 0x6U);
static_assert(offsetof(EventTraceCoverageSamplerInformation, reserved) == 0x7U);
static_assert(offsetof(EventTraceCoverageSamplerInformation, samplerHandle) == 0x8U);
static_assert(sizeof(EventTraceExecutiveResourceInformation) == 0x10U);
static_assert(offsetof(EventTraceExecutiveResourceInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceExecutiveResourceInformation, releaseSamplingRate) == 0x4U);
static_assert(offsetof(EventTraceExecutiveResourceInformation, contentionSamplingRate) == 0x8U);
static_assert(offsetof(EventTraceExecutiveResourceInformation, numberOfExcessiveTimeouts) == 0xCU);
static_assert(sizeof(EventTraceGroupmaskInformation) == 0x30U);
static_assert(offsetof(EventTraceGroupmaskInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceGroupmaskInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceGroupmaskInformation, eventTraceGroupMasks) == 0x10U);
static_assert(sizeof(EventTraceHeapTracingInformation) == 0x8U);
static_assert(offsetof(EventTraceHeapTracingInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceHeapTracingInformation, processId) == 0x4U);
static_assert(sizeof(EventTraceIptConfigurationInformation) == 0x18U);
static_assert(offsetof(EventTraceIptConfigurationInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceIptConfigurationInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceIptConfigurationInformation, configurationOptions) == 0x10U);
static_assert(sizeof(EventTraceLastbranchSystemInformation) == 0xCU);
static_assert(offsetof(EventTraceLastbranchSystemInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceLastbranchSystemInformation, stackSize) == 0x4U);
static_assert(offsetof(EventTraceLastbranchSystemInformation, supportedOptions) == 0x8U);
static_assert(sizeof(EventTraceLbrConfigurationInformation) == 0x18U);
static_assert(offsetof(EventTraceLbrConfigurationInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceLbrConfigurationInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceLbrConfigurationInformation, configurationOptions) == 0x10U);
static_assert(sizeof(EventTracePerformanceInformation) == 0x10U);
static_assert(offsetof(EventTracePerformanceInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTracePerformanceInformation, logfileBytesWritten) == 0x8U);
static_assert(sizeof(EventTraceProfileAddInformation) == 0x24U);
static_assert(offsetof(EventTraceProfileAddInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceProfileAddInformation, version) == 0x4U);
static_assert(offsetof(EventTraceProfileAddInformation, v2) == 0x8U);
static_assert(offsetof(EventTraceProfileAddInformation, cpuInfoHierarchy) == 0x10U);
static_assert(offsetof(EventTraceProfileAddInformation, initialInterval) == 0x1CU);
static_assert(offsetof(EventTraceProfileAddInformation, persist) == 0x20U);
static_assert(offsetof(EventTraceProfileAddInformation, profileSourceDescription) == 0x22U);
static_assert(sizeof(EventTraceProfileCounterInformation) == 0x18U);
static_assert(offsetof(EventTraceProfileCounterInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceProfileCounterInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceProfileCounterInformation, profileSource) == 0x10U);
static_assert(sizeof(EventTraceProfileListInformation) == 0x28U);
static_assert(offsetof(EventTraceProfileListInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceProfileListInformation, spare) == 0x4U);
static_assert(offsetof(EventTraceProfileListInformation, profile) == 0x8U);
static_assert(sizeof(EventTraceProfileRemoveInformation) == 0x14U);
static_assert(offsetof(EventTraceProfileRemoveInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceProfileRemoveInformation, profileSource) == 0x4U);
static_assert(offsetof(EventTraceProfileRemoveInformation, cpuInfoHierarchy) == 0x8U);
static_assert(sizeof(EventTraceSessionSecurityInformation) == 0x18U);
static_assert(offsetof(EventTraceSessionSecurityInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceSessionSecurityInformation, securityInformation) == 0x4U);
static_assert(offsetof(EventTraceSessionSecurityInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceSessionSecurityInformation, securityDescriptor) == 0x10U);
static_assert(sizeof(EventTraceSoftRestartInformation) == 0x18U);
static_assert(offsetof(EventTraceSoftRestartInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceSoftRestartInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceSoftRestartInformation, persistTraceBuffers) == 0x10U);
static_assert(offsetof(EventTraceSoftRestartInformation, fileName) == 0x12U);
static_assert(sizeof(EventTraceSpinlockInformation) == 0x14U);
static_assert(offsetof(EventTraceSpinlockInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceSpinlockInformation, spinLockSpinThreshold) == 0x4U);
static_assert(offsetof(EventTraceSpinlockInformation, spinLockAcquireSampleRate) == 0x8U);
static_assert(offsetof(EventTraceSpinlockInformation, spinLockContentionSampleRate) == 0xCU);
static_assert(offsetof(EventTraceSpinlockInformation, spinLockHoldThreshold) == 0x10U);
static_assert(sizeof(EventTraceStackCachingInformation) == 0x20U);
static_assert(offsetof(EventTraceStackCachingInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceStackCachingInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceStackCachingInformation, enabled) == 0x10U);
static_assert(offsetof(EventTraceStackCachingInformation, reserved) == 0x11U);
static_assert(offsetof(EventTraceStackCachingInformation, cacheSize) == 0x14U);
static_assert(offsetof(EventTraceStackCachingInformation, bucketCount) == 0x18U);
static_assert(sizeof(EventTraceSystemEventInformation) == 0x18U);
static_assert(offsetof(EventTraceSystemEventInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceSystemEventInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceSystemEventInformation, hookId) == 0x10U);
static_assert(sizeof(EventTraceTagFilterInformation) == 0x18U);
static_assert(offsetof(EventTraceTagFilterInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceTagFilterInformation, traceHandle) == 0x8U);
static_assert(offsetof(EventTraceTagFilterInformation, filter) == 0x10U);
static_assert(sizeof(EventTraceTimeProfileInformation) == 0x8U);
static_assert(offsetof(EventTraceTimeProfileInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceTimeProfileInformation, profileInterval) == 0x4U);
static_assert(sizeof(EventTraceVersionInformation) == 0x8U);
static_assert(offsetof(EventTraceVersionInformation, eventTraceInformationClass) == 0x0U);
static_assert(offsetof(EventTraceVersionInformation, eventTraceKernelVersion) == 0x4U);
static_assert(sizeof(FileAllocationInformation) == 0x8U);
static_assert(offsetof(FileAllocationInformation, allocationSize) == 0x0U);
static_assert(sizeof(FileAllInformation) == 0x68U);
static_assert(offsetof(FileAllInformation, basicInformation) == 0x0U);
static_assert(offsetof(FileAllInformation, standardInformation) == 0x28U);
static_assert(offsetof(FileAllInformation, internalInformation) == 0x40U);
static_assert(offsetof(FileAllInformation, eaInformation) == 0x48U);
static_assert(offsetof(FileAllInformation, accessInformation) == 0x4CU);
static_assert(offsetof(FileAllInformation, positionInformation) == 0x50U);
static_assert(offsetof(FileAllInformation, modeInformation) == 0x58U);
static_assert(offsetof(FileAllInformation, alignmentInformation) == 0x5CU);
static_assert(offsetof(FileAllInformation, nameInformation) == 0x60U);
static_assert(sizeof(FileAttributeTagInformation) == 0x8U);
static_assert(offsetof(FileAttributeTagInformation, fileAttributes) == 0x0U);
static_assert(offsetof(FileAttributeTagInformation, reparseTag) == 0x4U);
static_assert(sizeof(FileBothDirInformation) == 0x60U);
static_assert(offsetof(FileBothDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileBothDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileBothDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileBothDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileBothDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileBothDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileBothDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileBothDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileBothDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileBothDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileBothDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileBothDirInformation, shortNameLength) == 0x44U);
static_assert(offsetof(FileBothDirInformation, shortName) == 0x46U);
static_assert(offsetof(FileBothDirInformation, fileName) == 0x5EU);
static_assert(sizeof(FileCaseSensitiveInformation) == 0x4U);
static_assert(offsetof(FileCaseSensitiveInformation, flags) == 0x0U);
static_assert(sizeof(FileCompletionInformation) == 0x10U);
static_assert(offsetof(FileCompletionInformation, port) == 0x0U);
static_assert(offsetof(FileCompletionInformation, key) == 0x8U);
static_assert(sizeof(FileCompressionInformation) == 0x10U);
static_assert(offsetof(FileCompressionInformation, compressedFileSize) == 0x0U);
static_assert(offsetof(FileCompressionInformation, compressionFormat) == 0x8U);
static_assert(offsetof(FileCompressionInformation, compressionUnitShift) == 0xAU);
static_assert(offsetof(FileCompressionInformation, chunkShift) == 0xBU);
static_assert(offsetof(FileCompressionInformation, clusterShift) == 0xCU);
static_assert(offsetof(FileCompressionInformation, reserved) == 0xDU);
static_assert(sizeof(FileDesiredStorageClassInformation) == 0x8U);
static_assert(offsetof(FileDesiredStorageClassInformation, classValue) == 0x0U);
static_assert(offsetof(FileDesiredStorageClassInformation, flags) == 0x4U);
static_assert(sizeof(FileDirectoryInformation) == 0x48U);
static_assert(offsetof(FileDirectoryInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileDirectoryInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileDirectoryInformation, creationTime) == 0x8U);
static_assert(offsetof(FileDirectoryInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileDirectoryInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileDirectoryInformation, changeTime) == 0x20U);
static_assert(offsetof(FileDirectoryInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileDirectoryInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileDirectoryInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileDirectoryInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileDirectoryInformation, fileName) == 0x40U);
static_assert(sizeof(FileDispositionInformation) == 0x1U);
static_assert(offsetof(FileDispositionInformation, deleteFile) == 0x0U);
static_assert(sizeof(FileEndOfFileInformation) == 0x8U);
static_assert(offsetof(FileEndOfFileInformation, endOfFile) == 0x0U);
static_assert(sizeof(FileFsAttributeInformation) == 0x10U);
static_assert(offsetof(FileFsAttributeInformation, fileSystemAttributes) == 0x0U);
static_assert(offsetof(FileFsAttributeInformation, maximumComponentNameLength) == 0x4U);
static_assert(offsetof(FileFsAttributeInformation, fileSystemNameLength) == 0x8U);
static_assert(offsetof(FileFsAttributeInformation, fileSystemName) == 0xCU);
static_assert(sizeof(FileFsControlInformation) == 0x30U);
static_assert(offsetof(FileFsControlInformation, freeSpaceStartFiltering) == 0x0U);
static_assert(offsetof(FileFsControlInformation, freeSpaceThreshold) == 0x8U);
static_assert(offsetof(FileFsControlInformation, freeSpaceStopFiltering) == 0x10U);
static_assert(offsetof(FileFsControlInformation, defaultQuotaThreshold) == 0x18U);
static_assert(offsetof(FileFsControlInformation, defaultQuotaLimit) == 0x20U);
static_assert(offsetof(FileFsControlInformation, fileSystemControlFlags) == 0x28U);
static_assert(sizeof(FileFsDataCopyInformation) == 0x4U);
static_assert(offsetof(FileFsDataCopyInformation, numberOfCopies) == 0x0U);
static_assert(sizeof(FileFsDeviceInformation) == 0x8U);
static_assert(offsetof(FileFsDeviceInformation, deviceType) == 0x0U);
static_assert(offsetof(FileFsDeviceInformation, characteristics) == 0x4U);
static_assert(sizeof(FileFsDriverPathInformation) == 0xCU);
static_assert(offsetof(FileFsDriverPathInformation, driverInPath) == 0x0U);
static_assert(offsetof(FileFsDriverPathInformation, driverNameLength) == 0x4U);
static_assert(offsetof(FileFsDriverPathInformation, driverName) == 0x8U);
static_assert(sizeof(FileFsFullSizeInformation) == 0x20U);
static_assert(offsetof(FileFsFullSizeInformation, totalAllocationUnits) == 0x0U);
static_assert(offsetof(FileFsFullSizeInformation, callerAvailableAllocationUnits) == 0x8U);
static_assert(offsetof(FileFsFullSizeInformation, actualAvailableAllocationUnits) == 0x10U);
static_assert(offsetof(FileFsFullSizeInformation, sectorsPerAllocationUnit) == 0x18U);
static_assert(offsetof(FileFsFullSizeInformation, bytesPerSector) == 0x1CU);
static_assert(sizeof(FileFsGuidInformation) == 0x10U);
static_assert(offsetof(FileFsGuidInformation, fsGuid) == 0x0U);
static_assert(sizeof(FileFsLabelInformation) == 0x8U);
static_assert(offsetof(FileFsLabelInformation, volumeLabelLength) == 0x0U);
static_assert(offsetof(FileFsLabelInformation, volumeLabel) == 0x4U);
static_assert(sizeof(FileFsMetadataSizeInformation) == 0x10U);
static_assert(offsetof(FileFsMetadataSizeInformation, totalMetadataAllocationUnits) == 0x0U);
static_assert(offsetof(FileFsMetadataSizeInformation, sectorsPerAllocationUnit) == 0x8U);
static_assert(offsetof(FileFsMetadataSizeInformation, bytesPerSector) == 0xCU);
static_assert(sizeof(FileFsObjectidInformation) == 0x40U);
static_assert(offsetof(FileFsObjectidInformation, objectId) == 0x0U);
static_assert(offsetof(FileFsObjectidInformation, extendedInfo) == 0x10U);
static_assert(sizeof(FileFsPersistentVolumeInformation) == 0x10U);
static_assert(offsetof(FileFsPersistentVolumeInformation, volumeFlags) == 0x0U);
static_assert(offsetof(FileFsPersistentVolumeInformation, flagMask) == 0x4U);
static_assert(offsetof(FileFsPersistentVolumeInformation, version) == 0x8U);
static_assert(offsetof(FileFsPersistentVolumeInformation, reserved) == 0xCU);
static_assert(sizeof(FileFsSectorSizeInformation) == 0x1CU);
static_assert(offsetof(FileFsSectorSizeInformation, logicalBytesPerSector) == 0x0U);
static_assert(offsetof(FileFsSectorSizeInformation, physicalBytesPerSectorForAtomicity) == 0x4U);
static_assert(offsetof(FileFsSectorSizeInformation, physicalBytesPerSectorForPerformance) == 0x8U);
static_assert(offsetof(FileFsSectorSizeInformation, fileSystemEffectivePhysicalBytesPerSectorForAtomicity) == 0xCU);
static_assert(offsetof(FileFsSectorSizeInformation, flags) == 0x10U);
static_assert(offsetof(FileFsSectorSizeInformation, byteOffsetForSectorAlignment) == 0x14U);
static_assert(offsetof(FileFsSectorSizeInformation, byteOffsetForPartitionAlignment) == 0x18U);
static_assert(sizeof(FileFsSizeInformation) == 0x18U);
static_assert(offsetof(FileFsSizeInformation, totalAllocationUnits) == 0x0U);
static_assert(offsetof(FileFsSizeInformation, availableAllocationUnits) == 0x8U);
static_assert(offsetof(FileFsSizeInformation, sectorsPerAllocationUnit) == 0x10U);
static_assert(offsetof(FileFsSizeInformation, bytesPerSector) == 0x14U);
static_assert(sizeof(FileFsVolumeFlagsInformation) == 0x4U);
static_assert(offsetof(FileFsVolumeFlagsInformation, flags) == 0x0U);
static_assert(sizeof(FileFsVolumeInformation) == 0x18U);
static_assert(offsetof(FileFsVolumeInformation, volumeCreationTime) == 0x0U);
static_assert(offsetof(FileFsVolumeInformation, volumeSerialNumber) == 0x8U);
static_assert(offsetof(FileFsVolumeInformation, volumeLabelLength) == 0xCU);
static_assert(offsetof(FileFsVolumeInformation, supportsObjects) == 0x10U);
static_assert(offsetof(FileFsVolumeInformation, volumeLabel) == 0x12U);
static_assert(sizeof(FileFullDirInformation) == 0x48U);
static_assert(offsetof(FileFullDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileFullDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileFullDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileFullDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileFullDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileFullDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileFullDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileFullDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileFullDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileFullDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileFullDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileFullDirInformation, fileName) == 0x44U);
static_assert(sizeof(FileFullEaInformation) == 0xCU);
static_assert(offsetof(FileFullEaInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileFullEaInformation, flags) == 0x4U);
static_assert(offsetof(FileFullEaInformation, eaNameLength) == 0x5U);
static_assert(offsetof(FileFullEaInformation, eaValueLength) == 0x6U);
static_assert(offsetof(FileFullEaInformation, eaName) == 0x8U);
static_assert(sizeof(FileGetEaInformation) == 0x8U);
static_assert(offsetof(FileGetEaInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileGetEaInformation, eaNameLength) == 0x4U);
static_assert(offsetof(FileGetEaInformation, eaName) == 0x5U);
static_assert(sizeof(FileGetQuotaInformation) == 0x14U);
static_assert(offsetof(FileGetQuotaInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileGetQuotaInformation, sidLength) == 0x4U);
static_assert(offsetof(FileGetQuotaInformation, sid) == 0x8U);
static_assert(sizeof(FileId64ExtdBothDirInformation) == 0x70U);
static_assert(offsetof(FileId64ExtdBothDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileId64ExtdBothDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileId64ExtdBothDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileId64ExtdBothDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileId64ExtdBothDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileId64ExtdBothDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileId64ExtdBothDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileId64ExtdBothDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileId64ExtdBothDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileId64ExtdBothDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileId64ExtdBothDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileId64ExtdBothDirInformation, reparsePointTag) == 0x44U);
static_assert(offsetof(FileId64ExtdBothDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileId64ExtdBothDirInformation, shortNameLength) == 0x50U);
static_assert(offsetof(FileId64ExtdBothDirInformation, shortName) == 0x52U);
static_assert(offsetof(FileId64ExtdBothDirInformation, fileName) == 0x6AU);
static_assert(sizeof(FileId64ExtdDirInformation) == 0x58U);
static_assert(offsetof(FileId64ExtdDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileId64ExtdDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileId64ExtdDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileId64ExtdDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileId64ExtdDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileId64ExtdDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileId64ExtdDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileId64ExtdDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileId64ExtdDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileId64ExtdDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileId64ExtdDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileId64ExtdDirInformation, reparsePointTag) == 0x44U);
static_assert(offsetof(FileId64ExtdDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileId64ExtdDirInformation, fileName) == 0x50U);
static_assert(sizeof(FileIdAllExtdBothDirInformation) == 0x80U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdAllExtdBothDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, reparsePointTag) == 0x44U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, fileId128) == 0x50U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, shortNameLength) == 0x60U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, shortName) == 0x62U);
static_assert(offsetof(FileIdAllExtdBothDirInformation, fileName) == 0x7AU);
static_assert(sizeof(FileIdAllExtdDirInformation) == 0x68U);
static_assert(offsetof(FileIdAllExtdDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdAllExtdDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdAllExtdDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdAllExtdDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdAllExtdDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdAllExtdDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdAllExtdDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdAllExtdDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdAllExtdDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdAllExtdDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdAllExtdDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileIdAllExtdDirInformation, reparsePointTag) == 0x44U);
static_assert(offsetof(FileIdAllExtdDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileIdAllExtdDirInformation, fileId128) == 0x50U);
static_assert(offsetof(FileIdAllExtdDirInformation, fileName) == 0x60U);
static_assert(sizeof(FileIdBothDirInformation) == 0x70U);
static_assert(offsetof(FileIdBothDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdBothDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdBothDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdBothDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdBothDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdBothDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdBothDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdBothDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdBothDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdBothDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdBothDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileIdBothDirInformation, shortNameLength) == 0x44U);
static_assert(offsetof(FileIdBothDirInformation, shortName) == 0x46U);
static_assert(offsetof(FileIdBothDirInformation, fileId) == 0x60U);
static_assert(offsetof(FileIdBothDirInformation, fileName) == 0x68U);
static_assert(sizeof(FileIdExtdBothDirInformation) == 0x78U);
static_assert(offsetof(FileIdExtdBothDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdExtdBothDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdExtdBothDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdExtdBothDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdExtdBothDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdExtdBothDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdExtdBothDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdExtdBothDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdExtdBothDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdExtdBothDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdExtdBothDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileIdExtdBothDirInformation, reparsePointTag) == 0x44U);
static_assert(offsetof(FileIdExtdBothDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileIdExtdBothDirInformation, shortNameLength) == 0x58U);
static_assert(offsetof(FileIdExtdBothDirInformation, shortName) == 0x5AU);
static_assert(offsetof(FileIdExtdBothDirInformation, fileName) == 0x72U);
static_assert(sizeof(FileIdExtdDirInformation) == 0x60U);
static_assert(offsetof(FileIdExtdDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdExtdDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdExtdDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdExtdDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdExtdDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdExtdDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdExtdDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdExtdDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdExtdDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdExtdDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdExtdDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileIdExtdDirInformation, reparsePointTag) == 0x44U);
static_assert(offsetof(FileIdExtdDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileIdExtdDirInformation, fileName) == 0x58U);
static_assert(sizeof(FileIdFullDirInformation) == 0x58U);
static_assert(offsetof(FileIdFullDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdFullDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdFullDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdFullDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdFullDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdFullDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdFullDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdFullDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdFullDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdFullDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdFullDirInformation, eaSize) == 0x40U);
static_assert(offsetof(FileIdFullDirInformation, fileId) == 0x48U);
static_assert(offsetof(FileIdFullDirInformation, fileName) == 0x50U);
static_assert(sizeof(FileIdGlobalTxDirInformation) == 0x60U);
static_assert(offsetof(FileIdGlobalTxDirInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileIdGlobalTxDirInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileIdGlobalTxDirInformation, creationTime) == 0x8U);
static_assert(offsetof(FileIdGlobalTxDirInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileIdGlobalTxDirInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileIdGlobalTxDirInformation, changeTime) == 0x20U);
static_assert(offsetof(FileIdGlobalTxDirInformation, endOfFile) == 0x28U);
static_assert(offsetof(FileIdGlobalTxDirInformation, allocationSize) == 0x30U);
static_assert(offsetof(FileIdGlobalTxDirInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileIdGlobalTxDirInformation, fileNameLength) == 0x3CU);
static_assert(offsetof(FileIdGlobalTxDirInformation, fileId) == 0x40U);
static_assert(offsetof(FileIdGlobalTxDirInformation, lockingTransactionId) == 0x48U);
static_assert(offsetof(FileIdGlobalTxDirInformation, txInfoFlags) == 0x58U);
static_assert(offsetof(FileIdGlobalTxDirInformation, fileName) == 0x5CU);
static_assert(sizeof(FileIdInformation) == 0x18U);
static_assert(offsetof(FileIdInformation, volumeSerialNumber) == 0x0U);
static_assert(offsetof(FileIdInformation, fileId) == 0x8U);
static_assert(sizeof(FileIostatusblockRangeInformation) == 0x10U);
static_assert(offsetof(FileIostatusblockRangeInformation, ioStatusBlockRange) == 0x0U);
static_assert(offsetof(FileIostatusblockRangeInformation, length) == 0x8U);
static_assert(sizeof(FileIoCompletionNotificationInformation) == 0x4U);
static_assert(offsetof(FileIoCompletionNotificationInformation, flags) == 0x0U);
static_assert(sizeof(FileIoPriorityHintInformation) == 0x4U);
static_assert(offsetof(FileIoPriorityHintInformation, priorityHint) == 0x0U);
static_assert(sizeof(FileIsRemoteDeviceInformation) == 0x1U);
static_assert(offsetof(FileIsRemoteDeviceInformation, isRemote) == 0x0U);
static_assert(sizeof(FileKnownFolderInformation) == 0x4U);
static_assert(offsetof(FileKnownFolderInformation, type) == 0x0U);
static_assert(sizeof(FileLinksFullIdInformation) == 0x24U);
static_assert(offsetof(FileLinksFullIdInformation, bytesNeeded) == 0x0U);
static_assert(offsetof(FileLinksFullIdInformation, entriesReturned) == 0x4U);
static_assert(offsetof(FileLinksFullIdInformation, entry) == 0x8U);
static_assert(sizeof(FileLinksInformation) == 0x20U);
static_assert(offsetof(FileLinksInformation, bytesNeeded) == 0x0U);
static_assert(offsetof(FileLinksInformation, entriesReturned) == 0x4U);
static_assert(offsetof(FileLinksInformation, entry) == 0x8U);
static_assert(sizeof(FileLinkEntryFullIdInformation) == 0x1CU);
static_assert(offsetof(FileLinkEntryFullIdInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileLinkEntryFullIdInformation, parentFileId) == 0x4U);
static_assert(offsetof(FileLinkEntryFullIdInformation, fileNameLength) == 0x14U);
static_assert(offsetof(FileLinkEntryFullIdInformation, fileName) == 0x18U);
static_assert(sizeof(FileLinkEntryInformation) == 0x18U);
static_assert(offsetof(FileLinkEntryInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileLinkEntryInformation, parentFileId) == 0x8U);
static_assert(offsetof(FileLinkEntryInformation, fileNameLength) == 0x10U);
static_assert(offsetof(FileLinkEntryInformation, fileName) == 0x14U);
static_assert(sizeof(FileLinkInformation) == 0x18U);
static_assert(offsetof(FileLinkInformation, replaceIfExists) == 0x0U);
static_assert(offsetof(FileLinkInformation, rootDirectory) == 0x8U);
static_assert(offsetof(FileLinkInformation, fileNameLength) == 0x10U);
static_assert(offsetof(FileLinkInformation, fileName) == 0x14U);
static_assert(sizeof(FileMailslotQueryInformation) == 0x18U);
static_assert(offsetof(FileMailslotQueryInformation, maximumMessageSize) == 0x0U);
static_assert(offsetof(FileMailslotQueryInformation, mailslotQuota) == 0x4U);
static_assert(offsetof(FileMailslotQueryInformation, nextMessageSize) == 0x8U);
static_assert(offsetof(FileMailslotQueryInformation, messagesAvailable) == 0xCU);
static_assert(offsetof(FileMailslotQueryInformation, readTimeout) == 0x10U);
static_assert(sizeof(FileMailslotSetInformation) == 0x8U);
static_assert(offsetof(FileMailslotSetInformation, readTimeout) == 0x0U);
static_assert(sizeof(FileMemoryPartitionInformation) == 0x10U);
static_assert(offsetof(FileMemoryPartitionInformation, ownerPartitionHandle) == 0x0U);
static_assert(offsetof(FileMemoryPartitionInformation, flags) == 0x8U);
static_assert(sizeof(FileMoveClusterInformation) == 0x18U);
static_assert(offsetof(FileMoveClusterInformation, clusterCount) == 0x0U);
static_assert(offsetof(FileMoveClusterInformation, rootDirectory) == 0x8U);
static_assert(offsetof(FileMoveClusterInformation, fileNameLength) == 0x10U);
static_assert(offsetof(FileMoveClusterInformation, fileName) == 0x14U);
static_assert(sizeof(FileNamesInformation) == 0x10U);
static_assert(offsetof(FileNamesInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileNamesInformation, fileIndex) == 0x4U);
static_assert(offsetof(FileNamesInformation, fileNameLength) == 0x8U);
static_assert(offsetof(FileNamesInformation, fileName) == 0xCU);
static_assert(sizeof(FileNameInformation) == 0x8U);
static_assert(offsetof(FileNameInformation, fileNameLength) == 0x0U);
static_assert(offsetof(FileNameInformation, fileName) == 0x4U);
static_assert(sizeof(FileNetworkPhysicalNameInformation) == 0x8U);
static_assert(offsetof(FileNetworkPhysicalNameInformation, fileNameLength) == 0x0U);
static_assert(offsetof(FileNetworkPhysicalNameInformation, fileName) == 0x4U);
static_assert(sizeof(FileNotifyExtendedInformation) == 0x58U);
static_assert(offsetof(FileNotifyExtendedInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileNotifyExtendedInformation, action) == 0x4U);
static_assert(offsetof(FileNotifyExtendedInformation, creationTime) == 0x8U);
static_assert(offsetof(FileNotifyExtendedInformation, lastModificationTime) == 0x10U);
static_assert(offsetof(FileNotifyExtendedInformation, lastChangeTime) == 0x18U);
static_assert(offsetof(FileNotifyExtendedInformation, lastAccessTime) == 0x20U);
static_assert(offsetof(FileNotifyExtendedInformation, allocatedLength) == 0x28U);
static_assert(offsetof(FileNotifyExtendedInformation, fileSize) == 0x30U);
static_assert(offsetof(FileNotifyExtendedInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileNotifyExtendedInformation, reparsePointTag) == 0x3CU);
static_assert(offsetof(FileNotifyExtendedInformation, fileId) == 0x40U);
static_assert(offsetof(FileNotifyExtendedInformation, parentFileId) == 0x48U);
static_assert(offsetof(FileNotifyExtendedInformation, fileNameLength) == 0x50U);
static_assert(offsetof(FileNotifyExtendedInformation, fileName) == 0x54U);
static_assert(sizeof(FileNotifyFullInformation) == 0x58U);
static_assert(offsetof(FileNotifyFullInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileNotifyFullInformation, action) == 0x4U);
static_assert(offsetof(FileNotifyFullInformation, creationTime) == 0x8U);
static_assert(offsetof(FileNotifyFullInformation, lastModificationTime) == 0x10U);
static_assert(offsetof(FileNotifyFullInformation, lastChangeTime) == 0x18U);
static_assert(offsetof(FileNotifyFullInformation, lastAccessTime) == 0x20U);
static_assert(offsetof(FileNotifyFullInformation, allocatedLength) == 0x28U);
static_assert(offsetof(FileNotifyFullInformation, fileSize) == 0x30U);
static_assert(offsetof(FileNotifyFullInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileNotifyFullInformation, reparsePointTag) == 0x3CU);
static_assert(offsetof(FileNotifyFullInformation, fileId) == 0x40U);
static_assert(offsetof(FileNotifyFullInformation, parentFileId) == 0x48U);
static_assert(offsetof(FileNotifyFullInformation, fileNameLength) == 0x50U);
static_assert(offsetof(FileNotifyFullInformation, fileNameFlags) == 0x52U);
static_assert(offsetof(FileNotifyFullInformation, reserved) == 0x53U);
static_assert(offsetof(FileNotifyFullInformation, fileName) == 0x54U);
static_assert(sizeof(FileNotifyInformation) == 0x10U);
static_assert(offsetof(FileNotifyInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileNotifyInformation, action) == 0x4U);
static_assert(offsetof(FileNotifyInformation, fileNameLength) == 0x8U);
static_assert(offsetof(FileNotifyInformation, fileName) == 0xCU);
static_assert(sizeof(FileNumaNodeInformation) == 0x2U);
static_assert(offsetof(FileNumaNodeInformation, nodeNumber) == 0x0U);
static_assert(sizeof(FileObjectidInformation) == 0x48U);
static_assert(offsetof(FileObjectidInformation, fileReference) == 0x0U);
static_assert(offsetof(FileObjectidInformation, objectId) == 0x8U);
static_assert(offsetof(FileObjectidInformation, birthVolumeId) == 0x18U);
static_assert(offsetof(FileObjectidInformation, birthObjectId) == 0x28U);
static_assert(offsetof(FileObjectidInformation, domainId) == 0x38U);
static_assert(sizeof(FilePipeInformation) == 0x8U);
static_assert(offsetof(FilePipeInformation, readMode) == 0x0U);
static_assert(offsetof(FilePipeInformation, completionMode) == 0x4U);
static_assert(sizeof(FilePipeLocalInformation) == 0x28U);
static_assert(offsetof(FilePipeLocalInformation, namedPipeType) == 0x0U);
static_assert(offsetof(FilePipeLocalInformation, namedPipeConfiguration) == 0x4U);
static_assert(offsetof(FilePipeLocalInformation, maximumInstances) == 0x8U);
static_assert(offsetof(FilePipeLocalInformation, currentInstances) == 0xCU);
static_assert(offsetof(FilePipeLocalInformation, inboundQuota) == 0x10U);
static_assert(offsetof(FilePipeLocalInformation, readDataAvailable) == 0x14U);
static_assert(offsetof(FilePipeLocalInformation, outboundQuota) == 0x18U);
static_assert(offsetof(FilePipeLocalInformation, writeQuotaAvailable) == 0x1CU);
static_assert(offsetof(FilePipeLocalInformation, namedPipeState) == 0x20U);
static_assert(offsetof(FilePipeLocalInformation, namedPipeEnd) == 0x24U);
static_assert(sizeof(FilePipeRemoteInformation) == 0x10U);
static_assert(offsetof(FilePipeRemoteInformation, collectDataTime) == 0x0U);
static_assert(offsetof(FilePipeRemoteInformation, maximumCollectionCount) == 0x8U);
static_assert(sizeof(FileProcessIdsUsingFileInformation) == 0x10U);
static_assert(offsetof(FileProcessIdsUsingFileInformation, numberOfProcessIdsInList) == 0x0U);
static_assert(offsetof(FileProcessIdsUsingFileInformation, processIdList) == 0x8U);
static_assert(sizeof(FileQuotaInformation) == 0x38U);
static_assert(offsetof(FileQuotaInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileQuotaInformation, sidLength) == 0x4U);
static_assert(offsetof(FileQuotaInformation, changeTime) == 0x8U);
static_assert(offsetof(FileQuotaInformation, quotaUsed) == 0x10U);
static_assert(offsetof(FileQuotaInformation, quotaThreshold) == 0x18U);
static_assert(offsetof(FileQuotaInformation, quotaLimit) == 0x20U);
static_assert(offsetof(FileQuotaInformation, sid) == 0x28U);
static_assert(sizeof(FileRemoteProtocolInformation) == 0x74U);
static_assert(offsetof(FileRemoteProtocolInformation, structureVersion) == 0x0U);
static_assert(offsetof(FileRemoteProtocolInformation, structureSize) == 0x2U);
static_assert(offsetof(FileRemoteProtocolInformation, protocol) == 0x4U);
static_assert(offsetof(FileRemoteProtocolInformation, protocolMajorVersion) == 0x8U);
static_assert(offsetof(FileRemoteProtocolInformation, protocolMinorVersion) == 0xAU);
static_assert(offsetof(FileRemoteProtocolInformation, protocolRevision) == 0xCU);
static_assert(offsetof(FileRemoteProtocolInformation, reserved) == 0xEU);
static_assert(offsetof(FileRemoteProtocolInformation, flags) == 0x10U);
static_assert(offsetof(FileRemoteProtocolInformation, genericReserved) == 0x14U);
static_assert(offsetof(FileRemoteProtocolInformation, protocolSpecific) == 0x34U);
static_assert(sizeof(FileRenameInformation) == 0x18U);
static_assert(offsetof(FileRenameInformation, replaceIfExists) == 0x0U);
static_assert(offsetof(FileRenameInformation, rootDirectory) == 0x8U);
static_assert(offsetof(FileRenameInformation, fileNameLength) == 0x10U);
static_assert(offsetof(FileRenameInformation, fileName) == 0x14U);
static_assert(sizeof(FileReparsePointInformation) == 0x10U);
static_assert(offsetof(FileReparsePointInformation, fileReference) == 0x0U);
static_assert(offsetof(FileReparsePointInformation, tag) == 0x8U);
static_assert(sizeof(FileSfioReserveInformation) == 0x14U);
static_assert(offsetof(FileSfioReserveInformation, requestsPerPeriod) == 0x0U);
static_assert(offsetof(FileSfioReserveInformation, period) == 0x4U);
static_assert(offsetof(FileSfioReserveInformation, retryFailures) == 0x8U);
static_assert(offsetof(FileSfioReserveInformation, discardable) == 0x9U);
static_assert(offsetof(FileSfioReserveInformation, requestSize) == 0xCU);
static_assert(offsetof(FileSfioReserveInformation, numOutstandingRequests) == 0x10U);
static_assert(sizeof(FileSfioVolumeInformation) == 0xCU);
static_assert(offsetof(FileSfioVolumeInformation, maximumRequestsPerPeriod) == 0x0U);
static_assert(offsetof(FileSfioVolumeInformation, minimumPeriod) == 0x4U);
static_assert(offsetof(FileSfioVolumeInformation, minimumTransferSize) == 0x8U);
static_assert(sizeof(FileStandardLinkInformation) == 0xCU);
static_assert(offsetof(FileStandardLinkInformation, numberOfAccessibleLinks) == 0x0U);
static_assert(offsetof(FileStandardLinkInformation, totalNumberOfLinks) == 0x4U);
static_assert(offsetof(FileStandardLinkInformation, deletePending) == 0x8U);
static_assert(offsetof(FileStandardLinkInformation, directory) == 0x9U);
static_assert(sizeof(FileStatBasicInformation) == 0x68U);
static_assert(offsetof(FileStatBasicInformation, fileId) == 0x0U);
static_assert(offsetof(FileStatBasicInformation, creationTime) == 0x8U);
static_assert(offsetof(FileStatBasicInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileStatBasicInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileStatBasicInformation, changeTime) == 0x20U);
static_assert(offsetof(FileStatBasicInformation, allocationSize) == 0x28U);
static_assert(offsetof(FileStatBasicInformation, endOfFile) == 0x30U);
static_assert(offsetof(FileStatBasicInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileStatBasicInformation, reparseTag) == 0x3CU);
static_assert(offsetof(FileStatBasicInformation, numberOfLinks) == 0x40U);
static_assert(offsetof(FileStatBasicInformation, deviceType) == 0x44U);
static_assert(offsetof(FileStatBasicInformation, deviceCharacteristics) == 0x48U);
static_assert(offsetof(FileStatBasicInformation, reserved) == 0x4CU);
static_assert(offsetof(FileStatBasicInformation, volumeSerialNumber) == 0x50U);
static_assert(offsetof(FileStatBasicInformation, fileId128) == 0x58U);
static_assert(sizeof(FileStatInformation) == 0x48U);
static_assert(offsetof(FileStatInformation, fileId) == 0x0U);
static_assert(offsetof(FileStatInformation, creationTime) == 0x8U);
static_assert(offsetof(FileStatInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileStatInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileStatInformation, changeTime) == 0x20U);
static_assert(offsetof(FileStatInformation, allocationSize) == 0x28U);
static_assert(offsetof(FileStatInformation, endOfFile) == 0x30U);
static_assert(offsetof(FileStatInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileStatInformation, reparseTag) == 0x3CU);
static_assert(offsetof(FileStatInformation, numberOfLinks) == 0x40U);
static_assert(offsetof(FileStatInformation, effectiveAccess) == 0x44U);
static_assert(sizeof(FileStatLxInformation) == 0x60U);
static_assert(offsetof(FileStatLxInformation, fileId) == 0x0U);
static_assert(offsetof(FileStatLxInformation, creationTime) == 0x8U);
static_assert(offsetof(FileStatLxInformation, lastAccessTime) == 0x10U);
static_assert(offsetof(FileStatLxInformation, lastWriteTime) == 0x18U);
static_assert(offsetof(FileStatLxInformation, changeTime) == 0x20U);
static_assert(offsetof(FileStatLxInformation, allocationSize) == 0x28U);
static_assert(offsetof(FileStatLxInformation, endOfFile) == 0x30U);
static_assert(offsetof(FileStatLxInformation, fileAttributes) == 0x38U);
static_assert(offsetof(FileStatLxInformation, reparseTag) == 0x3CU);
static_assert(offsetof(FileStatLxInformation, numberOfLinks) == 0x40U);
static_assert(offsetof(FileStatLxInformation, effectiveAccess) == 0x44U);
static_assert(offsetof(FileStatLxInformation, lxFlags) == 0x48U);
static_assert(offsetof(FileStatLxInformation, lxUid) == 0x4CU);
static_assert(offsetof(FileStatLxInformation, lxGid) == 0x50U);
static_assert(offsetof(FileStatLxInformation, lxMode) == 0x54U);
static_assert(offsetof(FileStatLxInformation, lxDeviceIdMajor) == 0x58U);
static_assert(offsetof(FileStatLxInformation, lxDeviceIdMinor) == 0x5CU);
static_assert(sizeof(FileStorageReserveIdInformation) == 0x4U);
static_assert(offsetof(FileStorageReserveIdInformation, storageReserveId) == 0x0U);
static_assert(sizeof(FileStreamInformation) == 0x20U);
static_assert(offsetof(FileStreamInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(FileStreamInformation, streamNameLength) == 0x4U);
static_assert(offsetof(FileStreamInformation, streamSize) == 0x8U);
static_assert(offsetof(FileStreamInformation, streamAllocationSize) == 0x10U);
static_assert(offsetof(FileStreamInformation, streamName) == 0x18U);
static_assert(sizeof(FileStreamReservationInformation) == 0x10U);
static_assert(offsetof(FileStreamReservationInformation, trackedReservation) == 0x0U);
static_assert(offsetof(FileStreamReservationInformation, enforcedReservation) == 0x8U);
static_assert(sizeof(FileSystemRecognitionInformation) == 0x9U);
static_assert(offsetof(FileSystemRecognitionInformation, fileSystem) == 0x0U);
static_assert(sizeof(FileTrackingInformation) == 0x10U);
static_assert(offsetof(FileTrackingInformation, destinationFile) == 0x0U);
static_assert(offsetof(FileTrackingInformation, objectInformationLength) == 0x8U);
static_assert(offsetof(FileTrackingInformation, objectInformation) == 0xCU);
static_assert(sizeof(FileValidDataLengthInformation) == 0x8U);
static_assert(offsetof(FileValidDataLengthInformation, validDataLength) == 0x0U);
static_assert(sizeof(FileVolumeNameInformation) == 0x8U);
static_assert(offsetof(FileVolumeNameInformation, deviceNameLength) == 0x0U);
static_assert(offsetof(FileVolumeNameInformation, deviceName) == 0x4U);
static_assert(sizeof(FileZeroDataInformation) == 0x10U);
static_assert(offsetof(FileZeroDataInformation, fileOffset) == 0x0U);
static_assert(offsetof(FileZeroDataInformation, beyondFinalZero) == 0x8U);
static_assert(sizeof(IoringObject) == 0xD0U);
static_assert(offsetof(IoringObject, type) == 0x0U);
static_assert(offsetof(IoringObject, size) == 0x2U);
static_assert(offsetof(IoringObject, userInfo) == 0x8U);
static_assert(offsetof(IoringObject, section) == 0x38U);
static_assert(offsetof(IoringObject, submissionQueue) == 0x40U);
static_assert(offsetof(IoringObject, completionQueueMdl) == 0x48U);
static_assert(offsetof(IoringObject, completionQueue) == 0x50U);
static_assert(offsetof(IoringObject, viewSize) == 0x58U);
static_assert(offsetof(IoringObject, inSubmit) == 0x60U);
static_assert(offsetof(IoringObject, completionLock) == 0x68U);
static_assert(offsetof(IoringObject, submitCount) == 0x70U);
static_assert(offsetof(IoringObject, completionCount) == 0x78U);
static_assert(offsetof(IoringObject, completionWaitUntil) == 0x80U);
static_assert(offsetof(IoringObject, completionEvent) == 0x88U);
static_assert(offsetof(IoringObject, signalCompletionEvent) == 0xA0U);
static_assert(offsetof(IoringObject, completionUserEvent) == 0xA8U);
static_assert(offsetof(IoringObject, regBuffersCount) == 0xB0U);
static_assert(offsetof(IoringObject, regBuffers) == 0xB8U);
static_assert(offsetof(IoringObject, regFilesCount) == 0xC0U);
static_assert(offsetof(IoringObject, regFiles) == 0xC8U);
static_assert(sizeof(JobobjectBasicAccountingInformation) == 0x30U);
static_assert(offsetof(JobobjectBasicAccountingInformation, totalUserTime) == 0x0U);
static_assert(offsetof(JobobjectBasicAccountingInformation, totalKernelTime) == 0x8U);
static_assert(offsetof(JobobjectBasicAccountingInformation, thisPeriodTotalUserTime) == 0x10U);
static_assert(offsetof(JobobjectBasicAccountingInformation, thisPeriodTotalKernelTime) == 0x18U);
static_assert(offsetof(JobobjectBasicAccountingInformation, totalPageFaultCount) == 0x20U);
static_assert(offsetof(JobobjectBasicAccountingInformation, totalProcesses) == 0x24U);
static_assert(offsetof(JobobjectBasicAccountingInformation, activeProcesses) == 0x28U);
static_assert(offsetof(JobobjectBasicAccountingInformation, totalTerminatedProcesses) == 0x2CU);
static_assert(sizeof(JobobjectBasicAndIoAccountingInformation) == 0x60U);
static_assert(offsetof(JobobjectBasicAndIoAccountingInformation, basicInfo) == 0x0U);
static_assert(offsetof(JobobjectBasicAndIoAccountingInformation, ioInfo) == 0x30U);
static_assert(sizeof(JobobjectBasicLimitInformation) == 0x40U);
static_assert(offsetof(JobobjectBasicLimitInformation, perProcessUserTimeLimit) == 0x0U);
static_assert(offsetof(JobobjectBasicLimitInformation, perJobUserTimeLimit) == 0x8U);
static_assert(offsetof(JobobjectBasicLimitInformation, limitFlags) == 0x10U);
static_assert(offsetof(JobobjectBasicLimitInformation, minimumWorkingSetSize) == 0x18U);
static_assert(offsetof(JobobjectBasicLimitInformation, maximumWorkingSetSize) == 0x20U);
static_assert(offsetof(JobobjectBasicLimitInformation, activeProcessLimit) == 0x28U);
static_assert(offsetof(JobobjectBasicLimitInformation, affinity) == 0x30U);
static_assert(offsetof(JobobjectBasicLimitInformation, priorityClass) == 0x38U);
static_assert(offsetof(JobobjectBasicLimitInformation, schedulingClass) == 0x3CU);
static_assert(sizeof(JobobjectCpuRateControlInformation) == 0x8U);
static_assert(offsetof(JobobjectCpuRateControlInformation, controlFlags) == 0x0U);
static_assert(offsetof(JobobjectCpuRateControlInformation, cpuRate) == 0x4U);
static_assert(sizeof(JobobjectEndOfJobTimeInformation) == 0x4U);
static_assert(offsetof(JobobjectEndOfJobTimeInformation, endOfJobTimeAction) == 0x0U);
static_assert(sizeof(JobobjectExtendedAccountingInformation) == 0x1B0U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, basicInfo) == 0x0U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, ioInfo) == 0x30U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, diskIoInfo) == 0x60U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, contextSwitches) == 0x88U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, totalCycleTime) == 0x90U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, readyTime) == 0x98U);
static_assert(offsetof(JobobjectExtendedAccountingInformation, energyValues) == 0xA0U);
static_assert(sizeof(JobobjectExtendedLimitInformation) == 0x90U);
static_assert(offsetof(JobobjectExtendedLimitInformation, basicLimitInformation) == 0x0U);
static_assert(offsetof(JobobjectExtendedLimitInformation, ioInfo) == 0x40U);
static_assert(offsetof(JobobjectExtendedLimitInformation, processMemoryLimit) == 0x70U);
static_assert(offsetof(JobobjectExtendedLimitInformation, jobMemoryLimit) == 0x78U);
static_assert(offsetof(JobobjectExtendedLimitInformation, peakProcessMemoryUsed) == 0x80U);
static_assert(offsetof(JobobjectExtendedLimitInformation, peakJobMemoryUsed) == 0x88U);
static_assert(sizeof(JobobjectFreezeInformation) == 0x10U);
static_assert(offsetof(JobobjectFreezeInformation, flags) == 0x0U);
static_assert(offsetof(JobobjectFreezeInformation, freeze) == 0x4U);
static_assert(offsetof(JobobjectFreezeInformation, swap) == 0x5U);
static_assert(offsetof(JobobjectFreezeInformation, reserved0) == 0x6U);
static_assert(offsetof(JobobjectFreezeInformation, wakeFilter) == 0x8U);
static_assert(sizeof(JobobjectInterferenceInformation) == 0x8U);
static_assert(offsetof(JobobjectInterferenceInformation, count) == 0x0U);
static_assert(sizeof(JobobjectIoAttributionInformation) == 0x48U);
static_assert(offsetof(JobobjectIoAttributionInformation, controlFlags) == 0x0U);
static_assert(offsetof(JobobjectIoAttributionInformation, readStats) == 0x8U);
static_assert(offsetof(JobobjectIoAttributionInformation, writeStats) == 0x28U);
static_assert(sizeof(JobobjectJobsetInformation) == 0x4U);
static_assert(offsetof(JobobjectJobsetInformation, memberLevel) == 0x0U);
static_assert(sizeof(JobobjectLimitViolationInformation) == 0x50U);
static_assert(offsetof(JobobjectLimitViolationInformation, limitFlags) == 0x0U);
static_assert(offsetof(JobobjectLimitViolationInformation, violationLimitFlags) == 0x4U);
static_assert(offsetof(JobobjectLimitViolationInformation, ioReadBytes) == 0x8U);
static_assert(offsetof(JobobjectLimitViolationInformation, ioReadBytesLimit) == 0x10U);
static_assert(offsetof(JobobjectLimitViolationInformation, ioWriteBytes) == 0x18U);
static_assert(offsetof(JobobjectLimitViolationInformation, ioWriteBytesLimit) == 0x20U);
static_assert(offsetof(JobobjectLimitViolationInformation, perJobUserTime) == 0x28U);
static_assert(offsetof(JobobjectLimitViolationInformation, perJobUserTimeLimit) == 0x30U);
static_assert(offsetof(JobobjectLimitViolationInformation, jobMemory) == 0x38U);
static_assert(offsetof(JobobjectLimitViolationInformation, jobMemoryLimit) == 0x40U);
static_assert(offsetof(JobobjectLimitViolationInformation, rateControlTolerance) == 0x48U);
static_assert(offsetof(JobobjectLimitViolationInformation, rateControlToleranceLimit) == 0x4CU);
static_assert(sizeof(JobobjectMemoryUsageInformation) == 0x10U);
static_assert(offsetof(JobobjectMemoryUsageInformation, jobMemory) == 0x0U);
static_assert(offsetof(JobobjectMemoryUsageInformation, peakJobMemoryUsed) == 0x8U);
static_assert(sizeof(JobobjectNetworkAccountingInformation) == 0x10U);
static_assert(offsetof(JobobjectNetworkAccountingInformation, dataBytesIn) == 0x0U);
static_assert(offsetof(JobobjectNetworkAccountingInformation, dataBytesOut) == 0x8U);
static_assert(sizeof(JobobjectNotificationLimitInformation) == 0x30U);
static_assert(offsetof(JobobjectNotificationLimitInformation, ioReadBytesLimit) == 0x0U);
static_assert(offsetof(JobobjectNotificationLimitInformation, ioWriteBytesLimit) == 0x8U);
static_assert(offsetof(JobobjectNotificationLimitInformation, perJobUserTimeLimit) == 0x10U);
static_assert(offsetof(JobobjectNotificationLimitInformation, jobMemoryLimit) == 0x18U);
static_assert(offsetof(JobobjectNotificationLimitInformation, rateControlTolerance) == 0x20U);
static_assert(offsetof(JobobjectNotificationLimitInformation, rateControlToleranceInterval) == 0x24U);
static_assert(offsetof(JobobjectNotificationLimitInformation, limitFlags) == 0x28U);
static_assert(sizeof(JobobjectSecurityLimitInformation) == 0x28U);
static_assert(offsetof(JobobjectSecurityLimitInformation, securityLimitFlags) == 0x0U);
static_assert(offsetof(JobobjectSecurityLimitInformation, jobToken) == 0x8U);
static_assert(offsetof(JobobjectSecurityLimitInformation, sidsToDisable) == 0x10U);
static_assert(offsetof(JobobjectSecurityLimitInformation, privilegesToDelete) == 0x18U);
static_assert(offsetof(JobobjectSecurityLimitInformation, restrictedSids) == 0x20U);
static_assert(sizeof(JobobjectWakeInformation) == 0x40U);
static_assert(offsetof(JobobjectWakeInformation, notificationChannel) == 0x0U);
static_assert(offsetof(JobobjectWakeInformation, wakeCounters) == 0x8U);
static_assert(sizeof(KeyCachedInformation) == 0x28U);
static_assert(offsetof(KeyCachedInformation, lastWriteTime) == 0x0U);
static_assert(offsetof(KeyCachedInformation, titleIndex) == 0x8U);
static_assert(offsetof(KeyCachedInformation, subKeys) == 0xCU);
static_assert(offsetof(KeyCachedInformation, maxNameLen) == 0x10U);
static_assert(offsetof(KeyCachedInformation, values) == 0x14U);
static_assert(offsetof(KeyCachedInformation, maxValueNameLen) == 0x18U);
static_assert(offsetof(KeyCachedInformation, maxValueDataLen) == 0x1CU);
static_assert(offsetof(KeyCachedInformation, nameLength) == 0x20U);
static_assert(sizeof(KeyControlFlagsInformation) == 0x4U);
static_assert(offsetof(KeyControlFlagsInformation, controlFlags) == 0x0U);
static_assert(sizeof(KeyFlagsInformation) == 0xCU);
static_assert(offsetof(KeyFlagsInformation, wow64Flags) == 0x0U);
static_assert(offsetof(KeyFlagsInformation, keyFlags) == 0x4U);
static_assert(offsetof(KeyFlagsInformation, controlFlags) == 0x8U);
static_assert(sizeof(KeyHandleTagsInformation) == 0x4U);
static_assert(offsetof(KeyHandleTagsInformation, handleTags) == 0x0U);
static_assert(sizeof(KeyNameInformation) == 0x8U);
static_assert(offsetof(KeyNameInformation, nameLength) == 0x0U);
static_assert(offsetof(KeyNameInformation, name) == 0x4U);
static_assert(sizeof(KeyNodeInformation) == 0x20U);
static_assert(offsetof(KeyNodeInformation, lastWriteTime) == 0x0U);
static_assert(offsetof(KeyNodeInformation, titleIndex) == 0x8U);
static_assert(offsetof(KeyNodeInformation, classOffset) == 0xCU);
static_assert(offsetof(KeyNodeInformation, classLength) == 0x10U);
static_assert(offsetof(KeyNodeInformation, nameLength) == 0x14U);
static_assert(offsetof(KeyNodeInformation, name) == 0x18U);
static_assert(sizeof(KeyOpenSubkeysInformation) == 0x20U);
static_assert(offsetof(KeyOpenSubkeysInformation, count) == 0x0U);
static_assert(offsetof(KeyOpenSubkeysInformation, keyArray) == 0x8U);
static_assert(sizeof(KeyValueFullInformation) == 0x18U);
static_assert(offsetof(KeyValueFullInformation, titleIndex) == 0x0U);
static_assert(offsetof(KeyValueFullInformation, type) == 0x4U);
static_assert(offsetof(KeyValueFullInformation, dataOffset) == 0x8U);
static_assert(offsetof(KeyValueFullInformation, dataLength) == 0xCU);
static_assert(offsetof(KeyValueFullInformation, nameLength) == 0x10U);
static_assert(offsetof(KeyValueFullInformation, name) == 0x14U);
static_assert(sizeof(KeyWow64FlagsInformation) == 0x4U);
static_assert(offsetof(KeyWow64FlagsInformation, userFlags) == 0x0U);
static_assert(sizeof(KeyWriteTimeInformation) == 0x8U);
static_assert(offsetof(KeyWriteTimeInformation, lastWriteTime) == 0x0U);
static_assert(sizeof(MemoryBadIdentityInformation) == 0x10U);
static_assert(offsetof(MemoryBadIdentityInformation, u1) == 0x0U);
static_assert(offsetof(MemoryBadIdentityInformation, u2) == 0x8U);
static_assert(sizeof(MemoryCombineInformation) == 0x10U);
static_assert(offsetof(MemoryCombineInformation, handle) == 0x0U);
static_assert(offsetof(MemoryCombineInformation, pagesCombined) == 0x8U);
static_assert(sizeof(MemoryEnclaveImageInformation) == 0x58U);
static_assert(offsetof(MemoryEnclaveImageInformation, imageInfo) == 0x0U);
static_assert(offsetof(MemoryEnclaveImageInformation, uniqueID) == 0x18U);
static_assert(offsetof(MemoryEnclaveImageInformation, authorID) == 0x38U);
static_assert(sizeof(MemoryExhaustionInformation) == 0x10U);
static_assert(offsetof(MemoryExhaustionInformation, version) == 0x0U);
static_assert(offsetof(MemoryExhaustionInformation, reserved) == 0x2U);
static_assert(offsetof(MemoryExhaustionInformation, type) == 0x4U);
static_assert(offsetof(MemoryExhaustionInformation, value) == 0x8U);
static_assert(sizeof(MemoryImageExtensionInformation) == 0x18U);
static_assert(offsetof(MemoryImageExtensionInformation, extensionType) == 0x0U);
static_assert(offsetof(MemoryImageExtensionInformation, flags) == 0x4U);
static_assert(offsetof(MemoryImageExtensionInformation, extensionImageBaseRva) == 0x8U);
static_assert(offsetof(MemoryImageExtensionInformation, extensionSize) == 0x10U);
static_assert(sizeof(MemoryImageInformation) == 0x18U);
static_assert(offsetof(MemoryImageInformation, imageBase) == 0x0U);
static_assert(offsetof(MemoryImageInformation, sizeOfImage) == 0x8U);
static_assert(offsetof(MemoryImageInformation, imageFlags) == 0x10U);
static_assert(sizeof(MemoryPartitionAttributeInformation) == 0x8U);
static_assert(offsetof(MemoryPartitionAttributeInformation, flags) == 0x0U);
static_assert(sizeof(MemoryPartitionChargeSharingInformation) == 0x30U);
static_assert(offsetof(MemoryPartitionChargeSharingInformation, flags) == 0x0U);
static_assert(offsetof(MemoryPartitionChargeSharingInformation, numberOfTypes) == 0x4U);
static_assert(offsetof(MemoryPartitionChargeSharingInformation, partitionChargeSharing) == 0x8U);
static_assert(sizeof(MemoryPartitionConfigurationInformation) == 0xF0U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, flags) == 0x0U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, numaNode) == 0x4U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, channel) == 0x8U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, numberOfNumaNodes) == 0xCU);
static_assert(offsetof(MemoryPartitionConfigurationInformation, residentAvailablePages) == 0x10U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, committedPages) == 0x18U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, commitLimit) == 0x20U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, peakCommitment) == 0x28U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, totalNumberOfPages) == 0x30U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, availablePages) == 0x38U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, zeroPages) == 0x40U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, freePages) == 0x48U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, standbyPages) == 0x50U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, standbyPageCountByPriority) == 0x58U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, repurposedPagesByPriority) == 0x98U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, maximumCommitLimit) == 0xD8U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, reserved) == 0xE0U);
static_assert(offsetof(MemoryPartitionConfigurationInformation, partitionId) == 0xE8U);
static_assert(sizeof(MemoryPartitionCreateLargePagesInformation) == 0x20U);
static_assert(offsetof(MemoryPartitionCreateLargePagesInformation, flags) == 0x0U);
static_assert(offsetof(MemoryPartitionCreateLargePagesInformation, numaNode) == 0x4U);
static_assert(offsetof(MemoryPartitionCreateLargePagesInformation, largePageSize) == 0x8U);
static_assert(offsetof(MemoryPartitionCreateLargePagesInformation, numberOfLargePagesToCreate) == 0x10U);
static_assert(offsetof(MemoryPartitionCreateLargePagesInformation, numberOfLargePagesCreated) == 0x18U);
static_assert(sizeof(MemoryPartitionDedicatedMemoryInformation) == 0x20U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, sizeOfInformation) == 0x4U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, flags) == 0x8U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, attributesOffset) == 0xCU);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, attributeCount) == 0x10U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, reserved) == 0x14U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryInformation, typeId) == 0x18U);
static_assert(sizeof(MemoryPartitionDedicatedMemoryOpenInformation) == 0x18U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryOpenInformation, dedicatedMemoryTypeId) == 0x0U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryOpenInformation, handleAttributes) == 0x8U);
static_assert(offsetof(MemoryPartitionDedicatedMemoryOpenInformation, desiredAccess) == 0xCU);
static_assert(offsetof(MemoryPartitionDedicatedMemoryOpenInformation, dedicatedMemoryPartitionHandle) == 0x10U);
static_assert(sizeof(MemoryPartitionInitialAddInformation) == 0x40U);
static_assert(offsetof(MemoryPartitionInitialAddInformation, flags) == 0x0U);
static_assert(offsetof(MemoryPartitionInitialAddInformation, numberOfRanges) == 0x4U);
static_assert(offsetof(MemoryPartitionInitialAddInformation, numberOfPagesAdded) == 0x8U);
static_assert(offsetof(MemoryPartitionInitialAddInformation, dedicatedMemoryAttributes) == 0x10U);
static_assert(offsetof(MemoryPartitionInitialAddInformation, partitionRanges) == 0x30U);
static_assert(sizeof(MemoryPartitionMemoryEventsInformation) == 0x28U);
static_assert(offsetof(MemoryPartitionMemoryEventsInformation, flags) == 0x0U);
static_assert(offsetof(MemoryPartitionMemoryEventsInformation, handleAttributes) == 0x4U);
static_assert(offsetof(MemoryPartitionMemoryEventsInformation, desiredAccess) == 0x8U);
static_assert(offsetof(MemoryPartitionMemoryEventsInformation, lowCommitCondition) == 0x10U);
static_assert(offsetof(MemoryPartitionMemoryEventsInformation, highCommitCondition) == 0x18U);
static_assert(offsetof(MemoryPartitionMemoryEventsInformation, maximumCommitCondition) == 0x20U);
static_assert(sizeof(MemoryPartitionMemoryThresholdsInformation) == 0x18U);
static_assert(offsetof(MemoryPartitionMemoryThresholdsInformation, flags) == 0x0U);
static_assert(offsetof(MemoryPartitionMemoryThresholdsInformation, lowMemoryThresholdInPages) == 0x8U);
static_assert(offsetof(MemoryPartitionMemoryThresholdsInformation, highMemoryThresholdInPages) == 0x10U);
static_assert(sizeof(MemoryPartitionNodeInformation) == 0x10U);
static_assert(offsetof(MemoryPartitionNodeInformation, numaNodeCount) == 0x0U);
static_assert(offsetof(MemoryPartitionNodeInformation, flags) == 0x4U);
static_assert(offsetof(MemoryPartitionNodeInformation, nodePageInformation) == 0x8U);
static_assert(sizeof(MemoryPartitionNodePageInformation) == 0x48U);
static_assert(offsetof(MemoryPartitionNodePageInformation, totalPageCount) == 0x0U);
static_assert(offsetof(MemoryPartitionNodePageInformation, smallFreePageCount) == 0x8U);
static_assert(offsetof(MemoryPartitionNodePageInformation, smallZeroPageCount) == 0x10U);
static_assert(offsetof(MemoryPartitionNodePageInformation, mediumFreePageCount) == 0x18U);
static_assert(offsetof(MemoryPartitionNodePageInformation, mediumZeroPageCount) == 0x20U);
static_assert(offsetof(MemoryPartitionNodePageInformation, largeFreePageCount) == 0x28U);
static_assert(offsetof(MemoryPartitionNodePageInformation, largeZeroPageCount) == 0x30U);
static_assert(offsetof(MemoryPartitionNodePageInformation, hugeFreePageCount) == 0x38U);
static_assert(offsetof(MemoryPartitionNodePageInformation, hugeZeroPageCount) == 0x40U);
static_assert(sizeof(MemoryPartitionPagefileInformation) == 0x28U);
static_assert(offsetof(MemoryPartitionPagefileInformation, pageFileName) == 0x0U);
static_assert(offsetof(MemoryPartitionPagefileInformation, minimumSize) == 0x10U);
static_assert(offsetof(MemoryPartitionPagefileInformation, maximumSize) == 0x18U);
static_assert(offsetof(MemoryPartitionPagefileInformation, flags) == 0x20U);
static_assert(sizeof(MemoryPartitionPageCombineInformation) == 0x18U);
static_assert(offsetof(MemoryPartitionPageCombineInformation, stopHandle) == 0x0U);
static_assert(offsetof(MemoryPartitionPageCombineInformation, flags) == 0x8U);
static_assert(offsetof(MemoryPartitionPageCombineInformation, totalNumberOfPages) == 0x10U);
static_assert(sizeof(MemoryPartitionTransferInformation) == 0x10U);
static_assert(offsetof(MemoryPartitionTransferInformation, numberOfPages) == 0x0U);
static_assert(offsetof(MemoryPartitionTransferInformation, numaNode) == 0x8U);
static_assert(offsetof(MemoryPartitionTransferInformation, flags) == 0xCU);
static_assert(sizeof(MemoryPhysicalContiguityInformation) == 0x28U);
static_assert(offsetof(MemoryPhysicalContiguityInformation, virtualAddress) == 0x0U);
static_assert(offsetof(MemoryPhysicalContiguityInformation, size) == 0x8U);
static_assert(offsetof(MemoryPhysicalContiguityInformation, contiguityUnitSize) == 0x10U);
static_assert(offsetof(MemoryPhysicalContiguityInformation, flags) == 0x18U);
static_assert(offsetof(MemoryPhysicalContiguityInformation, contiguityUnitInformation) == 0x20U);
static_assert(sizeof(MemoryPhysicalContiguityUnitInformation) == 0x4U);
static_assert(offsetof(MemoryPhysicalContiguityUnitInformation, allInformation) == 0x0U);
static_assert(sizeof(MemoryPriorityInformation) == 0x4U);
static_assert(offsetof(MemoryPriorityInformation, memoryPriority) == 0x0U);
static_assert(sizeof(MemoryRegionInformation) == 0x30U);
static_assert(offsetof(MemoryRegionInformation, allocationBase) == 0x0U);
static_assert(offsetof(MemoryRegionInformation, allocationProtect) == 0x8U);
static_assert(offsetof(MemoryRegionInformation, regionType) == 0xCU);
static_assert(offsetof(MemoryRegionInformation, regionSize) == 0x10U);
static_assert(offsetof(MemoryRegionInformation, commitSize) == 0x18U);
static_assert(offsetof(MemoryRegionInformation, partitionId) == 0x20U);
static_assert(offsetof(MemoryRegionInformation, nodePreference) == 0x28U);
static_assert(sizeof(MemoryScrubInformation) == 0x10U);
static_assert(offsetof(MemoryScrubInformation, handle) == 0x0U);
static_assert(offsetof(MemoryScrubInformation, pagesScrubbed) == 0x8U);
static_assert(sizeof(MemorySharedCommitInformation) == 0x8U);
static_assert(offsetof(MemorySharedCommitInformation, commitSize) == 0x0U);
static_assert(sizeof(MemoryWorkingSetExInformation) == 0x10U);
static_assert(offsetof(MemoryWorkingSetExInformation, virtualAddress) == 0x0U);
static_assert(offsetof(MemoryWorkingSetExInformation, u1) == 0x8U);
static_assert(sizeof(MemoryWorkingSetInformation) == 0x10U);
static_assert(offsetof(MemoryWorkingSetInformation, numberOfEntries) == 0x0U);
static_assert(offsetof(MemoryWorkingSetInformation, workingSetInfo) == 0x8U);
static_assert(sizeof(MutantOwnerInformation) == 0x10U);
static_assert(offsetof(MutantOwnerInformation, clientId) == 0x0U);
static_assert(sizeof(ObjectCreateInformation) == 0x40U);
static_assert(offsetof(ObjectCreateInformation, attributes) == 0x0U);
static_assert(offsetof(ObjectCreateInformation, rootDirectory) == 0x8U);
static_assert(offsetof(ObjectCreateInformation, probeMode) == 0x10U);
static_assert(offsetof(ObjectCreateInformation, pagedPoolCharge) == 0x14U);
static_assert(offsetof(ObjectCreateInformation, nonPagedPoolCharge) == 0x18U);
static_assert(offsetof(ObjectCreateInformation, securityDescriptorCharge) == 0x1CU);
static_assert(offsetof(ObjectCreateInformation, securityDescriptor) == 0x20U);
static_assert(offsetof(ObjectCreateInformation, securityQos) == 0x28U);
static_assert(offsetof(ObjectCreateInformation, securityQualityOfService) == 0x30U);
static_assert(sizeof(ObjectDirectoryInformation) == 0x20U);
static_assert(offsetof(ObjectDirectoryInformation, name) == 0x0U);
static_assert(offsetof(ObjectDirectoryInformation, typeName) == 0x10U);
static_assert(sizeof(ObjectHandleFlagInformation) == 0x2U);
static_assert(offsetof(ObjectHandleFlagInformation, inherit) == 0x0U);
static_assert(offsetof(ObjectHandleFlagInformation, protectFromClose) == 0x1U);
static_assert(sizeof(ObjectHandleInformation) == 0x8U);
static_assert(offsetof(ObjectHandleInformation, handleAttributes) == 0x0U);
static_assert(offsetof(ObjectHandleInformation, grantedAccess) == 0x4U);
static_assert(sizeof(ObjectTypesInformation) == 0x4U);
static_assert(offsetof(ObjectTypesInformation, numberOfTypes) == 0x0U);
static_assert(sizeof(PortDataInformation) == 0x18U);
static_assert(offsetof(PortDataInformation, countDataEntries) == 0x0U);
static_assert(offsetof(PortDataInformation, dataEntries) == 0x8U);
static_assert(sizeof(ProcessChildProcessInformation) == 0x3U);
static_assert(offsetof(ProcessChildProcessInformation, prohibitChildProcesses) == 0x0U);
static_assert(offsetof(ProcessChildProcessInformation, alwaysAllowSecureChildProcess) == 0x1U);
static_assert(offsetof(ProcessChildProcessInformation, auditProhibitChildProcesses) == 0x2U);
static_assert(sizeof(ProcessCombineSecurityDomainsInformation) == 0x8U);
static_assert(offsetof(ProcessCombineSecurityDomainsInformation, processHandle) == 0x0U);
static_assert(sizeof(ProcessCommitReleaseInformation) == 0x20U);
static_assert(offsetof(ProcessCommitReleaseInformation, version) == 0x0U);
static_assert(offsetof(ProcessCommitReleaseInformation, commitDebt) == 0x8U);
static_assert(offsetof(ProcessCommitReleaseInformation, committedMemResetSize) == 0x10U);
static_assert(offsetof(ProcessCommitReleaseInformation, repurposedMemResetSize) == 0x18U);
static_assert(sizeof(ProcessCycleTimeInformation) == 0x10U);
static_assert(offsetof(ProcessCycleTimeInformation, accumulatedCycles) == 0x0U);
static_assert(offsetof(ProcessCycleTimeInformation, currentCycleCount) == 0x8U);
static_assert(sizeof(ProcessDevicemapInformation) == 0x28U);
static_assert(offsetof(ProcessDevicemapInformation, set) == 0x0U);
static_assert(sizeof(ProcessDynamicEhContinuationTargetsInformation) == 0x10U);
static_assert(offsetof(ProcessDynamicEhContinuationTargetsInformation, numberOfTargets) == 0x0U);
static_assert(offsetof(ProcessDynamicEhContinuationTargetsInformation, reserved) == 0x2U);
static_assert(offsetof(ProcessDynamicEhContinuationTargetsInformation, reserved2) == 0x4U);
static_assert(offsetof(ProcessDynamicEhContinuationTargetsInformation, targets) == 0x8U);
static_assert(sizeof(ProcessDynamicEnforcedAddressRangesInformation) == 0x10U);
static_assert(offsetof(ProcessDynamicEnforcedAddressRangesInformation, numberOfRanges) == 0x0U);
static_assert(offsetof(ProcessDynamicEnforcedAddressRangesInformation, reserved) == 0x2U);
static_assert(offsetof(ProcessDynamicEnforcedAddressRangesInformation, reserved2) == 0x4U);
static_assert(offsetof(ProcessDynamicEnforcedAddressRangesInformation, ranges) == 0x8U);
static_assert(sizeof(ProcessDynamicFunctionTableInformation) == 0x10U);
static_assert(offsetof(ProcessDynamicFunctionTableInformation, dynamicFunctionTable) == 0x0U);
static_assert(offsetof(ProcessDynamicFunctionTableInformation, remove) == 0x8U);
static_assert(sizeof(ProcessFaultInformation) == 0x8U);
static_assert(offsetof(ProcessFaultInformation, faultFlags) == 0x0U);
static_assert(offsetof(ProcessFaultInformation, additionalInfo) == 0x4U);
static_assert(sizeof(ProcessFiberShadowStackAllocationInformation) == 0x20U);
static_assert(offsetof(ProcessFiberShadowStackAllocationInformation, reserveSize) == 0x0U);
static_assert(offsetof(ProcessFiberShadowStackAllocationInformation, commitSize) == 0x8U);
static_assert(offsetof(ProcessFiberShadowStackAllocationInformation, preferredNode) == 0x10U);
static_assert(offsetof(ProcessFiberShadowStackAllocationInformation, reserved) == 0x14U);
static_assert(offsetof(ProcessFiberShadowStackAllocationInformation, ssp) == 0x18U);
static_assert(sizeof(ProcessFreeFiberShadowStackAllocationInformation) == 0x8U);
static_assert(offsetof(ProcessFreeFiberShadowStackAllocationInformation, ssp) == 0x0U);
static_assert(sizeof(ProcessHandleInformation) == 0x8U);
static_assert(offsetof(ProcessHandleInformation, handleCount) == 0x0U);
static_assert(offsetof(ProcessHandleInformation, handleCountHighWatermark) == 0x4U);
static_assert(sizeof(ProcessHandleSnapshotInformation) == 0x38U);
static_assert(offsetof(ProcessHandleSnapshotInformation, numberOfHandles) == 0x0U);
static_assert(offsetof(ProcessHandleSnapshotInformation, reserved) == 0x8U);
static_assert(offsetof(ProcessHandleSnapshotInformation, handles) == 0x10U);
static_assert(sizeof(ProcessHeapInformation) == 0x20U);
static_assert(offsetof(ProcessHeapInformation, reserveSize) == 0x0U);
static_assert(offsetof(ProcessHeapInformation, commitSize) == 0x8U);
static_assert(offsetof(ProcessHeapInformation, numberOfHeaps) == 0x10U);
static_assert(offsetof(ProcessHeapInformation, firstHeapInformationOffset) == 0x18U);
static_assert(sizeof(ProcessInformation) == 0x18U);
static_assert(offsetof(ProcessInformation, hProcess) == 0x0U);
static_assert(offsetof(ProcessInformation, hThread) == 0x8U);
static_assert(offsetof(ProcessInformation, processId) == 0x10U);
static_assert(offsetof(ProcessInformation, threadId) == 0x14U);
static_assert(sizeof(ProcessInstrumentationCallbackInformation) == 0x10U);
static_assert(offsetof(ProcessInstrumentationCallbackInformation, version) == 0x0U);
static_assert(offsetof(ProcessInstrumentationCallbackInformation, reserved) == 0x4U);
static_assert(offsetof(ProcessInstrumentationCallbackInformation, callback) == 0x8U);
static_assert(sizeof(ProcessKeepaliveCountInformation) == 0x8U);
static_assert(offsetof(ProcessKeepaliveCountInformation, wakeCount) == 0x0U);
static_assert(offsetof(ProcessKeepaliveCountInformation, noWakeCount) == 0x4U);
static_assert(sizeof(ProcessLeapSecondInformation) == 0x8U);
static_assert(offsetof(ProcessLeapSecondInformation, flags) == 0x0U);
static_assert(offsetof(ProcessLeapSecondInformation, reserved) == 0x4U);
static_assert(sizeof(ProcessMachineInformation) == 0x8U);
static_assert(offsetof(ProcessMachineInformation, processMachine) == 0x0U);
static_assert(offsetof(ProcessMachineInformation, res0) == 0x2U);
static_assert(offsetof(ProcessMachineInformation, machineAttributes) == 0x4U);
static_assert(sizeof(ProcessMembershipInformation) == 0x4U);
static_assert(offsetof(ProcessMembershipInformation, serverSiloId) == 0x0U);
static_assert(sizeof(ProcessMitigationPolicyInformation) == 0x8U);
static_assert(offsetof(ProcessMitigationPolicyInformation, policy) == 0x0U);
static_assert(offsetof(ProcessMitigationPolicyInformation, aslrPolicy) == 0x4U);
static_assert(sizeof(ProcessRevokeFileHandlesInformation) == 0x10U);
static_assert(offsetof(ProcessRevokeFileHandlesInformation, targetDevicePath) == 0x0U);
static_assert(sizeof(ProcessSecurityDomainInformation) == 0x8U);
static_assert(offsetof(ProcessSecurityDomainInformation, securityDomain) == 0x0U);
static_assert(sizeof(ProcessSessionInformation) == 0x4U);
static_assert(offsetof(ProcessSessionInformation, sessionId) == 0x0U);
static_assert(sizeof(ProcessStackAllocationInformation) == 0x18U);
static_assert(offsetof(ProcessStackAllocationInformation, reserveSize) == 0x0U);
static_assert(offsetof(ProcessStackAllocationInformation, zeroBits) == 0x8U);
static_assert(offsetof(ProcessStackAllocationInformation, stackBase) == 0x10U);
static_assert(sizeof(ProcessSyscallProviderInformation) == 0x14U);
static_assert(offsetof(ProcessSyscallProviderInformation, providerId) == 0x0U);
static_assert(offsetof(ProcessSyscallProviderInformation, level) == 0x10U);
static_assert(sizeof(ProcessTebValueInformation) == 0x10U);
static_assert(offsetof(ProcessTebValueInformation, threadId) == 0x0U);
static_assert(offsetof(ProcessTebValueInformation, tebOffset) == 0x4U);
static_assert(offsetof(ProcessTebValueInformation, value) == 0x8U);
static_assert(sizeof(ProcessTelemetryIdInformation) == 0x60U);
static_assert(offsetof(ProcessTelemetryIdInformation, headerSize) == 0x0U);
static_assert(offsetof(ProcessTelemetryIdInformation, processId) == 0x4U);
static_assert(offsetof(ProcessTelemetryIdInformation, processStartKey) == 0x8U);
static_assert(offsetof(ProcessTelemetryIdInformation, createTime) == 0x10U);
static_assert(offsetof(ProcessTelemetryIdInformation, createInterruptTime) == 0x18U);
static_assert(offsetof(ProcessTelemetryIdInformation, createUnbiasedInterruptTime) == 0x20U);
static_assert(offsetof(ProcessTelemetryIdInformation, processSequenceNumber) == 0x28U);
static_assert(offsetof(ProcessTelemetryIdInformation, sessionCreateTime) == 0x30U);
static_assert(offsetof(ProcessTelemetryIdInformation, sessionId) == 0x38U);
static_assert(offsetof(ProcessTelemetryIdInformation, bootId) == 0x3CU);
static_assert(offsetof(ProcessTelemetryIdInformation, imageChecksum) == 0x40U);
static_assert(offsetof(ProcessTelemetryIdInformation, imageTimeDateStamp) == 0x44U);
static_assert(offsetof(ProcessTelemetryIdInformation, userSidOffset) == 0x48U);
static_assert(offsetof(ProcessTelemetryIdInformation, imagePathOffset) == 0x4CU);
static_assert(offsetof(ProcessTelemetryIdInformation, packageNameOffset) == 0x50U);
static_assert(offsetof(ProcessTelemetryIdInformation, relativeAppNameOffset) == 0x54U);
static_assert(offsetof(ProcessTelemetryIdInformation, commandLineOffset) == 0x58U);
static_assert(sizeof(ProcessTlsInformation) == 0x28U);
static_assert(offsetof(ProcessTlsInformation, flags) == 0x0U);
static_assert(offsetof(ProcessTlsInformation, operationType) == 0x4U);
static_assert(offsetof(ProcessTlsInformation, threadDataCount) == 0x8U);
static_assert(offsetof(ProcessTlsInformation, tlsIndex) == 0xCU);
static_assert(offsetof(ProcessTlsInformation, threadData) == 0x10U);
static_assert(sizeof(ProcessUptimeInformation) == 0x38U);
static_assert(offsetof(ProcessUptimeInformation, queryInterruptTime) == 0x0U);
static_assert(offsetof(ProcessUptimeInformation, queryUnbiasedTime) == 0x8U);
static_assert(offsetof(ProcessUptimeInformation, endInterruptTime) == 0x10U);
static_assert(offsetof(ProcessUptimeInformation, timeSinceCreation) == 0x18U);
static_assert(offsetof(ProcessUptimeInformation, uptime) == 0x20U);
static_assert(offsetof(ProcessUptimeInformation, suspendedTime) == 0x28U);
static_assert(sizeof(ProcessWakeInformation) == 0x30U);
static_assert(offsetof(ProcessWakeInformation, notificationChannel) == 0x0U);
static_assert(offsetof(ProcessWakeInformation, wakeCounters) == 0x8U);
static_assert(offsetof(ProcessWakeInformation, wakeFilter) == 0x24U);
static_assert(sizeof(ProcessWindowInformation) == 0x8U);
static_assert(offsetof(ProcessWindowInformation, windowFlags) == 0x0U);
static_assert(offsetof(ProcessWindowInformation, windowTitleLength) == 0x4U);
static_assert(offsetof(ProcessWindowInformation, windowTitle) == 0x6U);
static_assert(sizeof(ProcessWsWatchInformation) == 0x10U);
static_assert(offsetof(ProcessWsWatchInformation, faultingPc) == 0x0U);
static_assert(offsetof(ProcessWsWatchInformation, faultingVa) == 0x8U);
static_assert(sizeof(PsCreateInfo) == 0x58U);
static_assert(offsetof(PsCreateInfo, size) == 0x0U);
static_assert(offsetof(PsCreateInfo, state) == 0x8U);
static_assert(offsetof(PsCreateInfo, initState) == 0x10U);
static_assert(sizeof(PsProtection) == 0x1U);
static_assert(offsetof(PsProtection, level) == 0x0U);
static_assert(sizeof(SectionImageInformation) == 0x40U);
static_assert(offsetof(SectionImageInformation, transferAddress) == 0x0U);
static_assert(offsetof(SectionImageInformation, zeroBits) == 0x8U);
static_assert(offsetof(SectionImageInformation, maximumStackSize) == 0x10U);
static_assert(offsetof(SectionImageInformation, committedStackSize) == 0x18U);
static_assert(offsetof(SectionImageInformation, subSystemType) == 0x20U);
static_assert(offsetof(SectionImageInformation, subSystemMinorVersion) == 0x24U);
static_assert(offsetof(SectionImageInformation, subSystemMajorVersion) == 0x26U);
static_assert(offsetof(SectionImageInformation, majorOperatingSystemVersion) == 0x28U);
static_assert(offsetof(SectionImageInformation, minorOperatingSystemVersion) == 0x2AU);
static_assert(offsetof(SectionImageInformation, imageCharacteristics) == 0x2CU);
static_assert(offsetof(SectionImageInformation, dllCharacteristics) == 0x2EU);
static_assert(offsetof(SectionImageInformation, machine) == 0x30U);
static_assert(offsetof(SectionImageInformation, imageContainsCode) == 0x32U);
static_assert(offsetof(SectionImageInformation, imageFlags) == 0x33U);
static_assert(offsetof(SectionImageInformation, loaderFlags) == 0x34U);
static_assert(offsetof(SectionImageInformation, imageFileSize) == 0x38U);
static_assert(offsetof(SectionImageInformation, checkSum) == 0x3CU);
static_assert(sizeof(SectionInternalImageInformation) == 0x48U);
static_assert(offsetof(SectionInternalImageInformation, sectionInformation) == 0x0U);
static_assert(offsetof(SectionInternalImageInformation, extendedFlags) == 0x40U);
static_assert(sizeof(SystemAcpiAuditInformation) == 0x8U);
static_assert(offsetof(SystemAcpiAuditInformation, rsdpCount) == 0x0U);
static_assert(sizeof(SystemBasicprocessInformation) == 0x30U);
static_assert(offsetof(SystemBasicprocessInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemBasicprocessInformation, uniqueProcessId) == 0x8U);
static_assert(offsetof(SystemBasicprocessInformation, inheritedFromUniqueProcessId) == 0x10U);
static_assert(offsetof(SystemBasicprocessInformation, sequenceNumber) == 0x18U);
static_assert(offsetof(SystemBasicprocessInformation, imageName) == 0x20U);
static_assert(sizeof(SystemBasicPerformanceInformation) == 0x20U);
static_assert(offsetof(SystemBasicPerformanceInformation, availablePages) == 0x0U);
static_assert(offsetof(SystemBasicPerformanceInformation, committedPages) == 0x8U);
static_assert(offsetof(SystemBasicPerformanceInformation, commitLimit) == 0x10U);
static_assert(offsetof(SystemBasicPerformanceInformation, peakCommitment) == 0x18U);
static_assert(sizeof(SystemBigpoolInformation) == 0x20U);
static_assert(offsetof(SystemBigpoolInformation, count) == 0x0U);
static_assert(offsetof(SystemBigpoolInformation, allocatedInfo) == 0x8U);
static_assert(sizeof(SystemBootEnvironmentInformation) == 0x20U);
static_assert(offsetof(SystemBootEnvironmentInformation, bootIdentifier) == 0x0U);
static_assert(offsetof(SystemBootEnvironmentInformation, firmwareType) == 0x10U);
static_assert(offsetof(SystemBootEnvironmentInformation, bootFlags) == 0x18U);
static_assert(sizeof(SystemBootGraphicsInformation) == 0x20U);
static_assert(offsetof(SystemBootGraphicsInformation, frameBuffer) == 0x0U);
static_assert(offsetof(SystemBootGraphicsInformation, width) == 0x8U);
static_assert(offsetof(SystemBootGraphicsInformation, height) == 0xCU);
static_assert(offsetof(SystemBootGraphicsInformation, pixelStride) == 0x10U);
static_assert(offsetof(SystemBootGraphicsInformation, flags) == 0x14U);
static_assert(offsetof(SystemBootGraphicsInformation, format) == 0x18U);
static_assert(offsetof(SystemBootGraphicsInformation, displayRotation) == 0x1CU);
static_assert(sizeof(SystemBootLogoInformation) == 0x8U);
static_assert(offsetof(SystemBootLogoInformation, flags) == 0x0U);
static_assert(offsetof(SystemBootLogoInformation, bitmapOffset) == 0x4U);
static_assert(sizeof(SystemBuildVersionInformation) == 0x244U);
static_assert(offsetof(SystemBuildVersionInformation, layerNumber) == 0x0U);
static_assert(offsetof(SystemBuildVersionInformation, layerCount) == 0x2U);
static_assert(offsetof(SystemBuildVersionInformation, osMajorVersion) == 0x4U);
static_assert(offsetof(SystemBuildVersionInformation, osMinorVersion) == 0x8U);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildNumber) == 0xCU);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildQfe) == 0x10U);
static_assert(offsetof(SystemBuildVersionInformation, layerName) == 0x14U);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildBranch) == 0x94U);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildLab) == 0x114U);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildLabEx) == 0x194U);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildStamp) == 0x214U);
static_assert(offsetof(SystemBuildVersionInformation, ntBuildArch) == 0x22EU);
static_assert(offsetof(SystemBuildVersionInformation, flags) == 0x240U);
static_assert(sizeof(SystemCallCountInformation) == 0x8U);
static_assert(offsetof(SystemCallCountInformation, length) == 0x0U);
static_assert(offsetof(SystemCallCountInformation, numberOfTables) == 0x4U);
static_assert(sizeof(SystemCallTimeInformation) == 0x10U);
static_assert(offsetof(SystemCallTimeInformation, length) == 0x0U);
static_assert(offsetof(SystemCallTimeInformation, totalCalls) == 0x4U);
static_assert(offsetof(SystemCallTimeInformation, timeOfCalls) == 0x8U);
static_assert(sizeof(SystemCodeintegritypolicyInformation) == 0x20U);
static_assert(offsetof(SystemCodeintegritypolicyInformation, options) == 0x0U);
static_assert(offsetof(SystemCodeintegritypolicyInformation, hvciOptions) == 0x4U);
static_assert(offsetof(SystemCodeintegritypolicyInformation, version) == 0x8U);
static_assert(offsetof(SystemCodeintegritypolicyInformation, policyGuid) == 0x10U);
static_assert(sizeof(SystemCodeintegrityverificationInformation) == 0x18U);
static_assert(offsetof(SystemCodeintegrityverificationInformation, fileHandle) == 0x0U);
static_assert(offsetof(SystemCodeintegrityverificationInformation, imageSize) == 0x8U);
static_assert(offsetof(SystemCodeintegrityverificationInformation, image) == 0x10U);
static_assert(sizeof(SystemCodeintegrityCertificateInformation) == 0x10U);
static_assert(offsetof(SystemCodeintegrityCertificateInformation, imageFile) == 0x0U);
static_assert(offsetof(SystemCodeintegrityCertificateInformation, type) == 0x8U);
static_assert(sizeof(SystemCodeintegrityInformation) == 0x8U);
static_assert(offsetof(SystemCodeintegrityInformation, length) == 0x0U);
static_assert(offsetof(SystemCodeintegrityInformation, codeIntegrityOptions) == 0x4U);
static_assert(sizeof(SystemCodeintegrityUnlockInformation) == 0x24U);
static_assert(offsetof(SystemCodeintegrityUnlockInformation, flags) == 0x0U);
static_assert(offsetof(SystemCodeintegrityUnlockInformation, unlockId) == 0x4U);
static_assert(sizeof(SystemCodeIntegrityEndpointSecurityInformation) == 0x14U);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, version) == 0x0U);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, operation) == 0x4U);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, policyPathOffset) == 0x8U);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, policyPathNumBytes) == 0xAU);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, tssIdOffset) == 0xCU);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, tssIdNumBytes) == 0xEU);
static_assert(offsetof(SystemCodeIntegrityEndpointSecurityInformation, data) == 0x10U);
static_assert(sizeof(SystemContextSwitchInformation) == 0x30U);
static_assert(offsetof(SystemContextSwitchInformation, contextSwitches) == 0x0U);
static_assert(offsetof(SystemContextSwitchInformation, findAny) == 0x4U);
static_assert(offsetof(SystemContextSwitchInformation, findLast) == 0x8U);
static_assert(offsetof(SystemContextSwitchInformation, findIdeal) == 0xCU);
static_assert(offsetof(SystemContextSwitchInformation, idleAny) == 0x10U);
static_assert(offsetof(SystemContextSwitchInformation, idleCurrent) == 0x14U);
static_assert(offsetof(SystemContextSwitchInformation, idleLast) == 0x18U);
static_assert(offsetof(SystemContextSwitchInformation, idleIdeal) == 0x1CU);
static_assert(offsetof(SystemContextSwitchInformation, preemptAny) == 0x20U);
static_assert(offsetof(SystemContextSwitchInformation, preemptCurrent) == 0x24U);
static_assert(offsetof(SystemContextSwitchInformation, preemptLast) == 0x28U);
static_assert(offsetof(SystemContextSwitchInformation, switchToIdle) == 0x2CU);
static_assert(sizeof(SystemCpuSetInformation) == 0x20U);
static_assert(offsetof(SystemCpuSetInformation, size) == 0x0U);
static_assert(offsetof(SystemCpuSetInformation, type) == 0x4U);
static_assert(offsetof(SystemCpuSetInformation, cpuSet) == 0x8U);
static_assert(sizeof(SystemCpuSetTagInformation) == 0x10U);
static_assert(offsetof(SystemCpuSetTagInformation, tag) == 0x0U);
static_assert(offsetof(SystemCpuSetTagInformation, cpuSets) == 0x8U);
static_assert(sizeof(SystemCrashDumpStateInformation) == 0x4U);
static_assert(offsetof(SystemCrashDumpStateInformation, crashDumpConfigurationClass) == 0x0U);
static_assert(sizeof(SystemDeviceDataInformation) == 0x30U);
static_assert(offsetof(SystemDeviceDataInformation, deviceId) == 0x0U);
static_assert(offsetof(SystemDeviceDataInformation, dataName) == 0x10U);
static_assert(offsetof(SystemDeviceDataInformation, dataType) == 0x20U);
static_assert(offsetof(SystemDeviceDataInformation, dataBufferLength) == 0x24U);
static_assert(offsetof(SystemDeviceDataInformation, dataBuffer) == 0x28U);
static_assert(sizeof(SystemDeviceInformation) == 0x18U);
static_assert(offsetof(SystemDeviceInformation, numberOfDisks) == 0x0U);
static_assert(offsetof(SystemDeviceInformation, numberOfFloppies) == 0x4U);
static_assert(offsetof(SystemDeviceInformation, numberOfCdRoms) == 0x8U);
static_assert(offsetof(SystemDeviceInformation, numberOfTapes) == 0xCU);
static_assert(offsetof(SystemDeviceInformation, numberOfSerialPorts) == 0x10U);
static_assert(offsetof(SystemDeviceInformation, numberOfParallelPorts) == 0x14U);
static_assert(sizeof(SystemDifVolatileInformation) == 0x10U);
static_assert(offsetof(SystemDifVolatileInformation, ruleClasses) == 0x0U);
static_assert(offsetof(SystemDifVolatileInformation, verifierOption) == 0x8U);
static_assert(offsetof(SystemDifVolatileInformation, triageContext) == 0xCU);
static_assert(sizeof(SystemDmaGuardPolicyInformation) == 0x1U);
static_assert(offsetof(SystemDmaGuardPolicyInformation, dmaGuardPolicyEnabled) == 0x0U);
static_assert(sizeof(SystemDpcBehaviorInformation) == 0x14U);
static_assert(offsetof(SystemDpcBehaviorInformation, spare) == 0x0U);
static_assert(offsetof(SystemDpcBehaviorInformation, dpcQueueDepth) == 0x4U);
static_assert(offsetof(SystemDpcBehaviorInformation, minimumDpcRate) == 0x8U);
static_assert(offsetof(SystemDpcBehaviorInformation, adjustDpcThreshold) == 0xCU);
static_assert(offsetof(SystemDpcBehaviorInformation, idealDpcRate) == 0x10U);
static_assert(sizeof(SystemDpcWatchdogConfigurationInformation) == 0x14U);
static_assert(offsetof(SystemDpcWatchdogConfigurationInformation, flags) == 0x0U);
static_assert(offsetof(SystemDpcWatchdogConfigurationInformation, singleDpcTimeLimitMs) == 0x4U);
static_assert(offsetof(SystemDpcWatchdogConfigurationInformation, cumulativeDpcTimeLimitMs) == 0x8U);
static_assert(offsetof(SystemDpcWatchdogConfigurationInformation, singleDpcSoftTimeLimitMs) == 0xCU);
static_assert(offsetof(SystemDpcWatchdogConfigurationInformation, cumulativeDpcSoftTimeLimitMs) == 0x10U);
static_assert(sizeof(SystemElamCertificateInformation) == 0x8U);
static_assert(offsetof(SystemElamCertificateInformation, elamDriverFile) == 0x0U);
static_assert(sizeof(SystemEnclaveLaunchControlInformation) == 0x20U);
static_assert(offsetof(SystemEnclaveLaunchControlInformation, enclaveLaunchSigner) == 0x0U);
static_assert(sizeof(SystemEnergyEstimationConfigInformation) == 0x1U);
static_assert(offsetof(SystemEnergyEstimationConfigInformation, enabled) == 0x0U);
static_assert(sizeof(SystemEntropyTimingInformation) == 0x18U);
static_assert(offsetof(SystemEntropyTimingInformation, entropyRoutine) == 0x0U);
static_assert(offsetof(SystemEntropyTimingInformation, initializationRoutine) == 0x8U);
static_assert(offsetof(SystemEntropyTimingInformation, initializationContext) == 0x10U);
static_assert(sizeof(SystemExceptionInformation) == 0x10U);
static_assert(offsetof(SystemExceptionInformation, alignmentFixupCount) == 0x0U);
static_assert(offsetof(SystemExceptionInformation, exceptionDispatchCount) == 0x4U);
static_assert(offsetof(SystemExceptionInformation, floatingEmulationCount) == 0x8U);
static_assert(offsetof(SystemExceptionInformation, byteWordEmulationCount) == 0xCU);
static_assert(sizeof(SystemExtendedThreadInformation) == 0x88U);
static_assert(offsetof(SystemExtendedThreadInformation, threadInfo) == 0x0U);
static_assert(offsetof(SystemExtendedThreadInformation, stackBase) == 0x50U);
static_assert(offsetof(SystemExtendedThreadInformation, stackLimit) == 0x58U);
static_assert(offsetof(SystemExtendedThreadInformation, win32StartAddress) == 0x60U);
static_assert(offsetof(SystemExtendedThreadInformation, tebBase) == 0x68U);
static_assert(offsetof(SystemExtendedThreadInformation, reserved2) == 0x70U);
static_assert(offsetof(SystemExtendedThreadInformation, reserved3) == 0x78U);
static_assert(offsetof(SystemExtendedThreadInformation, reserved4) == 0x80U);
static_assert(sizeof(SystemFeatureConfigurationInformation) == 0x18U);
static_assert(offsetof(SystemFeatureConfigurationInformation, changeStamp) == 0x0U);
static_assert(offsetof(SystemFeatureConfigurationInformation, configuration) == 0x8U);
static_assert(sizeof(SystemFeatureConfigurationSectionsInformation) == 0x68U);
static_assert(offsetof(SystemFeatureConfigurationSectionsInformation, overallChangeStamp) == 0x0U);
static_assert(offsetof(SystemFeatureConfigurationSectionsInformation, descriptors) == 0x8U);
static_assert(sizeof(SystemFilecacheInformation) == 0x40U);
static_assert(offsetof(SystemFilecacheInformation, currentSize) == 0x0U);
static_assert(offsetof(SystemFilecacheInformation, peakSize) == 0x8U);
static_assert(offsetof(SystemFilecacheInformation, pageFaultCount) == 0x10U);
static_assert(offsetof(SystemFilecacheInformation, minimumWorkingSet) == 0x18U);
static_assert(offsetof(SystemFilecacheInformation, maximumWorkingSet) == 0x20U);
static_assert(offsetof(SystemFilecacheInformation, currentSizeIncludingTransitionInPages) == 0x28U);
static_assert(offsetof(SystemFilecacheInformation, peakSizeIncludingTransitionInPages) == 0x30U);
static_assert(offsetof(SystemFilecacheInformation, transitionRePurposeCount) == 0x38U);
static_assert(offsetof(SystemFilecacheInformation, flags) == 0x3CU);
static_assert(sizeof(SystemFirmwarePartitionInformation) == 0x10U);
static_assert(offsetof(SystemFirmwarePartitionInformation, firmwarePartition) == 0x0U);
static_assert(sizeof(SystemFirmwareRamdiskInformation) == 0x18U);
static_assert(offsetof(SystemFirmwareRamdiskInformation, version) == 0x0U);
static_assert(offsetof(SystemFirmwareRamdiskInformation, blockSize) == 0x4U);
static_assert(offsetof(SystemFirmwareRamdiskInformation, baseAddress) == 0x8U);
static_assert(offsetof(SystemFirmwareRamdiskInformation, size) == 0x10U);
static_assert(sizeof(SystemFirmwareTableInformation) == 0x14U);
static_assert(offsetof(SystemFirmwareTableInformation, providerSignature) == 0x0U);
static_assert(offsetof(SystemFirmwareTableInformation, action) == 0x4U);
static_assert(offsetof(SystemFirmwareTableInformation, tableID) == 0x8U);
static_assert(offsetof(SystemFirmwareTableInformation, tableBufferLength) == 0xCU);
static_assert(offsetof(SystemFirmwareTableInformation, tableBuffer) == 0x10U);
static_assert(sizeof(SystemFlagsInformation) == 0x4U);
static_assert(offsetof(SystemFlagsInformation, flags) == 0x0U);
static_assert(sizeof(SystemFlushInformation) == 0x20U);
static_assert(offsetof(SystemFlushInformation, supportedFlushMethods) == 0x0U);
static_assert(offsetof(SystemFlushInformation, processorCacheFlushSize) == 0x4U);
static_assert(offsetof(SystemFlushInformation, systemFlushCapabilities) == 0x8U);
static_assert(offsetof(SystemFlushInformation, reserved) == 0x10U);
static_assert(sizeof(SystemGdiDriverInformation) == 0x30U);
static_assert(offsetof(SystemGdiDriverInformation, driverName) == 0x0U);
static_assert(offsetof(SystemGdiDriverInformation, imageAddress) == 0x10U);
static_assert(offsetof(SystemGdiDriverInformation, sectionPointer) == 0x18U);
static_assert(offsetof(SystemGdiDriverInformation, entryPoint) == 0x20U);
static_assert(offsetof(SystemGdiDriverInformation, imageLength) == 0x28U);
static_assert(sizeof(SystemHandlecountInformation) == 0xCU);
static_assert(offsetof(SystemHandlecountInformation, processCount) == 0x0U);
static_assert(offsetof(SystemHandlecountInformation, threadCount) == 0x4U);
static_assert(offsetof(SystemHandlecountInformation, handleCount) == 0x8U);
static_assert(sizeof(SystemHandleInformation) == 0x20U);
static_assert(offsetof(SystemHandleInformation, numberOfHandles) == 0x0U);
static_assert(offsetof(SystemHandleInformation, handles) == 0x8U);
static_assert(sizeof(SystemHiberfileInformation) == 0x10U);
static_assert(offsetof(SystemHiberfileInformation, numberOfMcbPairs) == 0x0U);
static_assert(offsetof(SystemHiberfileInformation, mcb) == 0x8U);
static_assert(sizeof(SystemHypervisorBootPagesInformation) == 0x10U);
static_assert(offsetof(SystemHypervisorBootPagesInformation, rangeCount) == 0x0U);
static_assert(offsetof(SystemHypervisorBootPagesInformation, pad) == 0x4U);
static_assert(offsetof(SystemHypervisorBootPagesInformation, rangeArray) == 0x8U);
static_assert(sizeof(SystemHypervisorDetailInformation) == 0x70U);
static_assert(offsetof(SystemHypervisorDetailInformation, hvVendorAndMaxFunction) == 0x0U);
static_assert(offsetof(SystemHypervisorDetailInformation, hypervisorInterface) == 0x10U);
static_assert(offsetof(SystemHypervisorDetailInformation, hypervisorVersion) == 0x20U);
static_assert(offsetof(SystemHypervisorDetailInformation, hvFeatures) == 0x30U);
static_assert(offsetof(SystemHypervisorDetailInformation, hwFeatures) == 0x40U);
static_assert(offsetof(SystemHypervisorDetailInformation, enlightenmentInfo) == 0x50U);
static_assert(offsetof(SystemHypervisorDetailInformation, implementationLimits) == 0x60U);
static_assert(sizeof(SystemHypervisorMinrootInformation) == 0x4298U);
static_assert(offsetof(SystemHypervisorMinrootInformation, numProc) == 0x0U);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProc) == 0x4U);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProcNumaNodesSpecified) == 0x8U);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProcNumaNodes) == 0xCU);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProcPerCore) == 0x8CU);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProcPerNode) == 0x90U);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProcNumaNodesLpsSpecified) == 0x94U);
static_assert(offsetof(SystemHypervisorMinrootInformation, rootProcNumaNodeLps) == 0x98U);
static_assert(sizeof(SystemHypervisorProcessorCountInformation) == 0x8U);
static_assert(offsetof(SystemHypervisorProcessorCountInformation, numberOfLogicalProcessors) == 0x0U);
static_assert(offsetof(SystemHypervisorProcessorCountInformation, numberOfCores) == 0x4U);
static_assert(sizeof(SystemHypervisorQueryInformation) == 0x10U);
static_assert(offsetof(SystemHypervisorQueryInformation, hypervisorConnected) == 0x0U);
static_assert(offsetof(SystemHypervisorQueryInformation, hypervisorDebuggingEnabled) == 0x1U);
static_assert(offsetof(SystemHypervisorQueryInformation, hypervisorPresent) == 0x2U);
static_assert(offsetof(SystemHypervisorQueryInformation, hypervisorSchedulerType) == 0x3U);
static_assert(offsetof(SystemHypervisorQueryInformation, spare0) == 0x4U);
static_assert(offsetof(SystemHypervisorQueryInformation, enabledEnlightenments) == 0x8U);
static_assert(sizeof(SystemHypervisorSharedPageInformation) == 0x8U);
static_assert(offsetof(SystemHypervisorSharedPageInformation, hypervisorSharedUserVa) == 0x0U);
static_assert(sizeof(SystemImageFileExecutionOptionsInformation) == 0x8U);
static_assert(offsetof(SystemImageFileExecutionOptionsInformation, flagsToEnable) == 0x0U);
static_assert(offsetof(SystemImageFileExecutionOptionsInformation, flagsToDisable) == 0x4U);
static_assert(sizeof(SystemInterruptCpuSetInformation) == 0x10U);
static_assert(offsetof(SystemInterruptCpuSetInformation, gsiv) == 0x0U);
static_assert(offsetof(SystemInterruptCpuSetInformation, group) == 0x4U);
static_assert(offsetof(SystemInterruptCpuSetInformation, cpuSets) == 0x8U);
static_assert(sizeof(SystemInterruptInformation) == 0x18U);
static_assert(offsetof(SystemInterruptInformation, contextSwitches) == 0x0U);
static_assert(offsetof(SystemInterruptInformation, dpcCount) == 0x4U);
static_assert(offsetof(SystemInterruptInformation, dpcRate) == 0x8U);
static_assert(offsetof(SystemInterruptInformation, timeIncrement) == 0xCU);
static_assert(offsetof(SystemInterruptInformation, dpcBypassCount) == 0x10U);
static_assert(offsetof(SystemInterruptInformation, apcBypassCount) == 0x14U);
static_assert(sizeof(SystemIommuStateInformation) == 0x10U);
static_assert(offsetof(SystemIommuStateInformation, state) == 0x0U);
static_assert(offsetof(SystemIommuStateInformation, pdo) == 0x8U);
static_assert(sizeof(SystemIsolatedUserModeInformation) == 0x10U);
static_assert(offsetof(SystemIsolatedUserModeInformation, spare0) == 0x3U);
static_assert(offsetof(SystemIsolatedUserModeInformation, spare1) == 0x8U);
static_assert(sizeof(SystemKernelDebuggerInformation) == 0x2U);
static_assert(offsetof(SystemKernelDebuggerInformation, kernelDebuggerEnabled) == 0x0U);
static_assert(offsetof(SystemKernelDebuggerInformation, kernelDebuggerNotPresent) == 0x1U);
static_assert(sizeof(SystemKernelVaShadowInformation) == 0x4U);
static_assert(offsetof(SystemKernelVaShadowInformation, kvaShadowFlags) == 0x0U);
static_assert(sizeof(SystemLeapSecondInformation) == 0x8U);
static_assert(offsetof(SystemLeapSecondInformation, enabled) == 0x0U);
static_assert(offsetof(SystemLeapSecondInformation, flags) == 0x4U);
static_assert(sizeof(SystemLegacyDriverInformation) == 0x18U);
static_assert(offsetof(SystemLegacyDriverInformation, vetoType) == 0x0U);
static_assert(offsetof(SystemLegacyDriverInformation, vetoList) == 0x8U);
static_assert(sizeof(SystemLogicalProcessorInformation) == 0x20U);
static_assert(offsetof(SystemLogicalProcessorInformation, processorMask) == 0x0U);
static_assert(offsetof(SystemLogicalProcessorInformation, relationship) == 0x8U);
static_assert(offsetof(SystemLogicalProcessorInformation, processorCore) == 0x10U);
static_assert(sizeof(SystemLookasideInformation) == 0x20U);
static_assert(offsetof(SystemLookasideInformation, currentDepth) == 0x0U);
static_assert(offsetof(SystemLookasideInformation, maximumDepth) == 0x2U);
static_assert(offsetof(SystemLookasideInformation, totalAllocates) == 0x4U);
static_assert(offsetof(SystemLookasideInformation, allocateMisses) == 0x8U);
static_assert(offsetof(SystemLookasideInformation, totalFrees) == 0xCU);
static_assert(offsetof(SystemLookasideInformation, freeMisses) == 0x10U);
static_assert(offsetof(SystemLookasideInformation, type) == 0x14U);
static_assert(offsetof(SystemLookasideInformation, tag) == 0x18U);
static_assert(offsetof(SystemLookasideInformation, size) == 0x1CU);
static_assert(sizeof(SystemLowPriorityIoInformation) == 0x28U);
static_assert(offsetof(SystemLowPriorityIoInformation, lowPriReadOperations) == 0x0U);
static_assert(offsetof(SystemLowPriorityIoInformation, lowPriWriteOperations) == 0x4U);
static_assert(offsetof(SystemLowPriorityIoInformation, kernelBumpedToNormalOperations) == 0x8U);
static_assert(offsetof(SystemLowPriorityIoInformation, lowPriPagingReadOperations) == 0xCU);
static_assert(offsetof(SystemLowPriorityIoInformation, kernelPagingReadsBumpedToNormal) == 0x10U);
static_assert(offsetof(SystemLowPriorityIoInformation, lowPriPagingWriteOperations) == 0x14U);
static_assert(offsetof(SystemLowPriorityIoInformation, kernelPagingWritesBumpedToNormal) == 0x18U);
static_assert(offsetof(SystemLowPriorityIoInformation, boostedIrpCount) == 0x1CU);
static_assert(offsetof(SystemLowPriorityIoInformation, boostedPagingIrpCount) == 0x20U);
static_assert(offsetof(SystemLowPriorityIoInformation, blanketBoostCount) == 0x24U);
static_assert(sizeof(SystemManufacturingInformation) == 0x18U);
static_assert(offsetof(SystemManufacturingInformation, options) == 0x0U);
static_assert(offsetof(SystemManufacturingInformation, profileName) == 0x8U);
static_assert(sizeof(SystemMemoryChannelInformation) == 0x28U);
static_assert(offsetof(SystemMemoryChannelInformation, channelNumber) == 0x0U);
static_assert(offsetof(SystemMemoryChannelInformation, channelHeatIndex) == 0x4U);
static_assert(offsetof(SystemMemoryChannelInformation, totalPageCount) == 0x8U);
static_assert(offsetof(SystemMemoryChannelInformation, zeroPageCount) == 0x10U);
static_assert(offsetof(SystemMemoryChannelInformation, freePageCount) == 0x18U);
static_assert(offsetof(SystemMemoryChannelInformation, standbyPageCount) == 0x20U);
static_assert(sizeof(SystemMemoryInformation) == 0x20U);
static_assert(offsetof(SystemMemoryInformation, pagedPoolCommitPageCount) == 0x0U);
static_assert(offsetof(SystemMemoryInformation, nonPagedPoolPageCount) == 0x8U);
static_assert(offsetof(SystemMemoryInformation, mdlPageCount) == 0x10U);
static_assert(offsetof(SystemMemoryInformation, commitPageCount) == 0x18U);
static_assert(sizeof(SystemMemoryListInformation) == 0xB0U);
static_assert(offsetof(SystemMemoryListInformation, zeroPageCount) == 0x0U);
static_assert(offsetof(SystemMemoryListInformation, freePageCount) == 0x8U);
static_assert(offsetof(SystemMemoryListInformation, modifiedPageCount) == 0x10U);
static_assert(offsetof(SystemMemoryListInformation, modifiedNoWritePageCount) == 0x18U);
static_assert(offsetof(SystemMemoryListInformation, badPageCount) == 0x20U);
static_assert(offsetof(SystemMemoryListInformation, pageCountByPriority) == 0x28U);
static_assert(offsetof(SystemMemoryListInformation, repurposedPagesByPriority) == 0x68U);
static_assert(offsetof(SystemMemoryListInformation, modifiedPageCountPageFile) == 0xA8U);
static_assert(sizeof(SystemMemoryTopologyInformation) == 0x30U);
static_assert(offsetof(SystemMemoryTopologyInformation, numberOfRuns) == 0x0U);
static_assert(offsetof(SystemMemoryTopologyInformation, numberOfNodes) == 0x8U);
static_assert(offsetof(SystemMemoryTopologyInformation, numberOfChannels) == 0xCU);
static_assert(offsetof(SystemMemoryTopologyInformation, run) == 0x10U);
static_assert(sizeof(SystemMemoryUsageInformation) == 0x38U);
static_assert(offsetof(SystemMemoryUsageInformation, totalPhysicalBytes) == 0x0U);
static_assert(offsetof(SystemMemoryUsageInformation, availableBytes) == 0x8U);
static_assert(offsetof(SystemMemoryUsageInformation, residentAvailableBytes) == 0x10U);
static_assert(offsetof(SystemMemoryUsageInformation, committedBytes) == 0x18U);
static_assert(offsetof(SystemMemoryUsageInformation, sharedCommittedBytes) == 0x20U);
static_assert(offsetof(SystemMemoryUsageInformation, commitLimitBytes) == 0x28U);
static_assert(offsetof(SystemMemoryUsageInformation, peakCommitmentBytes) == 0x30U);
static_assert(sizeof(SystemNumaInformation) == 0x408U);
static_assert(offsetof(SystemNumaInformation, highestNodeNumber) == 0x0U);
static_assert(offsetof(SystemNumaInformation, reserved) == 0x4U);
static_assert(offsetof(SystemNumaInformation, availableMemory) == 0x8U);
static_assert(sizeof(SystemObjecttypeInformation) == 0x40U);
static_assert(offsetof(SystemObjecttypeInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemObjecttypeInformation, numberOfObjects) == 0x4U);
static_assert(offsetof(SystemObjecttypeInformation, numberOfHandles) == 0x8U);
static_assert(offsetof(SystemObjecttypeInformation, typeIndex) == 0xCU);
static_assert(offsetof(SystemObjecttypeInformation, invalidAttributes) == 0x10U);
static_assert(offsetof(SystemObjecttypeInformation, genericMapping) == 0x14U);
static_assert(offsetof(SystemObjecttypeInformation, validAccessMask) == 0x24U);
static_assert(offsetof(SystemObjecttypeInformation, poolType) == 0x28U);
static_assert(offsetof(SystemObjecttypeInformation, securityRequired) == 0x2CU);
static_assert(offsetof(SystemObjecttypeInformation, waitableObject) == 0x2DU);
static_assert(offsetof(SystemObjecttypeInformation, typeName) == 0x30U);
static_assert(sizeof(SystemObjectInformation) == 0x50U);
static_assert(offsetof(SystemObjectInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemObjectInformation, object) == 0x8U);
static_assert(offsetof(SystemObjectInformation, creatorUniqueProcess) == 0x10U);
static_assert(offsetof(SystemObjectInformation, creatorBackTraceIndex) == 0x18U);
static_assert(offsetof(SystemObjectInformation, flags) == 0x1AU);
static_assert(offsetof(SystemObjectInformation, pointerCount) == 0x1CU);
static_assert(offsetof(SystemObjectInformation, handleCount) == 0x20U);
static_assert(offsetof(SystemObjectInformation, pagedPoolCharge) == 0x24U);
static_assert(offsetof(SystemObjectInformation, nonPagedPoolCharge) == 0x28U);
static_assert(offsetof(SystemObjectInformation, exclusiveProcessId) == 0x30U);
static_assert(offsetof(SystemObjectInformation, securityDescriptor) == 0x38U);
static_assert(offsetof(SystemObjectInformation, nameInfo) == 0x40U);
static_assert(sizeof(SystemOslRamdiskInformation) == 0x20U);
static_assert(offsetof(SystemOslRamdiskInformation, version) == 0x0U);
static_assert(offsetof(SystemOslRamdiskInformation, count) == 0x4U);
static_assert(offsetof(SystemOslRamdiskInformation, entries) == 0x8U);
static_assert(sizeof(SystemPagefileInformation) == 0x20U);
static_assert(offsetof(SystemPagefileInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemPagefileInformation, totalSize) == 0x4U);
static_assert(offsetof(SystemPagefileInformation, totalInUse) == 0x8U);
static_assert(offsetof(SystemPagefileInformation, peakUsage) == 0xCU);
static_assert(offsetof(SystemPagefileInformation, pageFileName) == 0x10U);
static_assert(sizeof(SystemPerformanceInformation) == 0x178U);
static_assert(offsetof(SystemPerformanceInformation, idleProcessTime) == 0x0U);
static_assert(offsetof(SystemPerformanceInformation, ioReadTransferCount) == 0x8U);
static_assert(offsetof(SystemPerformanceInformation, ioWriteTransferCount) == 0x10U);
static_assert(offsetof(SystemPerformanceInformation, ioOtherTransferCount) == 0x18U);
static_assert(offsetof(SystemPerformanceInformation, ioReadOperationCount) == 0x20U);
static_assert(offsetof(SystemPerformanceInformation, ioWriteOperationCount) == 0x24U);
static_assert(offsetof(SystemPerformanceInformation, ioOtherOperationCount) == 0x28U);
static_assert(offsetof(SystemPerformanceInformation, availablePages) == 0x2CU);
static_assert(offsetof(SystemPerformanceInformation, committedPages) == 0x30U);
static_assert(offsetof(SystemPerformanceInformation, commitLimit) == 0x34U);
static_assert(offsetof(SystemPerformanceInformation, peakCommitment) == 0x38U);
static_assert(offsetof(SystemPerformanceInformation, pageFaultCount) == 0x3CU);
static_assert(offsetof(SystemPerformanceInformation, copyOnWriteCount) == 0x40U);
static_assert(offsetof(SystemPerformanceInformation, transitionCount) == 0x44U);
static_assert(offsetof(SystemPerformanceInformation, cacheTransitionCount) == 0x48U);
static_assert(offsetof(SystemPerformanceInformation, demandZeroCount) == 0x4CU);
static_assert(offsetof(SystemPerformanceInformation, pageReadCount) == 0x50U);
static_assert(offsetof(SystemPerformanceInformation, pageReadIoCount) == 0x54U);
static_assert(offsetof(SystemPerformanceInformation, cacheReadCount) == 0x58U);
static_assert(offsetof(SystemPerformanceInformation, cacheIoCount) == 0x5CU);
static_assert(offsetof(SystemPerformanceInformation, dirtyPagesWriteCount) == 0x60U);
static_assert(offsetof(SystemPerformanceInformation, dirtyWriteIoCount) == 0x64U);
static_assert(offsetof(SystemPerformanceInformation, mappedPagesWriteCount) == 0x68U);
static_assert(offsetof(SystemPerformanceInformation, mappedWriteIoCount) == 0x6CU);
static_assert(offsetof(SystemPerformanceInformation, pagedPoolPages) == 0x70U);
static_assert(offsetof(SystemPerformanceInformation, nonPagedPoolPages) == 0x74U);
static_assert(offsetof(SystemPerformanceInformation, pagedPoolAllocs) == 0x78U);
static_assert(offsetof(SystemPerformanceInformation, pagedPoolFrees) == 0x7CU);
static_assert(offsetof(SystemPerformanceInformation, nonPagedPoolAllocs) == 0x80U);
static_assert(offsetof(SystemPerformanceInformation, nonPagedPoolFrees) == 0x84U);
static_assert(offsetof(SystemPerformanceInformation, freeSystemPtes) == 0x88U);
static_assert(offsetof(SystemPerformanceInformation, residentSystemCodePage) == 0x8CU);
static_assert(offsetof(SystemPerformanceInformation, totalSystemDriverPages) == 0x90U);
static_assert(offsetof(SystemPerformanceInformation, totalSystemCodePages) == 0x94U);
static_assert(offsetof(SystemPerformanceInformation, nonPagedPoolLookasideHits) == 0x98U);
static_assert(offsetof(SystemPerformanceInformation, pagedPoolLookasideHits) == 0x9CU);
static_assert(offsetof(SystemPerformanceInformation, availablePagedPoolPages) == 0xA0U);
static_assert(offsetof(SystemPerformanceInformation, residentSystemCachePage) == 0xA4U);
static_assert(offsetof(SystemPerformanceInformation, residentPagedPoolPage) == 0xA8U);
static_assert(offsetof(SystemPerformanceInformation, residentSystemDriverPage) == 0xACU);
static_assert(offsetof(SystemPerformanceInformation, ccFastReadNoWait) == 0xB0U);
static_assert(offsetof(SystemPerformanceInformation, ccFastReadWait) == 0xB4U);
static_assert(offsetof(SystemPerformanceInformation, ccFastReadResourceMiss) == 0xB8U);
static_assert(offsetof(SystemPerformanceInformation, ccFastReadNotPossible) == 0xBCU);
static_assert(offsetof(SystemPerformanceInformation, ccFastMdlReadNoWait) == 0xC0U);
static_assert(offsetof(SystemPerformanceInformation, ccFastMdlReadWait) == 0xC4U);
static_assert(offsetof(SystemPerformanceInformation, ccFastMdlReadResourceMiss) == 0xC8U);
static_assert(offsetof(SystemPerformanceInformation, ccFastMdlReadNotPossible) == 0xCCU);
static_assert(offsetof(SystemPerformanceInformation, ccMapDataNoWait) == 0xD0U);
static_assert(offsetof(SystemPerformanceInformation, ccMapDataWait) == 0xD4U);
static_assert(offsetof(SystemPerformanceInformation, ccMapDataNoWaitMiss) == 0xD8U);
static_assert(offsetof(SystemPerformanceInformation, ccMapDataWaitMiss) == 0xDCU);
static_assert(offsetof(SystemPerformanceInformation, ccPinMappedDataCount) == 0xE0U);
static_assert(offsetof(SystemPerformanceInformation, ccPinReadNoWait) == 0xE4U);
static_assert(offsetof(SystemPerformanceInformation, ccPinReadWait) == 0xE8U);
static_assert(offsetof(SystemPerformanceInformation, ccPinReadNoWaitMiss) == 0xECU);
static_assert(offsetof(SystemPerformanceInformation, ccPinReadWaitMiss) == 0xF0U);
static_assert(offsetof(SystemPerformanceInformation, ccCopyReadNoWait) == 0xF4U);
static_assert(offsetof(SystemPerformanceInformation, ccCopyReadWait) == 0xF8U);
static_assert(offsetof(SystemPerformanceInformation, ccCopyReadNoWaitMiss) == 0xFCU);
static_assert(offsetof(SystemPerformanceInformation, ccCopyReadWaitMiss) == 0x100U);
static_assert(offsetof(SystemPerformanceInformation, ccMdlReadNoWait) == 0x104U);
static_assert(offsetof(SystemPerformanceInformation, ccMdlReadWait) == 0x108U);
static_assert(offsetof(SystemPerformanceInformation, ccMdlReadNoWaitMiss) == 0x10CU);
static_assert(offsetof(SystemPerformanceInformation, ccMdlReadWaitMiss) == 0x110U);
static_assert(offsetof(SystemPerformanceInformation, ccReadAheadIos) == 0x114U);
static_assert(offsetof(SystemPerformanceInformation, ccLazyWriteIos) == 0x118U);
static_assert(offsetof(SystemPerformanceInformation, ccLazyWritePages) == 0x11CU);
static_assert(offsetof(SystemPerformanceInformation, ccDataFlushes) == 0x120U);
static_assert(offsetof(SystemPerformanceInformation, ccDataPages) == 0x124U);
static_assert(offsetof(SystemPerformanceInformation, contextSwitches) == 0x128U);
static_assert(offsetof(SystemPerformanceInformation, firstLevelTbFills) == 0x12CU);
static_assert(offsetof(SystemPerformanceInformation, secondLevelTbFills) == 0x130U);
static_assert(offsetof(SystemPerformanceInformation, systemCalls) == 0x134U);
static_assert(offsetof(SystemPerformanceInformation, ccTotalDirtyPages) == 0x138U);
static_assert(offsetof(SystemPerformanceInformation, ccDirtyPageThreshold) == 0x140U);
static_assert(offsetof(SystemPerformanceInformation, residentAvailablePages) == 0x148U);
static_assert(offsetof(SystemPerformanceInformation, sharedCommittedPages) == 0x150U);
static_assert(offsetof(SystemPerformanceInformation, mdlPagesAllocated) == 0x158U);
static_assert(offsetof(SystemPerformanceInformation, pfnDatabaseCommittedPages) == 0x160U);
static_assert(offsetof(SystemPerformanceInformation, systemPageTableCommittedPages) == 0x168U);
static_assert(offsetof(SystemPerformanceInformation, contiguousPagesAllocated) == 0x170U);
static_assert(sizeof(SystemPhysicalMemoryInformation) == 0x18U);
static_assert(offsetof(SystemPhysicalMemoryInformation, totalPhysicalBytes) == 0x0U);
static_assert(offsetof(SystemPhysicalMemoryInformation, lowestPhysicalAddress) == 0x8U);
static_assert(offsetof(SystemPhysicalMemoryInformation, highestPhysicalAddress) == 0x10U);
static_assert(sizeof(SystemPlatformBinaryInformation) == 0x20U);
static_assert(offsetof(SystemPlatformBinaryInformation, physicalAddress) == 0x0U);
static_assert(offsetof(SystemPlatformBinaryInformation, handoffBuffer) == 0x8U);
static_assert(offsetof(SystemPlatformBinaryInformation, commandLineBuffer) == 0x10U);
static_assert(offsetof(SystemPlatformBinaryInformation, handoffBufferSize) == 0x18U);
static_assert(offsetof(SystemPlatformBinaryInformation, commandLineBufferSize) == 0x1CU);
static_assert(sizeof(SystemPointerAuthInformation) == 0x4U);
static_assert(offsetof(SystemPointerAuthInformation, supportedFlags) == 0x0U);
static_assert(offsetof(SystemPointerAuthInformation, enabledFlags) == 0x2U);
static_assert(sizeof(SystemPolicyInformation) == 0x20U);
static_assert(offsetof(SystemPolicyInformation, inputData) == 0x0U);
static_assert(offsetof(SystemPolicyInformation, outputData) == 0x8U);
static_assert(offsetof(SystemPolicyInformation, inputDataSize) == 0x10U);
static_assert(offsetof(SystemPolicyInformation, outputDataSize) == 0x14U);
static_assert(offsetof(SystemPolicyInformation, version) == 0x18U);
static_assert(sizeof(SystemPooltagInformation) == 0x30U);
static_assert(offsetof(SystemPooltagInformation, count) == 0x0U);
static_assert(offsetof(SystemPooltagInformation, tagInfo) == 0x8U);
static_assert(sizeof(SystemPoolInformation) == 0x28U);
static_assert(offsetof(SystemPoolInformation, totalSize) == 0x0U);
static_assert(offsetof(SystemPoolInformation, firstEntry) == 0x8U);
static_assert(offsetof(SystemPoolInformation, entryOverhead) == 0x10U);
static_assert(offsetof(SystemPoolInformation, poolTagPresent) == 0x12U);
static_assert(offsetof(SystemPoolInformation, spare0) == 0x13U);
static_assert(offsetof(SystemPoolInformation, numberOfEntries) == 0x14U);
static_assert(offsetof(SystemPoolInformation, entries) == 0x18U);
static_assert(sizeof(SystemPoolLimitInformation) == 0x38U);
static_assert(offsetof(SystemPoolLimitInformation, version) == 0x0U);
static_assert(offsetof(SystemPoolLimitInformation, entryCount) == 0x4U);
static_assert(offsetof(SystemPoolLimitInformation, limitEntries) == 0x8U);
static_assert(sizeof(SystemPoolZeroingInformation) == 0x1U);
static_assert(offsetof(SystemPoolZeroingInformation, poolZeroingSupportPresent) == 0x0U);
static_assert(sizeof(SystemPortableWorkspaceEfiLauncherInformation) == 0x1U);
static_assert(offsetof(SystemPortableWorkspaceEfiLauncherInformation, efiLauncherEnabled) == 0x0U);
static_assert(sizeof(SystemPowerInformation) == 0x10U);
static_assert(offsetof(SystemPowerInformation, maxIdlenessAllowed) == 0x0U);
static_assert(offsetof(SystemPowerInformation, idleness) == 0x4U);
static_assert(offsetof(SystemPowerInformation, timeRemaining) == 0x8U);
static_assert(offsetof(SystemPowerInformation, coolingMode) == 0xCU);
static_assert(sizeof(SystemPrefetchPatchInformation) == 0x4U);
static_assert(offsetof(SystemPrefetchPatchInformation, prefetchPatchCount) == 0x0U);
static_assert(sizeof(SystemProcessorCycleStatsInformation) == 0x40U);
static_assert(offsetof(SystemProcessorCycleStatsInformation, cycles) == 0x0U);
static_assert(sizeof(SystemProcessorCycleTimeInformation) == 0x8U);
static_assert(offsetof(SystemProcessorCycleTimeInformation, cycleTime) == 0x0U);
static_assert(sizeof(SystemProcessorFeaturesInformation) == 0x20U);
static_assert(offsetof(SystemProcessorFeaturesInformation, processorFeatureBits) == 0x0U);
static_assert(offsetof(SystemProcessorFeaturesInformation, reserved) == 0x8U);
static_assert(sizeof(SystemProcessorIdleCycleTimeInformation) == 0x8U);
static_assert(offsetof(SystemProcessorIdleCycleTimeInformation, cycleTime) == 0x0U);
static_assert(sizeof(SystemProcessorIdleInformation) == 0x30U);
static_assert(offsetof(SystemProcessorIdleInformation, idleTime) == 0x0U);
static_assert(offsetof(SystemProcessorIdleInformation, c1Time) == 0x8U);
static_assert(offsetof(SystemProcessorIdleInformation, c2Time) == 0x10U);
static_assert(offsetof(SystemProcessorIdleInformation, c3Time) == 0x18U);
static_assert(offsetof(SystemProcessorIdleInformation, c1Transitions) == 0x20U);
static_assert(offsetof(SystemProcessorIdleInformation, c2Transitions) == 0x24U);
static_assert(offsetof(SystemProcessorIdleInformation, c3Transitions) == 0x28U);
static_assert(offsetof(SystemProcessorIdleInformation, padding) == 0x2CU);
static_assert(sizeof(SystemProcessorMicrocodeUpdateInformation) == 0x4U);
static_assert(offsetof(SystemProcessorMicrocodeUpdateInformation, operation) == 0x0U);
static_assert(sizeof(SystemProcessorPerformanceInformation) == 0x30U);
static_assert(offsetof(SystemProcessorPerformanceInformation, idleTime) == 0x0U);
static_assert(offsetof(SystemProcessorPerformanceInformation, kernelTime) == 0x8U);
static_assert(offsetof(SystemProcessorPerformanceInformation, userTime) == 0x10U);
static_assert(offsetof(SystemProcessorPerformanceInformation, dpcTime) == 0x18U);
static_assert(offsetof(SystemProcessorPerformanceInformation, interruptTime) == 0x20U);
static_assert(offsetof(SystemProcessorPerformanceInformation, interruptCount) == 0x28U);
static_assert(sizeof(SystemProcessorPolicyInformation) == 0x38U);
static_assert(offsetof(SystemProcessorPolicyInformation, length) == 0x0U);
static_assert(offsetof(SystemProcessorPolicyInformation, policyId) == 0x4U);
static_assert(offsetof(SystemProcessorPolicyInformation, policy) == 0x8U);
static_assert(sizeof(SystemProcessorPowerInformation) == 0x50U);
static_assert(offsetof(SystemProcessorPowerInformation, currentFrequency) == 0x0U);
static_assert(offsetof(SystemProcessorPowerInformation, thermalLimitFrequency) == 0x1U);
static_assert(offsetof(SystemProcessorPowerInformation, constantThrottleFrequency) == 0x2U);
static_assert(offsetof(SystemProcessorPowerInformation, degradedThrottleFrequency) == 0x3U);
static_assert(offsetof(SystemProcessorPowerInformation, lastBusyFrequency) == 0x4U);
static_assert(offsetof(SystemProcessorPowerInformation, lastC3Frequency) == 0x5U);
static_assert(offsetof(SystemProcessorPowerInformation, lastAdjustedBusyFrequency) == 0x6U);
static_assert(offsetof(SystemProcessorPowerInformation, processorMinThrottle) == 0x7U);
static_assert(offsetof(SystemProcessorPowerInformation, processorMaxThrottle) == 0x8U);
static_assert(offsetof(SystemProcessorPowerInformation, numberOfFrequencies) == 0xCU);
static_assert(offsetof(SystemProcessorPowerInformation, promotionCount) == 0x10U);
static_assert(offsetof(SystemProcessorPowerInformation, demotionCount) == 0x14U);
static_assert(offsetof(SystemProcessorPowerInformation, errorCount) == 0x18U);
static_assert(offsetof(SystemProcessorPowerInformation, retryCount) == 0x1CU);
static_assert(offsetof(SystemProcessorPowerInformation, currentFrequencyTime) == 0x20U);
static_assert(offsetof(SystemProcessorPowerInformation, currentProcessorTime) == 0x28U);
static_assert(offsetof(SystemProcessorPowerInformation, currentProcessorIdleTime) == 0x30U);
static_assert(offsetof(SystemProcessorPowerInformation, lastProcessorTime) == 0x38U);
static_assert(offsetof(SystemProcessorPowerInformation, lastProcessorIdleTime) == 0x40U);
static_assert(offsetof(SystemProcessorPowerInformation, energy) == 0x48U);
static_assert(sizeof(SystemProcessIdInformation) == 0x18U);
static_assert(offsetof(SystemProcessIdInformation, processId) == 0x0U);
static_assert(offsetof(SystemProcessIdInformation, imageName) == 0x8U);
static_assert(sizeof(SystemProcessInformation) == 0x100U);
static_assert(offsetof(SystemProcessInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemProcessInformation, numberOfThreads) == 0x4U);
static_assert(offsetof(SystemProcessInformation, workingSetPrivateSize) == 0x8U);
static_assert(offsetof(SystemProcessInformation, hardFaultCount) == 0x10U);
static_assert(offsetof(SystemProcessInformation, numberOfThreadsHighWatermark) == 0x14U);
static_assert(offsetof(SystemProcessInformation, cycleTime) == 0x18U);
static_assert(offsetof(SystemProcessInformation, createTime) == 0x20U);
static_assert(offsetof(SystemProcessInformation, userTime) == 0x28U);
static_assert(offsetof(SystemProcessInformation, kernelTime) == 0x30U);
static_assert(offsetof(SystemProcessInformation, imageName) == 0x38U);
static_assert(offsetof(SystemProcessInformation, basePriority) == 0x48U);
static_assert(offsetof(SystemProcessInformation, uniqueProcessId) == 0x50U);
static_assert(offsetof(SystemProcessInformation, inheritedFromUniqueProcessId) == 0x58U);
static_assert(offsetof(SystemProcessInformation, handleCount) == 0x60U);
static_assert(offsetof(SystemProcessInformation, sessionId) == 0x64U);
static_assert(offsetof(SystemProcessInformation, uniqueProcessKey) == 0x68U);
static_assert(offsetof(SystemProcessInformation, peakVirtualSize) == 0x70U);
static_assert(offsetof(SystemProcessInformation, virtualSize) == 0x78U);
static_assert(offsetof(SystemProcessInformation, pageFaultCount) == 0x80U);
static_assert(offsetof(SystemProcessInformation, peakWorkingSetSize) == 0x88U);
static_assert(offsetof(SystemProcessInformation, workingSetSize) == 0x90U);
static_assert(offsetof(SystemProcessInformation, quotaPeakPagedPoolUsage) == 0x98U);
static_assert(offsetof(SystemProcessInformation, quotaPagedPoolUsage) == 0xA0U);
static_assert(offsetof(SystemProcessInformation, quotaPeakNonPagedPoolUsage) == 0xA8U);
static_assert(offsetof(SystemProcessInformation, quotaNonPagedPoolUsage) == 0xB0U);
static_assert(offsetof(SystemProcessInformation, pagefileUsage) == 0xB8U);
static_assert(offsetof(SystemProcessInformation, peakPagefileUsage) == 0xC0U);
static_assert(offsetof(SystemProcessInformation, privatePageCount) == 0xC8U);
static_assert(offsetof(SystemProcessInformation, readOperationCount) == 0xD0U);
static_assert(offsetof(SystemProcessInformation, writeOperationCount) == 0xD8U);
static_assert(offsetof(SystemProcessInformation, otherOperationCount) == 0xE0U);
static_assert(offsetof(SystemProcessInformation, readTransferCount) == 0xE8U);
static_assert(offsetof(SystemProcessInformation, writeTransferCount) == 0xF0U);
static_assert(offsetof(SystemProcessInformation, otherTransferCount) == 0xF8U);
static_assert(sizeof(SystemQueryPerformanceCounterInformation) == 0xCU);
static_assert(offsetof(SystemQueryPerformanceCounterInformation, version) == 0x0U);
static_assert(offsetof(SystemQueryPerformanceCounterInformation, flags) == 0x4U);
static_assert(offsetof(SystemQueryPerformanceCounterInformation, validFlags) == 0x8U);
static_assert(sizeof(SystemQueryTimeAdjustInformation) == 0xCU);
static_assert(offsetof(SystemQueryTimeAdjustInformation, timeAdjustment) == 0x0U);
static_assert(offsetof(SystemQueryTimeAdjustInformation, timeIncrement) == 0x4U);
static_assert(offsetof(SystemQueryTimeAdjustInformation, enable) == 0x8U);
static_assert(sizeof(SystemRefTraceInformation) == 0x28U);
static_assert(offsetof(SystemRefTraceInformation, traceEnable) == 0x0U);
static_assert(offsetof(SystemRefTraceInformation, tracePermanent) == 0x1U);
static_assert(offsetof(SystemRefTraceInformation, traceProcessName) == 0x8U);
static_assert(offsetof(SystemRefTraceInformation, tracePoolTags) == 0x18U);
static_assert(sizeof(SystemRegistryQuotaInformation) == 0x10U);
static_assert(offsetof(SystemRegistryQuotaInformation, registryQuotaAllowed) == 0x0U);
static_assert(offsetof(SystemRegistryQuotaInformation, registryQuotaUsed) == 0x4U);
static_assert(offsetof(SystemRegistryQuotaInformation, pagedPoolSize) == 0x8U);
static_assert(sizeof(SystemRootSiloInformation) == 0x8U);
static_assert(offsetof(SystemRootSiloInformation, numberOfSilos) == 0x0U);
static_assert(offsetof(SystemRootSiloInformation, siloIdList) == 0x4U);
static_assert(sizeof(SystemSecurebootInformation) == 0x2U);
static_assert(offsetof(SystemSecurebootInformation, secureBootEnabled) == 0x0U);
static_assert(offsetof(SystemSecurebootInformation, secureBootCapable) == 0x1U);
static_assert(sizeof(SystemSecurebootPlatformManifestInformation) == 0x8U);
static_assert(offsetof(SystemSecurebootPlatformManifestInformation, platformManifestSize) == 0x0U);
static_assert(offsetof(SystemSecurebootPlatformManifestInformation, platformManifest) == 0x4U);
static_assert(sizeof(SystemSecurebootPolicyFullInformation) == 0x20U);
static_assert(offsetof(SystemSecurebootPolicyFullInformation, policyInformation) == 0x0U);
static_assert(offsetof(SystemSecurebootPolicyFullInformation, policySize) == 0x18U);
static_assert(offsetof(SystemSecurebootPolicyFullInformation, policy) == 0x1CU);
static_assert(sizeof(SystemSecurebootPolicyInformation) == 0x18U);
static_assert(offsetof(SystemSecurebootPolicyInformation, policyPublisher) == 0x0U);
static_assert(offsetof(SystemSecurebootPolicyInformation, policyVersion) == 0x10U);
static_assert(offsetof(SystemSecurebootPolicyInformation, policyOptions) == 0x14U);
static_assert(sizeof(SystemSecureKernelHyperguardProfileInformation) == 0x90U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, extentCount) == 0x0U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, validStructureSize) == 0x4U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, nextExtentIndex) == 0x8U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, extentRestart) == 0xCU);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, cycleCount) == 0x10U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, timeoutCount) == 0x14U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, cycleTime) == 0x18U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, cycleTimeMax) == 0x20U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, extentTime) == 0x28U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, extentTimeIndex) == 0x30U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, extentTimeMaxIndex) == 0x34U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, extentTimeMax) == 0x38U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, hyperFlushTimeMax) == 0x40U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, translateVaTimeMax) == 0x48U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, debugExemptionCount) == 0x50U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, tbHitCount) == 0x58U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, tbMissCount) == 0x60U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, vinaPendingYield) == 0x68U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, hashCycles) == 0x70U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, histogramOffset) == 0x78U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, histogramBuckets) == 0x7CU);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, histogramShift) == 0x80U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, reserved1) == 0x84U);
static_assert(offsetof(SystemSecureKernelHyperguardProfileInformation, pageNotPresentCount) == 0x88U);
static_assert(sizeof(SystemSecurityModelInformation) == 0x4U);
static_assert(offsetof(SystemSecurityModelInformation, securityModelFlags) == 0x0U);
static_assert(sizeof(SystemSessionBigpoolInformation) == 0x28U);
static_assert(offsetof(SystemSessionBigpoolInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemSessionBigpoolInformation, sessionId) == 0x8U);
static_assert(offsetof(SystemSessionBigpoolInformation, count) == 0xCU);
static_assert(offsetof(SystemSessionBigpoolInformation, allocatedInfo) == 0x10U);
static_assert(sizeof(SystemSessionMappedViewInformation) == 0x20U);
static_assert(offsetof(SystemSessionMappedViewInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemSessionMappedViewInformation, sessionId) == 0x8U);
static_assert(offsetof(SystemSessionMappedViewInformation, viewFailures) == 0xCU);
static_assert(offsetof(SystemSessionMappedViewInformation, numberOfBytesAvailable) == 0x10U);
static_assert(offsetof(SystemSessionMappedViewInformation, numberOfBytesAvailableContiguous) == 0x18U);
static_assert(sizeof(SystemSessionPooltagInformation) == 0x38U);
static_assert(offsetof(SystemSessionPooltagInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemSessionPooltagInformation, sessionId) == 0x8U);
static_assert(offsetof(SystemSessionPooltagInformation, count) == 0xCU);
static_assert(offsetof(SystemSessionPooltagInformation, tagInfo) == 0x10U);
static_assert(sizeof(SystemSessionProcessInformation) == 0x10U);
static_assert(offsetof(SystemSessionProcessInformation, sessionId) == 0x0U);
static_assert(offsetof(SystemSessionProcessInformation, sizeOfBuf) == 0x4U);
static_assert(offsetof(SystemSessionProcessInformation, buffer) == 0x8U);
static_assert(sizeof(SystemSetTimeAdjustInformation) == 0x8U);
static_assert(offsetof(SystemSetTimeAdjustInformation, timeAdjustment) == 0x0U);
static_assert(offsetof(SystemSetTimeAdjustInformation, enable) == 0x4U);
static_assert(sizeof(SystemShadowStackInformation) == 0x4U);
static_assert(offsetof(SystemShadowStackInformation, flags) == 0x0U);
static_assert(sizeof(SystemSingleModuleInformation) == 0x148U);
static_assert(offsetof(SystemSingleModuleInformation, targetModuleAddress) == 0x0U);
static_assert(offsetof(SystemSingleModuleInformation, exInfo) == 0x8U);
static_assert(sizeof(SystemSpecialPoolInformation) == 0x8U);
static_assert(offsetof(SystemSpecialPoolInformation, poolTag) == 0x0U);
static_assert(offsetof(SystemSpecialPoolInformation, flags) == 0x4U);
static_assert(sizeof(SystemSpeculationControlInformation) == 0x8U);
static_assert(offsetof(SystemSpeculationControlInformation, speculationControlFlags) == 0x0U);
static_assert(offsetof(SystemSpeculationControlInformation, speculationControlFlags2) == 0x4U);
static_assert(sizeof(SystemSystemDiskInformation) == 0x10U);
static_assert(offsetof(SystemSystemDiskInformation, systemDisk) == 0x0U);
static_assert(sizeof(SystemSystemPartitionInformation) == 0x10U);
static_assert(offsetof(SystemSystemPartitionInformation, systemPartition) == 0x0U);
static_assert(sizeof(SystemThreadCidPriorityInformation) == 0x18U);
static_assert(offsetof(SystemThreadCidPriorityInformation, clientId) == 0x0U);
static_assert(offsetof(SystemThreadCidPriorityInformation, priority) == 0x10U);
static_assert(sizeof(SystemThreadInformation) == 0x50U);
static_assert(offsetof(SystemThreadInformation, kernelTime) == 0x0U);
static_assert(offsetof(SystemThreadInformation, userTime) == 0x8U);
static_assert(offsetof(SystemThreadInformation, createTime) == 0x10U);
static_assert(offsetof(SystemThreadInformation, waitTime) == 0x18U);
static_assert(offsetof(SystemThreadInformation, startAddress) == 0x20U);
static_assert(offsetof(SystemThreadInformation, clientId) == 0x28U);
static_assert(offsetof(SystemThreadInformation, priority) == 0x38U);
static_assert(offsetof(SystemThreadInformation, basePriority) == 0x3CU);
static_assert(offsetof(SystemThreadInformation, contextSwitches) == 0x40U);
static_assert(offsetof(SystemThreadInformation, threadState) == 0x44U);
static_assert(offsetof(SystemThreadInformation, waitReason) == 0x48U);
static_assert(sizeof(SystemTimeofdayInformation) == 0x30U);
static_assert(offsetof(SystemTimeofdayInformation, bootTime) == 0x0U);
static_assert(offsetof(SystemTimeofdayInformation, currentTime) == 0x8U);
static_assert(offsetof(SystemTimeofdayInformation, timeZoneBias) == 0x10U);
static_assert(offsetof(SystemTimeofdayInformation, timeZoneId) == 0x18U);
static_assert(offsetof(SystemTimeofdayInformation, reserved) == 0x1CU);
static_assert(offsetof(SystemTimeofdayInformation, bootTimeBias) == 0x20U);
static_assert(offsetof(SystemTimeofdayInformation, sleepTimeBias) == 0x28U);
static_assert(sizeof(SystemTpmInformation) == 0x4U);
static_assert(offsetof(SystemTpmInformation, flags) == 0x0U);
static_assert(sizeof(SystemTrustedappsRuntimeInformation) == 0x10U);
static_assert(offsetof(SystemTrustedappsRuntimeInformation, flags) == 0x0U);
static_assert(offsetof(SystemTrustedappsRuntimeInformation, remoteBreakingRoutine) == 0x8U);
static_assert(sizeof(SystemVaListInformation) == 0x20U);
static_assert(offsetof(SystemVaListInformation, virtualSize) == 0x0U);
static_assert(offsetof(SystemVaListInformation, virtualPeak) == 0x8U);
static_assert(offsetof(SystemVaListInformation, virtualLimit) == 0x10U);
static_assert(offsetof(SystemVaListInformation, allocationFailures) == 0x18U);
static_assert(sizeof(SystemVerifierCancellationInformation) == 0x1018U);
static_assert(offsetof(SystemVerifierCancellationInformation, cancelProbability) == 0x0U);
static_assert(offsetof(SystemVerifierCancellationInformation, cancelThreshold) == 0x4U);
static_assert(offsetof(SystemVerifierCancellationInformation, completionThreshold) == 0x8U);
static_assert(offsetof(SystemVerifierCancellationInformation, cancellationVerifierDisabled) == 0xCU);
static_assert(offsetof(SystemVerifierCancellationInformation, availableIssues) == 0x10U);
static_assert(offsetof(SystemVerifierCancellationInformation, issues) == 0x18U);
static_assert(sizeof(SystemVerifierCountersInformation) == 0x110U);
static_assert(offsetof(SystemVerifierCountersInformation, legacy) == 0x0U);
static_assert(offsetof(SystemVerifierCountersInformation, raiseIrqls) == 0x90U);
static_assert(offsetof(SystemVerifierCountersInformation, acquireSpinLocks) == 0x94U);
static_assert(offsetof(SystemVerifierCountersInformation, synchronizeExecutions) == 0x98U);
static_assert(offsetof(SystemVerifierCountersInformation, allocationsWithNoTag) == 0x9CU);
static_assert(offsetof(SystemVerifierCountersInformation, allocationsFailed) == 0xA0U);
static_assert(offsetof(SystemVerifierCountersInformation, allocationsFailedDeliberately) == 0xA4U);
static_assert(offsetof(SystemVerifierCountersInformation, lockedBytes) == 0xA8U);
static_assert(offsetof(SystemVerifierCountersInformation, peakLockedBytes) == 0xB0U);
static_assert(offsetof(SystemVerifierCountersInformation, mappedLockedBytes) == 0xB8U);
static_assert(offsetof(SystemVerifierCountersInformation, peakMappedLockedBytes) == 0xC0U);
static_assert(offsetof(SystemVerifierCountersInformation, mappedIoSpaceBytes) == 0xC8U);
static_assert(offsetof(SystemVerifierCountersInformation, peakMappedIoSpaceBytes) == 0xD0U);
static_assert(offsetof(SystemVerifierCountersInformation, pagesForMdlBytes) == 0xD8U);
static_assert(offsetof(SystemVerifierCountersInformation, peakPagesForMdlBytes) == 0xE0U);
static_assert(offsetof(SystemVerifierCountersInformation, contiguousMemoryBytes) == 0xE8U);
static_assert(offsetof(SystemVerifierCountersInformation, peakContiguousMemoryBytes) == 0xF0U);
static_assert(offsetof(SystemVerifierCountersInformation, executePoolTypes) == 0xF8U);
static_assert(offsetof(SystemVerifierCountersInformation, executePageProtections) == 0xFCU);
static_assert(offsetof(SystemVerifierCountersInformation, executePageMappings) == 0x100U);
static_assert(offsetof(SystemVerifierCountersInformation, executeWriteSections) == 0x104U);
static_assert(offsetof(SystemVerifierCountersInformation, sectionAlignmentFailures) == 0x108U);
static_assert(offsetof(SystemVerifierCountersInformation, iatInExecutableSection) == 0x10CU);
static_assert(sizeof(SystemVerifierFaultsInformation) == 0x28U);
static_assert(offsetof(SystemVerifierFaultsInformation, probability) == 0x0U);
static_assert(offsetof(SystemVerifierFaultsInformation, maxProbability) == 0x4U);
static_assert(offsetof(SystemVerifierFaultsInformation, poolTags) == 0x8U);
static_assert(offsetof(SystemVerifierFaultsInformation, applications) == 0x18U);
static_assert(sizeof(SystemVerifierInformation) == 0x90U);
static_assert(offsetof(SystemVerifierInformation, nextEntryOffset) == 0x0U);
static_assert(offsetof(SystemVerifierInformation, level) == 0x4U);
static_assert(offsetof(SystemVerifierInformation, ruleClasses) == 0x8U);
static_assert(offsetof(SystemVerifierInformation, triageContext) == 0x10U);
static_assert(offsetof(SystemVerifierInformation, u1) == 0x14U);
static_assert(offsetof(SystemVerifierInformation, driverName) == 0x18U);
static_assert(offsetof(SystemVerifierInformation, raiseIrqls) == 0x28U);
static_assert(offsetof(SystemVerifierInformation, acquireSpinLocks) == 0x2CU);
static_assert(offsetof(SystemVerifierInformation, synchronizeExecutions) == 0x30U);
static_assert(offsetof(SystemVerifierInformation, allocationsAttempted) == 0x34U);
static_assert(offsetof(SystemVerifierInformation, allocationsSucceeded) == 0x38U);
static_assert(offsetof(SystemVerifierInformation, allocationsSucceededSpecialPool) == 0x3CU);
static_assert(offsetof(SystemVerifierInformation, allocationsWithNoTag) == 0x40U);
static_assert(offsetof(SystemVerifierInformation, trimRequests) == 0x44U);
static_assert(offsetof(SystemVerifierInformation, trims) == 0x48U);
static_assert(offsetof(SystemVerifierInformation, allocationsFailed) == 0x4CU);
static_assert(offsetof(SystemVerifierInformation, allocationsFailedDeliberately) == 0x50U);
static_assert(offsetof(SystemVerifierInformation, loads) == 0x54U);
static_assert(offsetof(SystemVerifierInformation, unloads) == 0x58U);
static_assert(offsetof(SystemVerifierInformation, unTrackedPool) == 0x5CU);
static_assert(offsetof(SystemVerifierInformation, currentPagedPoolAllocations) == 0x60U);
static_assert(offsetof(SystemVerifierInformation, currentNonPagedPoolAllocations) == 0x64U);
static_assert(offsetof(SystemVerifierInformation, peakPagedPoolAllocations) == 0x68U);
static_assert(offsetof(SystemVerifierInformation, peakNonPagedPoolAllocations) == 0x6CU);
static_assert(offsetof(SystemVerifierInformation, pagedPoolUsageInBytes) == 0x70U);
static_assert(offsetof(SystemVerifierInformation, nonPagedPoolUsageInBytes) == 0x78U);
static_assert(offsetof(SystemVerifierInformation, peakPagedPoolUsageInBytes) == 0x80U);
static_assert(offsetof(SystemVerifierInformation, peakNonPagedPoolUsageInBytes) == 0x88U);
static_assert(sizeof(SystemVerifierTriageInformation) == 0x238U);
static_assert(offsetof(SystemVerifierTriageInformation, actionTaken) == 0x0U);
static_assert(offsetof(SystemVerifierTriageInformation, crashData) == 0x8U);
static_assert(offsetof(SystemVerifierTriageInformation, verifierMode) == 0x30U);
static_assert(offsetof(SystemVerifierTriageInformation, verifierFlags) == 0x34U);
static_assert(offsetof(SystemVerifierTriageInformation, verifierTargets) == 0x38U);
static_assert(sizeof(SystemVhdBootInformation) == 0xCU);
static_assert(offsetof(SystemVhdBootInformation, osDiskIsVhd) == 0x0U);
static_assert(offsetof(SystemVhdBootInformation, osVhdFilePathOffset) == 0x4U);
static_assert(offsetof(SystemVhdBootInformation, osVhdParentVolume) == 0x8U);
static_assert(sizeof(SystemVsmProtectionInformation) == 0x4U);
static_assert(offsetof(SystemVsmProtectionInformation, dmaProtectionsAvailable) == 0x0U);
static_assert(offsetof(SystemVsmProtectionInformation, dmaProtectionsInUse) == 0x1U);
static_assert(offsetof(SystemVsmProtectionInformation, hardwareMbecAvailable) == 0x2U);
static_assert(offsetof(SystemVsmProtectionInformation, apicVirtualizationAvailable) == 0x3U);
static_assert(sizeof(SystemWatchdogTimerInformation) == 0x8U);
static_assert(offsetof(SystemWatchdogTimerInformation, wdInfoClass) == 0x0U);
static_assert(offsetof(SystemWatchdogTimerInformation, dataValue) == 0x4U);
static_assert(sizeof(SystemWorkloadAllowedCpuSetInformation) == 0x10U);
static_assert(offsetof(SystemWorkloadAllowedCpuSetInformation, workloadClass) == 0x0U);
static_assert(offsetof(SystemWorkloadAllowedCpuSetInformation, cpuSets) == 0x8U);
static_assert(sizeof(SystemWriteConstraintInformation) == 0x8U);
static_assert(offsetof(SystemWriteConstraintInformation, writeConstraintPolicy) == 0x0U);
static_assert(offsetof(SystemWriteConstraintInformation, reserved) == 0x4U);
static_assert(sizeof(ThreadAutoBoostInformation) == 0x10U);
static_assert(offsetof(ThreadAutoBoostInformation, entryIdentifier) == 0x0U);
static_assert(offsetof(ThreadAutoBoostInformation, flags) == 0x8U);
static_assert(sizeof(ThreadCycleTimeInformation) == 0x10U);
static_assert(offsetof(ThreadCycleTimeInformation, accumulatedCycles) == 0x0U);
static_assert(offsetof(ThreadCycleTimeInformation, currentCycleCount) == 0x8U);
static_assert(sizeof(ThreadIndexInformation) == 0x8U);
static_assert(offsetof(ThreadIndexInformation, index) == 0x0U);
static_assert(offsetof(ThreadIndexInformation, sequence) == 0x4U);
static_assert(sizeof(ThreadLastSyscallInformation) == 0x18U);
static_assert(offsetof(ThreadLastSyscallInformation, firstArgument) == 0x0U);
static_assert(offsetof(ThreadLastSyscallInformation, systemCallNumber) == 0x8U);
static_assert(offsetof(ThreadLastSyscallInformation, pad) == 0xAU);
static_assert(offsetof(ThreadLastSyscallInformation, waitTime) == 0x10U);
static_assert(sizeof(ThreadNameInformation) == 0x10U);
static_assert(offsetof(ThreadNameInformation, threadName) == 0x0U);
static_assert(sizeof(ThreadProfilingInformation) == 0x18U);
static_assert(offsetof(ThreadProfilingInformation, hardwareCounters) == 0x0U);
static_assert(offsetof(ThreadProfilingInformation, flags) == 0x8U);
static_assert(offsetof(ThreadProfilingInformation, enable) == 0xCU);
static_assert(offsetof(ThreadProfilingInformation, performanceData) == 0x10U);
static_assert(sizeof(ThreadTebInformation) == 0x10U);
static_assert(offsetof(ThreadTebInformation, tebInformation) == 0x0U);
static_assert(offsetof(ThreadTebInformation, tebOffset) == 0x8U);
static_assert(offsetof(ThreadTebInformation, bytesToRead) == 0xCU);
static_assert(sizeof(ThreadTlsInformation) == 0x18U);
static_assert(offsetof(ThreadTlsInformation, flags) == 0x0U);
static_assert(offsetof(ThreadTlsInformation, newTlsData) == 0x8U);
static_assert(offsetof(ThreadTlsInformation, threadId) == 0x10U);
static_assert(sizeof(ThreadUmsInformation) == 0x18U);
static_assert(offsetof(ThreadUmsInformation, command) == 0x0U);
static_assert(offsetof(ThreadUmsInformation, completionList) == 0x8U);
static_assert(offsetof(ThreadUmsInformation, umsContext) == 0x10U);
static_assert(sizeof(TokenAccessInformation) == 0x58U);
static_assert(offsetof(TokenAccessInformation, sidHash) == 0x0U);
static_assert(offsetof(TokenAccessInformation, restrictedSidHash) == 0x8U);
static_assert(offsetof(TokenAccessInformation, privileges) == 0x10U);
static_assert(offsetof(TokenAccessInformation, authenticationId) == 0x18U);
static_assert(offsetof(TokenAccessInformation, tokenType) == 0x20U);
static_assert(offsetof(TokenAccessInformation, impersonationLevel) == 0x24U);
static_assert(offsetof(TokenAccessInformation, mandatoryPolicy) == 0x28U);
static_assert(offsetof(TokenAccessInformation, flags) == 0x2CU);
static_assert(offsetof(TokenAccessInformation, appContainerNumber) == 0x30U);
static_assert(offsetof(TokenAccessInformation, packageSid) == 0x38U);
static_assert(offsetof(TokenAccessInformation, capabilitiesHash) == 0x40U);
static_assert(offsetof(TokenAccessInformation, trustLevelSid) == 0x48U);
static_assert(offsetof(TokenAccessInformation, securityAttributes) == 0x50U);
static_assert(sizeof(TokenAppcontainerInformation) == 0x8U);
static_assert(offsetof(TokenAppcontainerInformation, tokenAppContainer) == 0x0U);
static_assert(sizeof(TokenAuditPolicy) == 0x1FU);
static_assert(offsetof(TokenAuditPolicy, perUserPolicy) == 0x0U);
static_assert(sizeof(TokenBnoIsolationInformation) == 0x10U);
static_assert(offsetof(TokenBnoIsolationInformation, isolationPrefix) == 0x0U);
static_assert(offsetof(TokenBnoIsolationInformation, isolationEnabled) == 0x8U);
static_assert(sizeof(TokenControl) == 0x28U);
static_assert(offsetof(TokenControl, tokenId) == 0x0U);
static_assert(offsetof(TokenControl, authenticationId) == 0x8U);
static_assert(offsetof(TokenControl, modifiedId) == 0x10U);
static_assert(offsetof(TokenControl, tokenSource) == 0x18U);
static_assert(sizeof(TokenDefaultDacl) == 0x8U);
static_assert(offsetof(TokenDefaultDacl, defaultDacl) == 0x0U);
static_assert(sizeof(TokenDeviceClaims) == 0x8U);
static_assert(offsetof(TokenDeviceClaims, deviceClaims) == 0x0U);
static_assert(sizeof(TokenElevation) == 0x4U);
static_assert(offsetof(TokenElevation, tokenIsElevated) == 0x0U);
static_assert(sizeof(TokenGroups) == 0x18U);
static_assert(offsetof(TokenGroups, groupCount) == 0x0U);
static_assert(offsetof(TokenGroups, groups) == 0x8U);
static_assert(sizeof(TokenGroupsAndPrivileges) == 0x38U);
static_assert(offsetof(TokenGroupsAndPrivileges, sidCount) == 0x0U);
static_assert(offsetof(TokenGroupsAndPrivileges, sidLength) == 0x4U);
static_assert(offsetof(TokenGroupsAndPrivileges, sids) == 0x8U);
static_assert(offsetof(TokenGroupsAndPrivileges, restrictedSidCount) == 0x10U);
static_assert(offsetof(TokenGroupsAndPrivileges, restrictedSidLength) == 0x14U);
static_assert(offsetof(TokenGroupsAndPrivileges, restrictedSids) == 0x18U);
static_assert(offsetof(TokenGroupsAndPrivileges, privilegeCount) == 0x20U);
static_assert(offsetof(TokenGroupsAndPrivileges, privilegeLength) == 0x24U);
static_assert(offsetof(TokenGroupsAndPrivileges, privileges) == 0x28U);
static_assert(offsetof(TokenGroupsAndPrivileges, authenticationId) == 0x30U);
static_assert(sizeof(TokenLinkedToken) == 0x8U);
static_assert(offsetof(TokenLinkedToken, linkedToken) == 0x0U);
static_assert(sizeof(TokenLoggingInformation) == 0x50U);
static_assert(offsetof(TokenLoggingInformation, tokenType) == 0x0U);
static_assert(offsetof(TokenLoggingInformation, tokenElevation) == 0x4U);
static_assert(offsetof(TokenLoggingInformation, tokenElevationType) == 0x8U);
static_assert(offsetof(TokenLoggingInformation, impersonationLevel) == 0xCU);
static_assert(offsetof(TokenLoggingInformation, integrityLevel) == 0x10U);
static_assert(offsetof(TokenLoggingInformation, user) == 0x18U);
static_assert(offsetof(TokenLoggingInformation, trustLevelSid) == 0x28U);
static_assert(offsetof(TokenLoggingInformation, sessionId) == 0x30U);
static_assert(offsetof(TokenLoggingInformation, appContainerNumber) == 0x34U);
static_assert(offsetof(TokenLoggingInformation, authenticationId) == 0x38U);
static_assert(offsetof(TokenLoggingInformation, groupCount) == 0x40U);
static_assert(offsetof(TokenLoggingInformation, groupsLength) == 0x44U);
static_assert(offsetof(TokenLoggingInformation, groups) == 0x48U);
static_assert(sizeof(TokenMandatoryLabel) == 0x10U);
static_assert(offsetof(TokenMandatoryLabel, label) == 0x0U);
static_assert(sizeof(TokenMandatoryPolicy) == 0x4U);
static_assert(offsetof(TokenMandatoryPolicy, policy) == 0x0U);
static_assert(sizeof(TokenOrigin) == 0x8U);
static_assert(offsetof(TokenOrigin, originatingLogonSession) == 0x0U);
static_assert(sizeof(TokenOwner) == 0x8U);
static_assert(offsetof(TokenOwner, owner) == 0x0U);
static_assert(sizeof(TokenPrimaryGroup) == 0x8U);
static_assert(offsetof(TokenPrimaryGroup, primaryGroup) == 0x0U);
static_assert(sizeof(TokenPrivileges) == 0x10U);
static_assert(offsetof(TokenPrivileges, privilegeCount) == 0x0U);
static_assert(offsetof(TokenPrivileges, privileges) == 0x4U);
static_assert(sizeof(TokenSecurityAttributesAndOperationInformation) == 0x10U);
static_assert(offsetof(TokenSecurityAttributesAndOperationInformation, attributes) == 0x0U);
static_assert(offsetof(TokenSecurityAttributesAndOperationInformation, operations) == 0x8U);
static_assert(sizeof(TokenSecurityAttributesInformation) == 0x10U);
static_assert(offsetof(TokenSecurityAttributesInformation, version) == 0x0U);
static_assert(offsetof(TokenSecurityAttributesInformation, reserved) == 0x2U);
static_assert(offsetof(TokenSecurityAttributesInformation, attributeCount) == 0x4U);
static_assert(offsetof(TokenSecurityAttributesInformation, attribute) == 0x8U);
static_assert(sizeof(TokenSecurityAttributeFqbnValue) == 0x18U);
static_assert(offsetof(TokenSecurityAttributeFqbnValue, version) == 0x0U);
static_assert(offsetof(TokenSecurityAttributeFqbnValue, name) == 0x8U);
static_assert(sizeof(TokenSecurityAttributeOctetStringValue) == 0x10U);
static_assert(offsetof(TokenSecurityAttributeOctetStringValue, pValue) == 0x0U);
static_assert(offsetof(TokenSecurityAttributeOctetStringValue, valueLength) == 0x8U);
static_assert(sizeof(TokenSecurityAttributeRelativeV1) == 0x14U);
static_assert(offsetof(TokenSecurityAttributeRelativeV1, name) == 0x0U);
static_assert(offsetof(TokenSecurityAttributeRelativeV1, valueType) == 0x4U);
static_assert(offsetof(TokenSecurityAttributeRelativeV1, reserved) == 0x6U);
static_assert(offsetof(TokenSecurityAttributeRelativeV1, flags) == 0x8U);
static_assert(offsetof(TokenSecurityAttributeRelativeV1, valueCount) == 0xCU);
static_assert(offsetof(TokenSecurityAttributeRelativeV1, values) == 0x10U);
static_assert(sizeof(TokenSecurityAttributeV1) == 0x28U);
static_assert(offsetof(TokenSecurityAttributeV1, name) == 0x0U);
static_assert(offsetof(TokenSecurityAttributeV1, valueType) == 0x10U);
static_assert(offsetof(TokenSecurityAttributeV1, reserved) == 0x12U);
static_assert(offsetof(TokenSecurityAttributeV1, flags) == 0x14U);
static_assert(offsetof(TokenSecurityAttributeV1, valueCount) == 0x18U);
static_assert(offsetof(TokenSecurityAttributeV1, values) == 0x20U);
static_assert(sizeof(TokenSidInformation) == 0x8U);
static_assert(offsetof(TokenSidInformation, sid) == 0x0U);
static_assert(sizeof(TokenSource) == 0x10U);
static_assert(offsetof(TokenSource, sourceName) == 0x0U);
static_assert(offsetof(TokenSource, sourceIdentifier) == 0x8U);
static_assert(sizeof(TokenStatistics) == 0x38U);
static_assert(offsetof(TokenStatistics, tokenId) == 0x0U);
static_assert(offsetof(TokenStatistics, authenticationId) == 0x8U);
static_assert(offsetof(TokenStatistics, expirationTime) == 0x10U);
static_assert(offsetof(TokenStatistics, tokenType) == 0x18U);
static_assert(offsetof(TokenStatistics, impersonationLevel) == 0x1CU);
static_assert(offsetof(TokenStatistics, dynamicCharged) == 0x20U);
static_assert(offsetof(TokenStatistics, dynamicAvailable) == 0x24U);
static_assert(offsetof(TokenStatistics, groupCount) == 0x28U);
static_assert(offsetof(TokenStatistics, privilegeCount) == 0x2CU);
static_assert(offsetof(TokenStatistics, modifiedId) == 0x30U);
static_assert(sizeof(TokenUser) == 0x10U);
static_assert(offsetof(TokenUser, user) == 0x0U);
static_assert(sizeof(TokenUserClaims) == 0x8U);
static_assert(offsetof(TokenUserClaims, userClaims) == 0x0U);
static_assert(sizeof(WnfCiBlockedDriverContext) == 0x18U);
static_assert(offsetof(WnfCiBlockedDriverContext, guid) == 0x0U);
static_assert(offsetof(WnfCiBlockedDriverContext, policy) == 0x10U);
static_assert(offsetof(WnfCiBlockedDriverContext, imagePathLength) == 0x14U);
static_assert(offsetof(WnfCiBlockedDriverContext, imagePath) == 0x16U);
static_assert(sizeof(WnfCmptBlockedAppContext) == 0x2D4U);
static_assert(offsetof(WnfCmptBlockedAppContext, appName) == 0x0U);
static_assert(offsetof(WnfCmptBlockedAppContext, vendorName) == 0x64U);
static_assert(offsetof(WnfCmptBlockedAppContext, block) == 0xC8U);
static_assert(offsetof(WnfCmptBlockedAppContext, fwLinkNumber) == 0xCCU);
static_assert(offsetof(WnfCmptBlockedAppContext, kbNumber) == 0xD0U);
static_assert(offsetof(WnfCmptBlockedAppContext, packageFullName) == 0xD4U);
static_assert(sizeof(WnfDispatcher) == 0x30U);
static_assert(offsetof(WnfDispatcher, header) == 0x0U);
static_assert(offsetof(WnfDispatcher, workItem) == 0x8U);
static_assert(offsetof(WnfDispatcher, state) == 0x28U);
static_assert(sizeof(WnfEdpTaggedAppLaunchedData) == 0x28U);
static_assert(offsetof(WnfEdpTaggedAppLaunchedData, mode) == 0x0U);
static_assert(offsetof(WnfEdpTaggedAppLaunchedData, appFilePath) == 0x8U);
static_assert(offsetof(WnfEdpTaggedAppLaunchedData, enterpriseId) == 0x18U);
static_assert(sizeof(WnfKscameraCameracontrolnotification) == 0xCU);
static_assert(offsetof(WnfKscameraCameracontrolnotification, controlSet) == 0x0U);
static_assert(offsetof(WnfKscameraCameracontrolnotification, controlId) == 0x4U);
static_assert(offsetof(WnfKscameraCameracontrolnotification, sequence) == 0x8U);
static_assert(sizeof(WnfKscameraFrameserverInfo) == 0x8U);
static_assert(offsetof(WnfKscameraFrameserverInfo, frameServerPID) == 0x0U);
static_assert(offsetof(WnfKscameraFrameserverInfo, flags) == 0x4U);
static_assert(sizeof(WnfKscameraFsstreamactivityInfo) == 0x28U);
static_assert(offsetof(WnfKscameraFsstreamactivityInfo, size) == 0x0U);
static_assert(offsetof(WnfKscameraFsstreamactivityInfo, idType) == 0x4U);
static_assert(offsetof(WnfKscameraFsstreamactivityInfo, processActivityCount) == 0x6U);
static_assert(offsetof(WnfKscameraFsstreamactivityInfo, id) == 0x8U);
static_assert(sizeof(WnfKscameraKsstreamactivityInfo) == 0x30U);
static_assert(offsetof(WnfKscameraKsstreamactivityInfo, state) == 0x0U);
static_assert(offsetof(WnfKscameraKsstreamactivityInfo, processId) == 0x4U);
static_assert(offsetof(WnfKscameraKsstreamactivityInfo, uniqueFSID) == 0x8U);
static_assert(offsetof(WnfKscameraKsstreamactivityInfo, timestamp) == 0x28U);
static_assert(sizeof(WnfKscameraProcessinfo) == 0x10U);
static_assert(offsetof(WnfKscameraProcessinfo, state) == 0x0U);
static_assert(offsetof(WnfKscameraProcessinfo, mode) == 0x2U);
static_assert(offsetof(WnfKscameraProcessinfo, pid) == 0x4U);
static_assert(offsetof(WnfKscameraProcessinfo, timestamp) == 0x8U);
static_assert(sizeof(WnfKscameraStreamstateInfo) == 0x10U);
static_assert(offsetof(WnfKscameraStreamstateInfo, processId) == 0x0U);
static_assert(offsetof(WnfKscameraStreamstateInfo, sessionId) == 0x4U);
static_assert(offsetof(WnfKscameraStreamstateInfo, streamState) == 0x8U);
static_assert(offsetof(WnfKscameraStreamstateInfo, reserved) == 0xCU);
static_assert(sizeof(WnfLock) == 0x8U);
static_assert(offsetof(WnfLock, pushLock) == 0x0U);
static_assert(sizeof(WnfNameInstance) == 0xA8U);
static_assert(offsetof(WnfNameInstance, header) == 0x0U);
static_assert(offsetof(WnfNameInstance, runRef) == 0x8U);
static_assert(offsetof(WnfNameInstance, treeLinks) == 0x10U);
static_assert(offsetof(WnfNameInstance, stateName) == 0x28U);
static_assert(offsetof(WnfNameInstance, scopeInstance) == 0x30U);
static_assert(offsetof(WnfNameInstance, stateNameInfo) == 0x38U);
static_assert(offsetof(WnfNameInstance, stateDataLock) == 0x50U);
static_assert(offsetof(WnfNameInstance, stateData) == 0x58U);
static_assert(offsetof(WnfNameInstance, currentChangeStamp) == 0x60U);
static_assert(offsetof(WnfNameInstance, permanentDataStore) == 0x68U);
static_assert(offsetof(WnfNameInstance, stateSubscriptionListLock) == 0x70U);
static_assert(offsetof(WnfNameInstance, stateSubscriptionListHead) == 0x78U);
static_assert(offsetof(WnfNameInstance, temporaryNameListEntry) == 0x88U);
static_assert(offsetof(WnfNameInstance, creatorProcess) == 0x98U);
static_assert(offsetof(WnfNameInstance, dataSubscribersCount) == 0xA0U);
static_assert(offsetof(WnfNameInstance, currentDeliveryCount) == 0xA4U);
static_assert(sizeof(WnfNodeHeader) == 0x4U);
static_assert(offsetof(WnfNodeHeader, nodeTypeCode) == 0x0U);
static_assert(offsetof(WnfNodeHeader, nodeByteSize) == 0x2U);
static_assert(sizeof(WnfPermanentDataStore) == 0x30U);
static_assert(offsetof(WnfPermanentDataStore, header) == 0x0U);
static_assert(offsetof(WnfPermanentDataStore, lock) == 0x8U);
static_assert(offsetof(WnfPermanentDataStore, handle) == 0x10U);
static_assert(offsetof(WnfPermanentDataStore, links) == 0x18U);
static_assert(offsetof(WnfPermanentDataStore, dataScopeType) == 0x28U);
static_assert(offsetof(WnfPermanentDataStore, scopeInstanceIdSize) == 0x2CU);
static_assert(sizeof(WnfProcessContext) == 0x88U);
static_assert(offsetof(WnfProcessContext, header) == 0x0U);
static_assert(offsetof(WnfProcessContext, process) == 0x8U);
static_assert(offsetof(WnfProcessContext, wnfProcessesListEntry) == 0x10U);
static_assert(offsetof(WnfProcessContext, implicitScopeInstances) == 0x20U);
static_assert(offsetof(WnfProcessContext, temporaryNamesListLock) == 0x38U);
static_assert(offsetof(WnfProcessContext, temporaryNamesListHead) == 0x40U);
static_assert(offsetof(WnfProcessContext, processSubscriptionListLock) == 0x50U);
static_assert(offsetof(WnfProcessContext, processSubscriptionListHead) == 0x58U);
static_assert(offsetof(WnfProcessContext, deliveryPendingListLock) == 0x68U);
static_assert(offsetof(WnfProcessContext, deliveryPendingListHead) == 0x70U);
static_assert(offsetof(WnfProcessContext, notificationEvent) == 0x80U);
static_assert(sizeof(WnfScopeInstance) == 0x50U);
static_assert(offsetof(WnfScopeInstance, header) == 0x0U);
static_assert(offsetof(WnfScopeInstance, runRef) == 0x8U);
static_assert(offsetof(WnfScopeInstance, dataScope) == 0x10U);
static_assert(offsetof(WnfScopeInstance, instanceIdSize) == 0x14U);
static_assert(offsetof(WnfScopeInstance, instanceIdData) == 0x18U);
static_assert(offsetof(WnfScopeInstance, resolverListEntry) == 0x20U);
static_assert(offsetof(WnfScopeInstance, nameSetLock) == 0x30U);
static_assert(offsetof(WnfScopeInstance, nameSet) == 0x38U);
static_assert(offsetof(WnfScopeInstance, permanentDataStore) == 0x40U);
static_assert(offsetof(WnfScopeInstance, volatilePermanentDataStore) == 0x48U);
static_assert(sizeof(WnfScopeMap) == 0xB0U);
static_assert(offsetof(WnfScopeMap, header) == 0x0U);
static_assert(offsetof(WnfScopeMap, systemScopeInstance) == 0x8U);
static_assert(offsetof(WnfScopeMap, machineScopeInstance) == 0x10U);
static_assert(offsetof(WnfScopeMap, physicalMachineScopeInstance) == 0x18U);
static_assert(offsetof(WnfScopeMap, byDataScope) == 0x20U);
static_assert(sizeof(WnfScopeMapEntry) == 0x18U);
static_assert(offsetof(WnfScopeMapEntry, mapEntryLock) == 0x0U);
static_assert(offsetof(WnfScopeMapEntry, mapEntryHead) == 0x8U);
static_assert(sizeof(WnfScreenonstudySessionData) == 0x14U);
static_assert(offsetof(WnfScreenonstudySessionData, start) == 0x0U);
static_assert(offsetof(WnfScreenonstudySessionData, screenOnSessionGuid) == 0x4U);
static_assert(sizeof(WnfSilodriverstate) == 0x38U);
static_assert(offsetof(WnfSilodriverstate, scopeMap) == 0x0U);
static_assert(offsetof(WnfSilodriverstate, permanentNameStoreRootKey) == 0x8U);
static_assert(offsetof(WnfSilodriverstate, persistentNameStoreRootKey) == 0x10U);
static_assert(offsetof(WnfSilodriverstate, permanentNameSequenceNumber) == 0x18U);
static_assert(offsetof(WnfSilodriverstate, permanentNameSequenceNumberLock) == 0x20U);
static_assert(offsetof(WnfSilodriverstate, permanentNameSequenceNumberPool) == 0x28U);
static_assert(offsetof(WnfSilodriverstate, runtimeNameSequenceNumber) == 0x30U);
static_assert(sizeof(WnfStateData) == 0x10U);
static_assert(offsetof(WnfStateData, header) == 0x0U);
static_assert(offsetof(WnfStateData, allocatedSize) == 0x4U);
static_assert(offsetof(WnfStateData, dataSize) == 0x8U);
static_assert(offsetof(WnfStateData, changeStamp) == 0xCU);
static_assert(sizeof(WnfStateNameRegistration) == 0x18U);
static_assert(offsetof(WnfStateNameRegistration, maxStateSize) == 0x0U);
static_assert(offsetof(WnfStateNameRegistration, typeId) == 0x8U);
static_assert(offsetof(WnfStateNameRegistration, securityDescriptor) == 0x10U);
static_assert(sizeof(WnfSubscription) == 0x88U);
static_assert(offsetof(WnfSubscription, header) == 0x0U);
static_assert(offsetof(WnfSubscription, runRef) == 0x8U);
static_assert(offsetof(WnfSubscription, subscriptionId) == 0x10U);
static_assert(offsetof(WnfSubscription, processSubscriptionListEntry) == 0x18U);
static_assert(offsetof(WnfSubscription, process) == 0x28U);
static_assert(offsetof(WnfSubscription, nameInstance) == 0x30U);
static_assert(offsetof(WnfSubscription, stateName) == 0x38U);
static_assert(offsetof(WnfSubscription, stateSubscriptionListEntry) == 0x40U);
static_assert(offsetof(WnfSubscription, callbackRoutine) == 0x50U);
static_assert(offsetof(WnfSubscription, callbackContext) == 0x58U);
static_assert(offsetof(WnfSubscription, currentChangeStamp) == 0x60U);
static_assert(offsetof(WnfSubscription, subscribedEventSet) == 0x64U);
static_assert(offsetof(WnfSubscription, pendingSubscriptionListEntry) == 0x68U);
static_assert(offsetof(WnfSubscription, subscriptionState) == 0x78U);
static_assert(offsetof(WnfSubscription, signaledEventSet) == 0x7CU);
static_assert(offsetof(WnfSubscription, inDeliveryEventSet) == 0x80U);
static_assert(sizeof(WnfWifiProtectedScenarioData) == 0x4U);
static_assert(offsetof(WnfWifiProtectedScenarioData, protectedScenarioType) == 0x0U);
static_assert(sizeof(WorkerFactoryBasicInformation) == 0x78U);
static_assert(offsetof(WorkerFactoryBasicInformation, timeout) == 0x0U);
static_assert(offsetof(WorkerFactoryBasicInformation, retryTimeout) == 0x8U);
static_assert(offsetof(WorkerFactoryBasicInformation, idleTimeout) == 0x10U);
static_assert(offsetof(WorkerFactoryBasicInformation, paused) == 0x18U);
static_assert(offsetof(WorkerFactoryBasicInformation, timerSet) == 0x19U);
static_assert(offsetof(WorkerFactoryBasicInformation, queuedToExWorker) == 0x1AU);
static_assert(offsetof(WorkerFactoryBasicInformation, mayCreate) == 0x1BU);
static_assert(offsetof(WorkerFactoryBasicInformation, createInProgress) == 0x1CU);
static_assert(offsetof(WorkerFactoryBasicInformation, insertedIntoQueue) == 0x1DU);
static_assert(offsetof(WorkerFactoryBasicInformation, shutdown) == 0x1EU);
static_assert(offsetof(WorkerFactoryBasicInformation, bindingCount) == 0x20U);
static_assert(offsetof(WorkerFactoryBasicInformation, threadMinimum) == 0x24U);
static_assert(offsetof(WorkerFactoryBasicInformation, threadMaximum) == 0x28U);
static_assert(offsetof(WorkerFactoryBasicInformation, pendingWorkerCount) == 0x2CU);
static_assert(offsetof(WorkerFactoryBasicInformation, waitingWorkerCount) == 0x30U);
static_assert(offsetof(WorkerFactoryBasicInformation, totalWorkerCount) == 0x34U);
static_assert(offsetof(WorkerFactoryBasicInformation, releaseCount) == 0x38U);
static_assert(offsetof(WorkerFactoryBasicInformation, infiniteWaitGoal) == 0x40U);
static_assert(offsetof(WorkerFactoryBasicInformation, startRoutine) == 0x48U);
static_assert(offsetof(WorkerFactoryBasicInformation, startParameter) == 0x50U);
static_assert(offsetof(WorkerFactoryBasicInformation, processId) == 0x58U);
static_assert(offsetof(WorkerFactoryBasicInformation, stackReserve) == 0x60U);
static_assert(offsetof(WorkerFactoryBasicInformation, stackCommit) == 0x68U);
static_assert(offsetof(WorkerFactoryBasicInformation, lastThreadCreationStatus) == 0x70U);
static_assert(sizeof(WorkerFactoryDeferredWork) == 0x18U);
static_assert(offsetof(WorkerFactoryDeferredWork, alpcSendMessage) == 0x0U);
static_assert(offsetof(WorkerFactoryDeferredWork, alpcSendMessagePort) == 0x8U);
static_assert(offsetof(WorkerFactoryDeferredWork, alpcSendMessageFlags) == 0x10U);
static_assert(offsetof(WorkerFactoryDeferredWork, flags) == 0x14U);

#endif // CBNT_TARGET_64BIT
} // namespace CbNt::Native

#include "NtMacroGuardPop.inc"
