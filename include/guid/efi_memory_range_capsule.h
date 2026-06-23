//------------------------------------------------------------------------------
// @file
// EFI Memory Range Capsule
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CAPSULE
#define _H_EFI_CAPSULE
//------------------------------------------------------------------------------
#include <efi_runtime_services.h>
//------------------------------------------------------------------------------

#define EFI_MEMORY_RANGE_CAPSULE_GUID  { 0xde9f0ec, 0x88b6, 0x428f, { 0x97, 0x7a, 0x25, 0x8f, 0x1d, 0xe, 0x5e, 0x72 } }

//------------------------------------------------------------------------------

typedef struct _EFI_MEMORY_RANGE {
    EFI_PHYSICAL_ADDRESS          Address;
    UINT64                        Length;
} EFI_MEMORY_RANGE;

typedef struct _EFI_MEMORY_RANGE_CAPSULE {
    EFI_CAPSULE_HEADER            Header;
    UINT32                        OsRequestedMemoryType;
    UINT64                        NumberOfMemoryRanges;
    EFI_MEMORY_RANGE              MemoryRanges[];
 } EFI_MEMORY_RANGE_CAPSULE;

typedef struct _EFI_MEMORY_RANGE_CAPSULE_RESULT {
    UINT64                        FirmwareMemoryRequirement;
    UINT64                        NumberOfMemoryRanges;
} EFI_MEMORY_RANGE_CAPSULE_RESULT

//------------------------------------------------------------------------------
#endif // _H_EFI_CAPSULE
//------------------------------------------------------------------------------
