//------------------------------------------------------------------------------
// @file
// BBS Table
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_BBS_TABLE
#define _H_BBS_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// BootPriority values
#define BBS_DO_NOT_BOOT_FROM      0xFFFC
#define BBS_LOWEST_PRIORITY       0xFFFD
#define BBS_UNPRIORITIZED_ENTRY   0xFFFE
#define BBS_IGNORE_ENTRY          0xFFFF

// DeviceType values
#define BBS_FLOPPY                0x01
#define BBS_HARDDISK              0x02
#define BBS_CDROM                 0x03
#define BBS_PCMCIA                0x04
#define BBS_USB                   0x05
#define BBS_EMBED_NETWORK         0x06
#define BBS_BEV_DEVICE            0x80
#define BBS_UNKNOWN               0xFF

//------------------------------------------------------------------------------

typedef struct _BBS_STATUS_FLAGS {
    UINT16              OldPosition:4;
    UINT16              Reserved1:4;
    UINT16              Enabled:1;
    UINT16              Failed:1;
    UINT16              MediaPresent:2;
    UINT16              Reserved2:4;
} BBS_STATUS_FLAGS ;

typedef struct _BBS_TABLE {
    UINT16              BootPriority;
    UINT32              Bus;
    UINT32              Device;
    UINT32              Function;
    UINT8               Class;
    UINT8               SubClass;
    UINT16              MfgStringOffset;
    UINT16              MfgStringSegment;
    UINT16              DeviceType;
    BBS_STATUS_FLAGS    StatusFlags;
    UINT16              BootHandlerOffset;
    UINT16              BootHandlerSegment;
    UINT16              DescStringOffset;
    UINT16              DescStringSegment;
    UINT32              InitPerReserved;
    UINT32              AdditionalIrq13Handler;
    UINT32              AdditionalIrq18Handler;
    UINT32              AdditionalIrq19Handler;
    UINT32              AdditionalIrq40Handler;
    UINT8               AssignedDriveNumber;
    UINT32              AdditionalIrq41Handler;
    UINT32              AdditionalIrq46Handler;
    UINT32              IBV1;
    UINT32              IBV2;
} BBS_TABLE;

//------------------------------------------------------------------------------
#endif // _H_BBS_TABLE
//------------------------------------------------------------------------------
