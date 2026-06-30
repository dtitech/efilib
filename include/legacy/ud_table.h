//------------------------------------------------------------------------------
// @file
// UD Table
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_UD_TABLE
#define _H_UD_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

typedef struct _UDC_ATTRIBUTES {
    UINT8               DirectoryServiceValidity:1;
    UINT8               RabcaUsedFlag:1;
    UINT8               ExecuteHddDiagnosticsFlag:1;
    UINT8               Reserved:5;
} UDC_ATTRIBUTES;

typedef struct _UD_TABLE {
    UDC_ATTRIBUTES      Attributes;
    UINT8               DeviceNumber;
    UINT8               BbsTableEntryNumberForParentDevice;
    UINT8               BbsTableEntryNumberForBoot;
    UINT8               BbtTableEntryNumberForHddDiag;
    UINT8               BeerData[128];
    UINT8               ServiceAreaData[64];
} UD_TABLE;

//------------------------------------------------------------------------------
#endif // _H_UD_TABLE
//------------------------------------------------------------------------------
