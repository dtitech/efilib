//------------------------------------------------------------------------------
// @file
// EFI Configuration Table definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CONFIGURATION_TABLE
#define _H_EFI_CONFIGURATION_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

typedef struct _EFI_CONFIGURATION_TABLE {
    EFI_GUID                                VendorGuid;
    VOID                                   *VendorTable;
} EFI_CONFIGURATION_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_CONFIGURATION_TABLE
//------------------------------------------------------------------------------
