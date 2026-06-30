//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Communicate Header GUIDs
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_COMMUNICATE_HEADER
#define _H_EFI_SMM_COMMUNICATE_HEADER
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define SMM_COMMUNICATE_HEADER_GUID                   { 0xF328E36C, 0x23B6, 0x4A95, { 0x85, 0x4B, 0x32, 0xE1, 0x95, 0x34, 0xCD, 0x75 } }

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_COMMUNICATE_HEADER {
    EFI_GUID       HeaderGuid;
    UINTN          MessageLength;
    UINT8          Data[];
} EFI_SMM_COMMUNICATE_HEADER;

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_COMMUNICATE_HEADER
//------------------------------------------------------------------------------
