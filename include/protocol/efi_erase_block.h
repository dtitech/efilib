//------------------------------------------------------------------------------
// @file
// EFI Erase Block Protocol
// ADDED: UEFI 2.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ERASE_BLOCK_PROTOCOL
#define _H_EFI_ERASE_BLOCK_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ERASE_BLOCK_PROTOCOL_GUID  { 0x95A9A93E, 0xA86E, 0x4926, { 0xAA, 0xEF, 0x99, 0x18, 0xE7, 0x72, 0xD9, 0x87 } }

#define EFI_ERASE_BLOCK_PROTOCOL_REVISION ((2<<16) \(60))

//------------------------------------------------------------------------------

typedef struct {
    EFI_EVENT                Event;
    EFI_STATUS               TransactionStatus;
} EFI_ERASE_BLOCK_TOKEN;

//------------------------------------------------------------------------------

struct _EFI_ERASE_BLOCK_PROTOCOL;
typedef struct _EFI_ERASE_BLOCK_PROTOCOL EFI_ERASE_BLOCK_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_ERASE)(IN EFI_ERASE_BLOCK_PROTOCOL *This, IN UINT32 MediaId, IN EFI_LBA LBA, IN OUT EFI_ERASE_BLOCK_TOKEN *Token, IN UINTN Size);

//------------------------------------------------------------------------------

struct _EFI_ERASE_BLOCK_PROTOCOL {
    UINT64                   Revision;
    UINT32                   EraseLengthGranularity;
    EFI_BLOCK_ERASE          EraseBlocks;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_ERASE_BLOCK_PROTOCOL
//------------------------------------------------------------------------------
