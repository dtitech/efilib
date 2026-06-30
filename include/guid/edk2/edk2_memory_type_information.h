//------------------------------------------------------------------------------
// @file
// EDK2 Memory Type Information GUID
//
// Copyright (c) 2006, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_MEMORY_TYPE_INFORMATION
#define _H_EDK2_MEMORY_TYPE_INFORMATION
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EDK2_MEMORY_TYPE_INFORMATION_GUID        { 0x4C19049F, 0x4137, 0x4DD3, { 0x9C, 0x10, 0x8B, 0x97, 0xA8, 0x3F, 0xFD, 0xFA } }

#define EDK2_MEMORY_TYPE_INFORMATION_VARIABLE_NAME    L"MemoryTypeInformation"

//------------------------------------------------------------------------------

typedef struct _EDK2_MEMORY_TYPE_INFORMATION {
    UINT32              Type;                    // EFI memory type defined in UEFI specification.
    UINT32              NumberOfPages;           // The pages of this type memory.
} EDK2_MEMORY_TYPE_INFORMATION;

//------------------------------------------------------------------------------
#endif // _H_EDK2_MEMORY_TYPE_INFORMATION
//------------------------------------------------------------------------------
