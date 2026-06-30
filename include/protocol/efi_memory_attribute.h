//------------------------------------------------------------------------------
// @file
// EFI Memory Attribute Protocol
// ADDED: UEFI 2.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MEMORY_ATTRIBUTE_PROTOCOL
#define _H_EFI_MEMORY_ATTRIBUTE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MEMORY_ATTRIBUTE_PROTOCOL_GUID  { 0xF4560CF6, 0x40EC, 0x4B4A, { 0xA1, 0x92, 0xBF, 0x1D, 0x57, 0xD0, 0xB1, 0x89 } }

//------------------------------------------------------------------------------

struct _EFI_MEMORY_ATTRIBUTE_PROTOCOL;
typedef struct _EFI_MEMORY_ATTRIBUTE_PROTOCOL EFI_MEMORY_ATTRIBUTE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_GET_MEMORY_ATTRIBUTES)(IN EFI_MEMORY_ATTRIBUTE_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, OUT UINT64 *Attributes);
typedef EFI_STATUS (EFIAPI *EFI_SET_MEMORY_ATTRIBUTES)(IN EFI_MEMORY_ATTRIBUTE_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, IN UINT64 Attributes);
typedef EFI_STATUS (EFIAPI *EFI_CLEAR_MEMORY_ATTRIBUTES)(IN EFI_MEMORY_ATTRIBUTE_PROTOCOL *This, IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, IN UINT64 Attributes);

//------------------------------------------------------------------------------

struct _EFI_MEMORY_ATTRIBUTE_PROTOCOL {
    EFI_GET_MEMORY_ATTRIBUTES          GetMemoryAttributes;
    EFI_SET_MEMORY_ATTRIBUTES          SetMemoryAttributes;
    EFI_CLEAR_MEMORY_ATTRIBUTES        ClearMemoryAttributes;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MEMORY_ATTRIBUTE_PROTOCOL
//------------------------------------------------------------------------------
