//------------------------------------------------------------------------------
// @file
// PI Def
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_PI_DEF
#define _H_PI_DEF
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define PI_1_90_SPECIFICATION_VERSION       ((1 << 16) | (90))
#define PI_1_80_SPECIFICATION_VERSION       ((1 << 16) | (80))
#define PI_1_70_SPECIFICATION_VERSION       ((1 << 16) | (70))
#define PI_1_60_SPECIFICATION_VERSION       ((1 << 16) | (60))
#define PI_1_50_SPECIFICATION_VERSION       ((1 << 16) | (50))
#define PI_1_40_SPECIFICATION_VERSION       ((1 << 16) | (40))
#define PI_1_30_SPECIFICATION_VERSION       ((1 << 16) | (30))
#define PI_1_20_SPECIFICATION_VERSION       ((1 << 16) | (20))
#define PI_1_10_SPECIFICATION_VERSION       ((1 << 16) | (10))
#define PI_1_00_SPECIFICATION_VERSION       ((1 << 16) | (00))
#define PI_0_90_SPECIFICATION_VERSION       ((0 << 16) | (90))
#define PI_SPECIFICATION_VERSION            PI_1_90_SPECIFICATION_VERSION

// Hardware state
#define EFI_MMRAM_OPEN                      0x00000001
#define EFI_MMRAM_CLOSED                    0x00000002
#define EFI_MMRAM_LOCKED                    0x00000004
// Capability
#define EFI_CACHEABLE                       0x00000008
// Logical usage
#define EFI_ALLOCATED                       0x00000010
// Directive prior to usage
#define EFI_NEEDS_TESTING                   0x00000020
#define EFI_NEEDS_ECC_INITIALIZATION        0x00000040

// For backward compatibility
#define EFI_SMRAM_OPEN EFI_MMRAM_OPEN
#define EFI_SMRAM_CLOSED EFI_MMRAM_CLOSED
#define EFI_SMRAM_LOCKED EFI_MMRAM_LOCKED

//------------------------------------------------------------------------------

typedef struct _EFI_MMRAM_DESCRIPTOR {
    EFI_PHYSICAL_ADDRESS       PhysicalStart;
    EFI_PHYSICAL_ADDRESS       CpuStart;
    UINT64                     PhysicalSize;
    UINT64                     RegionState;
} EFI_MMRAM_DESCRIPTOR;

typedef EFI_MMRAM_DESCRIPTOR EFI_SMRAM_DESCRIPTOR;

//------------------------------------------------------------------------------
#endif // _H_PI_DEF
//------------------------------------------------------------------------------
