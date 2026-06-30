//------------------------------------------------------------------------------
// @file
// EFI Block IO 2 Protocol
// ADDED: EFI 2.3.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BLOCK_IO2_PROTOCOL
#define _H_EFI_BLOCK_IO2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_block_io.h>
//------------------------------------------------------------------------------

#define EFI_BLOCK_IO2_PROTOCOL_GUID    { 0xA77B2472, 0xE282, 0x4E9F, { 0xA2, 0x45, 0xC2, 0xC0, 0xE2, 0x7B, 0xBC, 0xC1 } }

//------------------------------------------------------------------------------

typedef struct _EFI_BLOCK_IO2_TOKEN {
    EFI_EVENT           Event;
    EFI_STATUS          TransactionStatus;
} EFI_BLOCK_IO2_TOKEN;

//------------------------------------------------------------------------------

struct _EFI_BLOCK_IO2_PROTOCOL;
typedef struct _EFI_BLOCK_IO2_PROTOCOL EFI_BLOCK_IO2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_RESET_EX)(IN EFI_BLOCK_IO2_PROTOCOL *This, IN BOOLEAN ExtendedVerification);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_READ_EX)(IN EFI_BLOCK_IO2_PROTOCOL *This, IN UINT32 MediaId, IN EFI_LBA LBA, IN OUT EFI_BLOCK_IO2_TOKEN *Token, IN UINTN BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_WRITE_EX)(IN EFI_BLOCK_IO2_PROTOCOL *This, IN UINT32 MediaId, IN EFI_LBA LBA, IN OUT EFI_BLOCK_IO2_TOKEN *Token, IN UINTN BufferSize, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_FLUSH_EX)(IN EFI_BLOCK_IO2_PROTOCOL *This, IN OUT EFI_BLOCK_IO2_TOKEN *Token);

//------------------------------------------------------------------------------

struct _EFI_BLOCK_IO2_PROTOCOL {
    EFI_BLOCK_IO_MEDIA      *Media;
    EFI_BLOCK_RESET_EX       Reset;
    EFI_BLOCK_READ_EX        ReadBlocksEx;
    EFI_BLOCK_WRITE_EX       WriteBlocksEx;
    EFI_BLOCK_FLUSH_EX       FlushBlocksEx;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BLOCK_IO2_PROTOCOL
//------------------------------------------------------------------------------
