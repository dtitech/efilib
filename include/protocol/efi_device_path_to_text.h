//------------------------------------------------------------------------------
// @file
// EFI Device Path to Text Protocol
// ADDED: UEFI 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEVICE_PATH_TO_TEXT_PROTOCOL
#define _H_EFI_DEVICE_PATH_TO_TEXT_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_DEVICE_PATH_TO_TEXT_PROTOCOL_GUID         { 0x8B843E20, 0x8132, 0x4852, { 0x90, 0xCC, 0x55, 0x1A, 0x4E, 0x4A, 0x7F, 0x1C } }

//------------------------------------------------------------------------------

typedef CHAR16* (EFIAPI *EFI_DEVICE_PATH_TO_TEXT_NODE)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DeviceNode, IN BOOLEAN DisplayOnly, IN BOOLEAN AllowShortcuts);
typedef CHAR16* (EFIAPI *EFI_DEVICE_PATH_TO_TEXT_PATH)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath, IN BOOLEAN DisplayOnly, IN BOOLEAN AllowShortcuts);

//------------------------------------------------------------------------------

typedef struct _EFI_DEVICE_PATH_TO_TEXT_PROTOCOL {
    EFI_DEVICE_PATH_TO_TEXT_NODE                 ConvertDeviceNodeToText;
    EFI_DEVICE_PATH_TO_TEXT_PATH                 ConvertDevicePathToText;
} EFI_DEVICE_PATH_TO_TEXT_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_DEVICE_PATH_TO_TEXT_PROTOCOL
//------------------------------------------------------------------------------
