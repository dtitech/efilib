//------------------------------------------------------------------------------
// @file
// EFI Partition Info Protocol
// ADDED: UEFI 2.7
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PARTITION_INFO_PROTOCOL
#define _H_EFI_PARTITION_INFO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_PARTITION_INFO_PROTOCOL_GUID    { 0x8CF2F62C, 0xBC9B, 0x4821, { 0x80, 0x8D, 0xEC, 0x9E, 0xC4, 0x21, 0xA1, 0xA0 } }

#define EFI_PART_TYPE_LEGACY_MBR_GUID       { 0x024DEE41, 0x33E7, 0x11D3, { 0x9D, 0x69, 0x00, 0x08, 0xC7, 0x81, 0xF3, 0x9F } }
#define EFI_PART_TYPE_EFI_SYSTEM_PART_GUID  { 0xC12A7328, 0xF81F, 0x11D2, { 0xBA, 0x4B, 0x00, 0xA0, 0xC9, 0x3E, 0xC9, 0x3B } }

#define EFI_PARTITION_INFO_PROTOCOL_REVISION 0x0001000
#define PARTITION_TYPE_OTHER      0x00
#define PARTITION_TYPE_MBR        0x01
#define PARTITION_TYPE_GPT        0x02

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

// MBR Partition Entry
typedef struct _MBR_PARTITION_RECORD {
    UINT8                    BootIndicator;
    UINT8                    StartHead;
    UINT8                    StartSector;
    UINT8                    StartTrack;
    UINT8                    OSIndicator;
    UINT8                    EndHead;
    UINT8                    EndSector;
    UINT8                    EndTrack;
    UINT8                    StartingLBA[4];
    UINT8                    SizeInLBA[4];
} MBR_PARTITION_RECORD;

// MBR Partition Table
typedef struct _MASTER_BOOT_RECORD {
    UINT8                    BootStrapCode[440];
    UINT8                    UniqueMbrSignature[4];
    UINT8                    Unknown[2];
    MBR_PARTITION_RECORD     Partition[4];
    UINT16                   Signature;
} MASTER_BOOT_RECORD;

// GPT Partition Entry
typedef struct _EFI_PARTITION_ENTRY {
    EFI_GUID                 PartitionTypeGUID;
    EFI_GUID                 UniquePartitionGUID;
    EFI_LBA                  StartingLBA;
    EFI_LBA                  EndingLBA;
    UINT64                   Attributes;
    CHAR16                   PartitionName[36];
} EFI_PARTITION_ENTRY;

typedef struct {
    UINT32                   Revision;
    UINT32                   Type;
    UINT8                    System;
    UINT8                    Reserved[7];
    union { // MBR data
       MBR_PARTITION_RECORD  Mbr; // MBR data
       EFI_PARTITION_ENTRY   Gpt; // GPT data
    } Info;
} EFI_PARTITION_INFO_PROTOCOL;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_PARTITION_INFO_PROTOCOL
//------------------------------------------------------------------------------
