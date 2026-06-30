//------------------------------------------------------------------------------
// @file
// EFI Driver Supported EFI Version Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DRIVER_SUPPORTED_EFI_VERSION_PROTOCOL
#define _H_EFI_DRIVER_SUPPORTED_EFI_VERSION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DRIVER_SUPPORTED_EFI_VERSION_PROTOCOL_GUID { 0x5C198761, 0x16A8, 0x4E69, { 0x97, 0x2C, 0x89, 0xD6, 0x79, 0x54, 0xF8, 0x1D } }

//------------------------------------------------------------------------------

typedef struct _EFI_DRIVER_SUPPORTED_EFI_VERSION_PROTOCOL {
    UINT32                   Length;
    UINT32                   FirmwareVersion;
} EFI_DRIVER_SUPPORTED_EFI_VERSION_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_DRIVER_SUPPORTED_EFI_VERSION_PROTOCOL
//------------------------------------------------------------------------------
