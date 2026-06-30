//------------------------------------------------------------------------------
// @file
// EFI Deferred Image Load Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEFERRED_IMAGE_LOAD_PROTOCOL
#define _H_EFI_DEFERRED_IMAGE_LOAD_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_DEFERRED_IMAGE_LOAD_PROTOCOL_GUID { 0x15853D7C, 0x3DDF, 0x43E0, { 0xA1, 0xCB, 0xEB, 0xF8, 0x5B, 0x8F, 0x87, 0x2C } }

//------------------------------------------------------------------------------

struct _EFI_DEFERRED_IMAGE_LOAD_PROTOCOL;
typedef struct _EFI_DEFERRED_IMAGE_LOAD_PROTOCOL EFI_DEFERRED_IMAGE_LOAD_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DEFERRED_IMAGE_INFO)(IN EFI_DEFERRED_IMAGE_LOAD_PROTOCOL *This, IN UINTN ImageIndex, OUT EFI_DEVICE_PATH_PROTOCOL **ImageDevicePath, OUT VOID **Image, OUT UINTN *ImageSize, OUT BOOLEAN *BootOption);

//------------------------------------------------------------------------------

struct _EFI_DEFERRED_IMAGE_LOAD_PROTOCOL {
    EFI_DEFERRED_IMAGE_INFO            GetImageInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DEFERRED_IMAGE_LOAD_PROTOCOL
//------------------------------------------------------------------------------
