//------------------------------------------------------------------------------
// @file
// EFI CC Measurement Protocol
// ADDED: UEFI 2.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CC_MEASUREMENT_PROTOCOL
#define _H_EFI_CC_MEASUREMENT_PROTOCOL
//------------------------------------------------------------------------------
#include <standards/std_tcg.h>
//------------------------------------------------------------------------------

#define EFI_CC_MEASUREMENT_PROTOCOL_GUID    { 0x96751A3D, 0x72F4, 0x41A6, { 0xA7, 0x94, 0xED, 0x5D, 0x0E, 0x67, 0xAE, 0x6B } }

#define EFI_CC_FINAL_EVENTS_TABLE_GUID      { 0xDD4A4648, 0x2DE7, 0x4665, { 0x96, 0x4D, 0x21, 0xD9, 0xEF, 0x5F, 0xB4, 0x46 } }

#define EFI_CC_BOOT_HASH_ALG_SHA384         0x00000004

// Type/SubType definition
#define EFI_CC_TYPE_NONE                    0
#define EFI_CC_TYPE_SEV                     1
#define EFI_CC_TYPE_INTEL_TDX               2
#define EFI_CC_TYPE_RISCV_APTEE             3

// Intel TDX measure register index
#define TDX_MR_INDEX_MRTD                   0
#define TDX_MR_INDEX_RTMR0                  1
#define TDX_MR_INDEX_RTMR1                  2
#define TDX_MR_INDEX_RTMR2                  3
#define TDX_MR_INDEX_RTMR3                  4

#define EFI_CC_EVENT_LOG_FORMAT_TCG_2       0x00000002

// This bit is shall be set when an event shall be extended but not logged.
#define EFI_CC_FLAG_EXTEND_ONLY             0x0000000000000001
// This bit shall be set when the intent is to measure a PE/COFF image.
#define EFI_CC_FLAG_PE_COFF_IMAGE           0x0000000000000010

#define EFI_CC_EVENT_HEADER_VERSION         1
#define EFI_CC_FINAL_EVENTS_TABLE_VERSION   1

//------------------------------------------------------------------------------

typedef UINT32 EFI_CC_EVENT_ALGORITHM_BITMAP;
typedef UINT32 EFI_CC_EVENT_LOG_BITMAP;
typedef UINT32 EFI_CC_EVENT_LOG_FORMAT;
typedef UINT32 EFI_CC_MR_INDEX;
typedef UINT32 TCG_PCRINDEX;

typedef struct _EFI_CC_VERSION {
    UINT8                              Major;
    UINT8                              Minor;
} EFI_CC_VERSION;

typedef struct _EFI_CC_TYPE {
    UINT8                              Type;
    UINT8                              SubType;
} EFI_CC_TYPE;

typedef struct _EFI_CC_BOOT_SERVICE_CAPABILITY {
    UINT8                              Size;
    EFI_CC_VERSION                     StructureVersion;
    EFI_CC_VERSION                     ProtocolVersion;
    EFI_CC_EVENT_ALGORITHM_BITMAP      HashAlgorithmBitmap;
    EFI_CC_EVENT_LOG_BITMAP            SupportedEventLogs;
    EFI_CC_TYPE                        CcType;
} EFI_CC_BOOT_SERVICE_CAPABILITY;

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_CC_EVENT_HEADER {
    UINT32                             HeaderSize;
    UINT16                             HeaderVersion;
    EFI_CC_MR_INDEX                    MrIndex;
    UINT32                             EventType;
} EFI_CC_EVENT_HEADER;

typedef struct _EFI_CC_EVENT {
    UINT32                             Size;
    EFI_CC_EVENT_HEADER                Header;
    UINT8                              Event[];
} EFI_CC_EVENT;

typedef struct _CC_EVENT {
    EFI_CC_MR_INDEX                    MrIndex;
    UINT32                             EventType;
    TPML_DIGEST_VALUES                 Digests;
    //UINT32                             EventSize;
    //UINT8                              Event[EventSize];
} CC_EVENT;

typedef struct _CC_EVENT_HDR {
    EFI_CC_MR_INDEX                    MrIndex;
    UINT32                             EventType;
    TPML_DIGEST_VALUES                 Digests;
    //UINT32                             EventSize;
} CC_EVENT_HDR;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------

typedef struct {
    UINT64                             Version;
    UINT64                             NumberOfEvents;
    CC_EVENT                           Event; // Array[]
} EFI_CC_FINAL_EVENTS_TABLE;

struct _EFI_CC_MEASUREMENT_PROTOCOL;
typedef struct _EFI_CC_MEASUREMENT_PROTOCOL EFI_CC_MEASUREMENT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_CC_GET_CAPABILITY)(IN EFI_CC_MEASUREMENT_PROTOCOL *This, IN OUT EFI_CC_BOOT_SERVICE_CAPABILITY *ProtocolCapability);
typedef EFI_STATUS (EFIAPI *EFI_CC_GET_EVENT_LOG)(IN EFI_CC_MEASUREMENT_PROTOCOL *This, IN EFI_CC_EVENT_LOG_FORMAT EventLogFormat, OUT EFI_PHYSICAL_ADDRESS *EventLogLocation, OUT EFI_PHYSICAL_ADDRESS *EventLogLastEntry, OUT BOOLEAN *EventLogTruncated);
typedef EFI_STATUS (EFIAPI *EFI_CC_HASH_LOG_EXTEND_EVENT)(IN EFI_CC_MEASUREMENT_PROTOCOL *This, IN UINT64 Flags, IN EFI_PHYSICAL_ADDRESS DataToHash, IN UINT64 DataToHashLen, IN EFI_CC_EVENT *EfiTdEvent);
typedef EFI_STATUS (EFIAPI *EFI_CC_MAP_PCR_TO_MR_INDEX)(IN EFI_CC_MEASUREMENT_PROTOCOL *This, IN TCG_PCRINDEX PcrIndex, OUT EFI_CC_MR_INDEX *MrIndex);

//------------------------------------------------------------------------------

struct _EFI_CC_MEASUREMENT_PROTOCOL {
    EFI_CC_GET_CAPABILITY              GetCapability;
    EFI_CC_GET_EVENT_LOG               GetEventLog;
    EFI_CC_HASH_LOG_EXTEND_EVENT       HashLogExtendEvent;
    EFI_CC_MAP_PCR_TO_MR_INDEX         MapPcrToMrIndex;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_CC_MEASUREMENT_PROTOCOL
//------------------------------------------------------------------------------
