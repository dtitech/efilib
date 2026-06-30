//------------------------------------------------------------------------------
// @file
// EFI Driver Configuration 2 Protocol
// ADDED: UEFI 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DRIVER_CONFIGURATION2_PROTOCOL
#define _H_EFI_DRIVER_CONFIGURATION2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_driver_configuration.h>
//------------------------------------------------------------------------------

#define EFI_DRIVER_CONFIGURATION2_PROTOCOL_GUID  { 0xBFD7DC1D, 0x24F1, 0x40D9, { 0x82, 0xE7, 0x2E, 0x09, 0xBB, 0x6B, 0x4E, 0xBE } }

//------------------------------------------------------------------------------

typedef struct _EFI_DRIVER_CONFIGURATION_PROTOCOL EFI_DRIVER_CONFIGURATION2_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_DRIVER_CONFIGURATION2_PROTOCOL
//------------------------------------------------------------------------------
