//------------------------------------------------------------------------------
// @file
// EFI PEI Management Mode Core GUID
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PEI_MM_CORE
#define _H_EFI_PEI_MM_CORE
//------------------------------------------------------------------------------
#include <efi_hob.h>
//------------------------------------------------------------------------------

#define EFI_PEI_MM_CORE_GUID      { 0x8D1B3618, 0x111B, 0x4CBA, { 0xB7, 0x9A, 0x55, 0xB3, 0x2F, 0x60, 0xF0, 0x29 } }

#define EFI_PEI_MM_CORE_LOADED    0x00000001

//------------------------------------------------------------------------------

typedef struct _EFI_PEI_MM_CORE_HOB {
    EFI_HOB_GENERIC_HEADER        Header;
    EFI_GUID                      Name;
    UINT32                        Flags;
} EFI_PEI_MM_CORE_HOB;

//------------------------------------------------------------------------------
#endif // _H_EFI_PEI_MM_CORE
//------------------------------------------------------------------------------
