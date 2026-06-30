//------------------------------------------------------------------------------
// @file
// EFI Trusted Execution Environment Protocol
// 
// Documentation on:
// https://learn.microsoft.com/en-us/windows-hardware/test/hlk/testref/trusted-execution-environment-efi-protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TREE_PROTOCOL
#define _H_EFI_TREE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_TREE_PROTOCOL_GUID                   { 0x607F766C, 0x7455, 0x42BE, { 0x93, 0x0B, 0xE4, 0xD7, 0x6D, 0xB2, 0x72, 0x0F } }

#define EFI_TREE_SERVICE_BINDING_PROTOCOL_GUID   { 0x4CF01D0A, 0xC48C, 0x4271, { 0xA2, 0x2A, 0xAD, 0x8E, 0x55, 0x97, 0x81, 0x88 } }

#define TREE_BOOT_HASH_ALG_SHA1                  0x00000001
#define TREE_BOOT_HASH_ALG_SHA256                0x00000002
#define TREE_BOOT_HASH_ALG_SHA384                0x00000004
#define TREE_BOOT_HASH_ALG_SHA512                0x00000008

#define TREE_EVENT_LOG_FORMAT_TCG_1_2            0x00000001

#define TREE_EXTEND_ONLY                         0x0000000000000001

#define PE_COFF_IMAGE                            0x0000000000000010

//------------------------------------------------------------------------------

typedef UINT32 TREE_EVENT_LOG_BITMAP;
typedef UINT32 TREE_EVENT_LOG_FORMAT;
typedef UINT32 TrEE_PCRINDEX;
typedef UINT32 TrEE_EVENTTYPE;

#pragma pack(push,1)
typedef struct _TrEE_EVENT_HEADER {
    UINT32                   HeaderSize;
    UINT16                   HeaderVersion;
    TrEE_PCRINDEX            PCRIndex;
    TrEE_EVENTTYPE           EventType;
} TrEE_EVENT_HEADER;

typedef struct _TrEE_EVENT {
    UINT32                   Size;
    TrEE_EVENT_HEADER        Header;
    UINT8                    Event[];
} TrEE_EVENT;
#pragma pack(pop)

typedef struct _TREE_VERSION { 
    UINT8                    Major; 
    UINT8                    Minor; 
} TREE_VERSION;

typedef struct _TREE_BOOT_SERVICE_CAPABILITY { 
    UINT8                    Size;
    TREE_VERSION             StructureVersion; 
    TREE_VERSION             ProtocolVersion;
    UINT32                   HashAlgorithmBitmap;
    TREE_EVENT_LOG_BITMAP    SupportedEventLogs;
    BOOLEAN                  TrEEPresentFlag;
    UINT16                   MaxCommandSize;
    UINT16                   MaxResponseSize;
    UINT32                   ManufacturerID;  
} TREE_BOOT_SERVICE_CAPABILITY;

struct _EFI_TREE_PROTOCOL;
typedef struct _EFI_TREE_PROTOCOL EFI_TREE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_TREE_GET_CAPABILITY)(IN EFI_TREE_PROTOCOL *This, IN OUT TREE_BOOT_SERVICE_CAPABILITY *ProtocolCapability);
typedef EFI_STATUS (EFIAPI *EFI_TREE_GET_EVENT_LOG)(IN  EFI_TREE_PROTOCOL *This, IN TREE_EVENT_LOG_FORMAT EventLogFormat, OUT EFI_PHYSICAL_ADDRESS *EventLogLocation, OUT EFI_PHYSICAL_ADDRESS *EventLogLastEntry, OUT BOOLEAN *EventLogTruncated);
typedef EFI_STATUS (EFIAPI * EFI_TREE_HASH_LOG_EXTEND_EVENT)(IN EFI_TREE_PROTOCOL *This, IN UINT64 Flags, IN EFI_PHYSICAL_ADDRESS DataToHash, IN UINT64 DataToHashLen, IN TrEE_EVENT *Event);
typedef EFI_STATUS (EFIAPI *EFI_TREE_SUBMIT_COMMAND)(IN EFI_TREE_PROTOCOL *This, IN UINT32 InputParameterBlockSize, IN UINT8 *InputParameterBlock, IN UINT32 OutputParameterBlockSize, IN UINT8 *OutputParameterBlock);

//------------------------------------------------------------------------------

typedef struct _EFI_TREE_PROTOCOL {
    EFI_TREE_GET_CAPABILITY            GetCapability;
    EFI_TREE_GET_EVENT_LOG             GetEventLog;
    EFI_TREE_HASH_LOG_EXTEND_EVENT     HashLogExtendEvent;
    EFI_TREE_SUBMIT_COMMAND            SubmitCommand;
} EFI_TREE_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_TAPE_IO_PROTOCOL
//------------------------------------------------------------------------------
