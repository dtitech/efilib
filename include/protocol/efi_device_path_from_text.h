//------------------------------------------------------------------------------
// @file
// EFI Device Path from Text Protocol
// ADDED: UEFI 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL
#define _H_EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL_GUID       { 0x05C99A21, 0xC70F, 0x4AD2, { 0x8A, 0x5F, 0x35, 0xDF, 0x33, 0x43, 0xF5, 0x1E } }

//------------------------------------------------------------------------------

typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_FROM_TEXT_NODE)(IN CONST CHAR16 *TextDeviceNode);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_FROM_TEXT_PATH)(IN CONST CHAR16 *TextDevicePath);

//------------------------------------------------------------------------------

typedef struct _EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL {
    EFI_DEVICE_PATH_FROM_TEXT_NODE               ConvertTextToDevicNode;
    EFI_DEVICE_PATH_FROM_TEXT_PATH               ConvertTextToDevicPath;
} EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL
//------------------------------------------------------------------------------
