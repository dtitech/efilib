//------------------------------------------------------------------------------
// @file
// EFI PI Def
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PI_DEF
#define _H_EFI_PI_DEF
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

typedef struct _EFI_MMRAM_DESCRIPTOR {
    EFI_PHYSICAL_ADDRESS       PhysicalStart;
    EFI_PHYSICAL_ADDRESS       CpuStart;
    UINT64                     PhysicalSize;
    UINT64                     RegionState;
} EFI_MMRAM_DESCRIPTOR;

typedef EFI_MMRAM_DESCRIPTOR EFI_SMRAM_DESCRIPTOR;

//------------------------------------------------------------------------------
#endif // _H_EFI_PI_DEF
//------------------------------------------------------------------------------
