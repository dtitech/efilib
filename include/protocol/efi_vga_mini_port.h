//------------------------------------------------------------------------------
// @file
// EFI VGA Mini Port Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_VGA_MINI_PORT_PROTOCOL
#define _H_EFI_VGA_MINI_PORT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_VGA_MINI_PORT_PROTOCOL_GUID     { 0xC7735A2F, 0x88F5, 0x4882, { 0xAE, 0x63, 0xFA, 0xAC, 0x8C, 0x8B, 0x86, 0xB3 } }

#define EFI_VGA_MINI_PORT_MODE_80x25        0
#define EFI_VGA_MINI_PORT_MODE_80x50        1

//------------------------------------------------------------------------------

struct _EFI_VGA_MINI_PORT_PROTOCOL;
typedef struct _EFI_VGA_MINI_PORT_PROTOCOL EFI_VGA_MINI_PORT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (*EFI_VGA_MINI_PORT_SET_MODE)(IN EFI_VGA_MINI_PORT_PROTOCOL *This, IN UINTN ModeNumber);

//------------------------------------------------------------------------------

struct _EFI_VGA_MINI_PORT_PROTOCOL {
    EFI_VGA_MINI_PORT_SET_MODE              SetMode;
    UINT64                                  VgaMemoryOffset;
    UINT64                                  CrtcAddressRegisterOffset;
    UINT64                                  CrtcDataRegisterOffset;
    UINT8                                   VgaMemoryBar;
    UINT8                                   CrtcAddressRegisterBar;
    UINT8                                   CrtcDataRegisterBar;
    UINT8                                   MaxMode;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_VGA_MINI_PORT_PROTOCOL
//------------------------------------------------------------------------------
