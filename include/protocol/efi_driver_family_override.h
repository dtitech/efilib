//------------------------------------------------------------------------------
// @file
// EFI Driver Family Override Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL
#define _H_EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL_GUID { 0xB1EE129E, 0xDA36, 0x4181, { 0x91, 0xF8, 0x04, 0xA4, 0x92, 0x37, 0x66, 0xA7 } }

//------------------------------------------------------------------------------

struct _EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL;
typedef struct _EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL;

//------------------------------------------------------------------------------

typedef UINT32 (EFIAPI *EFI_DRIVER_FAMILY_OVERRIDE_GET_VERSION)(IN EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL {
    EFI_DRIVER_FAMILY_OVERRIDE_GET_VERSION       GetVersion;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DRIVER_FAMILY_OVERRIDE_PROTOCOL
//------------------------------------------------------------------------------
