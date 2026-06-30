//------------------------------------------------------------------------------
// @file
// EFI Memory Attributes Table
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
// ADDED: UEFI 2.6
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MEMORY_ATTRIBUTES_TABLE
#define _H_EFI_MEMORY_ATTRIBUTES_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MEMORY_ATTRIBUTES_TABLE_GUID    { 0xdcfa911d, 0x26eb, 0x469f, { 0xa2, 0x20, 0x38, 0xb7, 0xdc, 0x46, 0x12, 0x20 } }

//------------------------------------------------------------------------------

typedef struct _EFI_MEMORY_ATTRIBUTES_TABLE {
    UINT32                   Version;
    UINT32                   NumberOfEntries;
    UINT32                   DescriptorSize;
    UINT32                   Reserved;
    EFI_MEMORY_DESCRIPTOR    Entry[];
} EFI_MEMORY_ATTRIBUTES_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_MEMORY_ATTRIBUTES_TABLE
//------------------------------------------------------------------------------
