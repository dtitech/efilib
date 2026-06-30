//------------------------------------------------------------------------------
// @file
// EFI Management Mode Configuration Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_CONFIGURATION_PROTOCOL
#define _H_EFI_MM_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_CONFIGURATION_PROTOCOL_GUID  { 0x26EEB3DE, 0xB689, 0x492E, { 0x80, 0xF0, 0xBE, 0x8B, 0xD7, 0xDA, 0x4B, 0xA7 } }

//------------------------------------------------------------------------------

typedef struct _EFI_MM_RESERVED_MMRAM_REGION {
    EFI_PHYSICAL_ADDRESS               MmramReservedStart;
    UINT64                             MmramReservedSize;
} EFI_MM_RESERVED_MMRAM_REGION;

struct _EFI_MM_CONFIGURATION_PROTOCOL;
typedef struct _EFI_MM_CONFIGURATION_PROTOCOL EFI_MM_CONFIGURATION_PROTOCOL;
typedef struct _EFI_MM_CONFIGURATION_PROTOCOL EFI_SMM_CONFIGURATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_REGISTER_MM_ENTRY)(IN CONST EFI_MM_CONFIGURATION_PROTOCOL *This, IN EFI_MM_ENTRY_POINT MmEntryPoint);

//------------------------------------------------------------------------------

struct _EFI_MM_CONFIGURATION_PROTOCOL {
    EFI_MM_RESERVED_MMRAM_REGION      *MmramReservedRegions;
    EFI_MM_REGISTER_MM_ENTRY           RegisterMmEntry;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
