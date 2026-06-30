//------------------------------------------------------------------------------
// @file
// EFI Debugport Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEBUGPORT_PROTOCOL
#define _H_EFI_DEBUGPORT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DEBUGPORT_PROTOCOL_GUID    { 0xEBA4E8D2, 0x3858, 0x41EC, { 0xA2, 0x81, 0x26, 0x47, 0xBA, 0x96, 0x60, 0xD0 } }

//------------------------------------------------------------------------------

struct _EFI_DEBUGPORT_PROTOCOL;
typedef struct _EFI_DEBUGPORT_PROTOCOL EFI_DEBUGPORT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DEBUGPORT_RESET)(IN EFI_DEBUGPORT_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_DEBUGPORT_WRITE)(IN EFI_DEBUGPORT_PROTOCOL *This, IN UINT32 Timeout, IN OUT UINTN *BufferSize, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_DEBUGPORT_READ)(IN EFI_DEBUGPORT_PROTOCOL *This, IN UINT32 Timeout, IN OUT UINTN *BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_DEBUGPORT_POLL)(IN EFI_DEBUGPORT_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_DEBUGPORT_PROTOCOL {
    EFI_DEBUGPORT_RESET      Reset;
    EFI_DEBUGPORT_WRITE      Write;
    EFI_DEBUGPORT_READ       Read;
    EFI_DEBUGPORT_POLL       Poll;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DEBUGPORT_PROTOCOL
//------------------------------------------------------------------------------
