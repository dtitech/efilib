//------------------------------------------------------------------------------
// @file
// EFILIB - Device Path to Text
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_DEVPATH_ENC
#define _H_EFILIB_DEVPATH_ENC
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

SINTN EFIAPI _F_DEVPATH_EncNodeU(CHAR8 * Out, CHAR8 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);
SINTN EFIAPI _F_DEVPATH_EncNodeW(CHAR16 * Out, CHAR16 * End, const EFI_DEVICE_PATH_PROTOCOL * DeviceNode, BOOLEAN DisplayOnly, BOOLEAN AllowShortcuts);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_DEVPATH_ENC
//------------------------------------------------------------------------------
