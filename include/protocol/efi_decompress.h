//------------------------------------------------------------------------------
// @file
// EFI Decompress Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DECOMPRESS_PROTOCOL
#define _H_EFI_DECOMPRESS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DECOMPRESS_PROTOCOL_GUID   { 0xD8117CFE, 0x94A6, 0x11D4, { 0x9A, 0x3A, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

//------------------------------------------------------------------------------

struct _EFI_DECOMPRESS_PROTOCOL;
typedef struct _EFI_DECOMPRESS_PROTOCOL EFI_DECOMPRESS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DECOMPRESS_GET_INFO)(IN EFI_DECOMPRESS_PROTOCOL *This, IN VOID *Source, IN UINT32 SourceSize, OUT UINT32 *DestinationSize, OUT UINT32 *ScratchSize);
typedef EFI_STATUS (EFIAPI *EFI_DECOMPRESS_DECOMPRESS)(IN EFI_DECOMPRESS_PROTOCOL *This, IN VOID *Source, IN UINT32 SourceSize, IN OUT VOID *Destination, IN UINT32 DestinationSize, IN OUT VOID *Scratch, IN UINT32 ScratchSize);

//------------------------------------------------------------------------------

struct _EFI_DECOMPRESS_PROTOCOL {
    EFI_DECOMPRESS_GET_INFO            GetInfo;
    EFI_DECOMPRESS_DECOMPRESS          Decompress;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DECOMPRESS_PROTOCOL
//------------------------------------------------------------------------------
