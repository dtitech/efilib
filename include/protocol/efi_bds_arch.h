//------------------------------------------------------------------------------
// @file
// EFI BDS Arch Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BDS_ARCH_PROTOCOL
#define _H_EFI_BDS_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_BDS_ARCH_PROTOCOL_GUID     { 0x665E3FF6, 0x46CC, 0x11d4, { 0x9A, 0x38, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

//------------------------------------------------------------------------------

struct _EFI_BDS_ARCH_PROTOCOL;
typedef struct _EFI_BDS_ARCH_PROTOCOL EFI_BDS_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_BDS_ENTRY)(IN CONST EFI_BDS_ARCH_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_BDS_ARCH_PROTOCOL {
    EFI_BDS_ENTRY       Entry;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BDS_ARCH_PROTOCOL
//------------------------------------------------------------------------------
