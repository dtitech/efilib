//------------------------------------------------------------------------------
// @file
// EFI Simple File System Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SIMPLE_FILE_SYSTEM_PROTOCOL
#define _H_EFI_SIMPLE_FILE_SYSTEM_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_file.h>
//------------------------------------------------------------------------------

#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID { 0x0964E5B22, 0x6459, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }

#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_REVISION 0x00010000

//------------------------------------------------------------------------------

struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;
typedef struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME)(IN EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *This, OUT EFI_FILE_PROTOCOL **Root);

struct _EFI_SIMPLE_FILE_SYSTEM_PROTOCOL {
    UINT64                                  Revision;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME OpenVolume;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SIMPLE_FILE_SYSTEM_PROTOCOL
//------------------------------------------------------------------------------
