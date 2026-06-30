//------------------------------------------------------------------------------
// @file
// HDD Info
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_HDD_INFO
#define _H_HDD_INFO
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// Status values
#define HDD_PRIMARY                    0x01
#define HDD_SECONDARY                  0x02
#define HDD_MASTER_ATAPI               0x04
#define HDD_SLAVE_ATAPI                0x08
#define HDD_MASTER_ATAPI_ZIPDISK       0x10
#define HDD_MASTER_IDE                 0x20
#define HDD_SLAVE_IDE                  0x40
#define HDD_SLAVE_ATAPI_ZIPDISK        0x80

//------------------------------------------------------------------------------

typedef struct _ATAPI_IDENTIFY {
    UINT16              Raw[256];
} ATAPI_IDENTIFY;

typedef struct _HDD_INFO {
    UINT16              Status;
    UINT32              Bus;
    UINT32              Device;
    UINT32              Function;
    UINT16              CommandBaseAddress;
    UINT16              ControlBaseAddress;
    UINT16              BusMasterAddress;
    UINT8               HddIrq;
    ATAPI_IDENTIFY      IdentifyDrive[2];
} HDD_INFO;

//------------------------------------------------------------------------------
#endif // _H_HDD_INFO
//------------------------------------------------------------------------------
