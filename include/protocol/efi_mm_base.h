//------------------------------------------------------------------------------
// @file
// EFI Management Mode Base Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_BASE_PROTOCOL
#define _H_EFI_MM_BASE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_BASE_PROTOCOL_GUID      { 0xF4CCBFB7, 0xF6E0, 0x47FD, { 0x9D, 0xD4, 0x10, 0xA8, 0xF1, 0x50, 0xC1, 0x91 } }

//------------------------------------------------------------------------------

struct _EFI_MM_BASE_PROTOCOL;
typedef struct _EFI_MM_BASE_PROTOCOL EFI_MM_BASE_PROTOCOL;
typedef struct _EFI_MM_BASE_PROTOCOL EFI_SMM_BASE2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_INSIDE_OUT)(IN CONST EFI_MM_BASE_PROTOCOL *This, OUT BOOLEAN *InMmram);
typedef EFI_STATUS (EFIAPI *EFI_MM_GET_MMST_LOCATION)(IN CONST EFI_MM_BASE_PROTOCOL *This, IN OUT EFI_MM_SYSTEM_TABLE **Mmst);

//------------------------------------------------------------------------------

struct _EFI_MM_BASE_PROTOCOL {
    EFI_MM_INSIDE_OUT                  InMm;
    EFI_MM_GET_MMST_LOCATION           GetMmstLocation;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_BASE_PROTOCOL
//------------------------------------------------------------------------------
