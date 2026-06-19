//------------------------------------------------------------------------------
// @file
// EFI TCG2 Protocol
// TCG EFI Protocol Specification for TPM 2.0 Version 1.0 Revision 0.13
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TCG2_PROTOCOL
#define _H_EFI_TCG2_PROTOCOL
//------------------------------------------------------------------------------
#include <standards/std_tcg.h>
//------------------------------------------------------------------------------

#define EFI_TCG2_PROTOCOL_GUID              { 0x607F766C, 0x7455, 0x42BE, { 0x93, 0x0B, 0xE4, 0xD7, 0x6D, 0xB2, 0x72, 0x0F } }

#define EFI_TCG2_FINAL_EVENTS_TABLE_GUID    { 0x1E2ED096, 0x30E2, 0x4254, { 0xBD, 0x89, 0x86, 0x3B, 0xBE, 0xF8, 0x23, 0x25 } }

#define EFI_TCG2_EVENT_LOG_FORMAT_TCG_1_2   0x00000001
#define EFI_TCG2_EVENT_LOG_FORMAT_TCG_2     0x00000002

#define EFI_TCG2_BOOT_HASH_ALG_SHA1         0x00000001
#define EFI_TCG2_BOOT_HASH_ALG_SHA256       0x00000002
#define EFI_TCG2_BOOT_HASH_ALG_SHA384       0x00000004
#define EFI_TCG2_BOOT_HASH_ALG_SHA512       0x00000008
#define EFI_TCG2_BOOT_HASH_ALG_SM3_256      0x00000010

// The Flags variable is a bitmap providing additional data as follows
#define EFI_TCG2_EXTEND_ONLY                0x0000000000000001

// This bit SHALL be set when an event SHALL be extended but not logged
#define PE_COFF_IMAGE                       0x0000000000000010

#define EFI_TCG2_FINAL_EVENTS_TABLE_VERSION 1

//------------------------------------------------------------------------------

typedef UINT32 EFI_TCG2_EVENT_LOG_BITMAP;
typedef UINT32 EFI_TCG2_EVENT_LOG_FORMAT;
typedef UINT32 EFI_TCG2_EVENT_ALGORITHM_BITMAP;

typedef struct _EFI_TCG2_VERSION {
    UINT8                              Major;
    UINT8                              Minor;
} EFI_TCG2_VERSION;

typedef struct _EFI_TCG2_BOOT_SERVICE_CAPABILITY {
    UINT8                              Size;
    EFI_TCG2_VERSION                   StructureVersion;
    EFI_TCG2_VERSION                   ProtocolVersion;
    EFI_TCG2_EVENT_ALGORITHM_BITMAP    HashAlgorithmBitmap;
    EFI_TCG2_EVENT_LOG_BITMAP          SupportedEventLogs;
    BOOLEAN                            TPMPresentFlag;
    UINT16                             MaxCommandSize;
    UINT16                             MaxResponseSize;
    UINT32                             ManufacturerID;
    UINT32                             NumberOfPcrBanks;
    EFI_TCG2_EVENT_ALGORITHM_BITMAP    ActivePcrBanks;
} EFI_TCG2_BOOT_SERVICE_CAPABILITY;

typedef struct _EFI_TCG2_EVENT_HEADER {
    UINT32                             HeaderSize;
    UINT16                             HeaderVersion;
    TCG_PCRINDEX                       PCRIndex;
    TCG_EVENTTYPE                      EventType;
} EFI_TCG2_EVENT_HEADER;

typedef struct _EFI_TCG2_EVENT {
    UINT32                             Size;
    EFI_TCG2_EVENT_HEADER              Header;
    UINT8                              Event[];
} EFI_TCG2_EVENT;

typedef struct _EFI_TCG2_FINAL_EVENTS_TABLE {
    UINT64                             Version;
    UINT64                             NumberOfEvents;
    TCG_PCR_EVENT2                     Event; // Array []
} EFI_TCG2_FINAL_EVENTS_TABLE;

struct _EFI_TCG2_PROTOCOL;
typedef struct _EFI_TCG2_PROTOCOL EFI_TCG2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_TCG2_GET_CAPABILITY)(IN EFI_TCG2_PROTOCOL *This, IN OUT EFI_TCG2_BOOT_SERVICE_CAPABILITY *ProtocolCapability);
typedef EFI_STATUS (EFIAPI *EFI_TCG2_GET_EVENT_LOG)(IN EFI_TCG2_PROTOCOL *This, IN EFI_TCG2_EVENT_LOG_FORMAT EventLogFormat, OUT EFI_PHYSICAL_ADDRESS *EventLogLocation, OUT EFI_PHYSICAL_ADDRESS *EventLogLastEntry, OUT BOOLEAN *EventLogTruncated);
typedef EFI_STATUS (EFIAPI * EFI_TCG2_HASH_LOG_EXTEND_EVENT)(IN EFI_TCG2_PROTOCOL *This, IN UINT64 Flags, IN EFI_PHYSICAL_ADDRESS DataToHash, IN UINT64 DataToHashLen, IN EFI_TCG2_EVENT *EfiTcgEvent);
typedef EFI_STATUS (EFIAPI *EFI_TCG2_SUBMIT_COMMAND)(IN EFI_TCG2_PROTOCOL *This, IN UINT32 InputParameterBlockSize, IN UINT8 *InputParameterBlock, IN UINT32 OutputParameterBlockSize, IN UINT8 *OutputParameterBlock);
typedef EFI_STATUS (EFIAPI *EFI_TCG2_GET_ACTIVE_PCR_BANKS)(IN EFI_TCG2_PROTOCOL *This, OUT UINT32 *ActivePcrBanks);
typedef EFI_STATUS (EFIAPI *EFI_TCG2_SET_ACTIVE_PCR_BANKS)(IN EFI_TCG2_PROTOCOL *This, IN UINT32 ActivePcrBanks);
typedef EFI_STATUS (EFIAPI * EFI_TCG2_GET_RESULT_OF_SET_ACTIVE_PCR_BANKS)(IN EFI_TCG2_PROTOCOL *This, OUT UINT32 *OperationPresent, OUT UINT32 *Response);

//------------------------------------------------------------------------------

typedef struct _EFI_TCG2_PROTOCOL {
    EFI_TCG2_GET_CAPABILITY                      GetCapability;
    EFI_TCG2_GET_EVENT_LOG                       GetEventLog;
    EFI_TCG2_HASH_LOG_EXTEND_EVENT               HashLogExtendEvent;
    EFI_TCG2_SUBMIT_COMMAND                      SubmitCommand;
    EFI_TCG2_GET_ACTIVE_PCR_BANKS                GetActivePcrBanks;
    EFI_TCG2_SET_ACTIVE_PCR_BANKS                SetActivePcrBanks;
    EFI_TCG2_GET_RESULT_OF_SET_ACTIVE_PCR_BANKS  GetResultOfSetActivePcrBanks;
} EFI_TCG2_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_TCG2_PROTOCOL
//------------------------------------------------------------------------------
