//------------------------------------------------------------------------------
// @file
// EFI Properties Table
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
// ADDED: UEFI 2.5
// DEPRECATED: UEFI 2.8
// Replaced by EFI_RT_PROPERTIES_TABLE
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PROPERTIES_TABLE
#define _H_EFI_PROPERTIES_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_PROPERTIES_TABLE_GUID      { 0x880AACA3, 0x4ADC, 0x4A04, { 0x90, 0x79, 0xB7, 0x47, 0x34, 0x08, 0x25, 0xE5 } }

#define EFI_PROPERTIES_TABLE_VERSION   0x00010000

// BIT 0 - description - implies the runtime data is separated from the code
#define EFI_PROPERTIES_RUNTIME_MEMORY_PROTECTION_NON_EXECUTABLE_PE_DATA   0x1

//------------------------------------------------------------------------------

typedef struct _EFI_PROPERTIES_TABLE {
    UINT32         Version;
    UINT32         Length;
    UINT64         MemoryProtectionAttribute;
} EFI_PROPERTIES_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_PROPERTIES_TABLE
//------------------------------------------------------------------------------
