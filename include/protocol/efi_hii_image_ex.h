//------------------------------------------------------------------------------
// @file
// EFI HII Image Ex Protocol
// ADDED: UEFI 2.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_IMAGE_EX_PROTOCOL
#define _H_EFI_HII_IMAGE_EX_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_image.h>
//------------------------------------------------------------------------------

#define EFI_HII_IMAGE_EX_PROTOCOL_GUID { 0x1A1241E6, 0x8F19, 0x41A9, { 0xBC, 0x0E, 0xE8, 0xEF, 0x39, 0xE0, 0x65, 0x46 } }

//------------------------------------------------------------------------------

struct _EFI_HII_IMAGE_EX_PROTOCOL;
typedef struct _EFI_HII_IMAGE_EX_PROTOCOL EFI_HII_IMAGE_EX_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_NEW_IMAGE_EX)(IN CONST EFI_HII_IMAGE_EX_PROTOCOL *This, IN EFI_HII_HANDLE PackageList, OUT EFI_IMAGE_ID *ImageId, IN OUT EFI_IMAGE_INPUT *Image);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_IMAGE_EX)(IN CONST EFI_HII_IMAGE_EX_PROTOCOL *This, IN EFI_HII_HANDLE PackageList, IN EFI_IMAGE_ID ImageId, OUT EFI_IMAGE_INPUT *Image);
typedef EFI_STATUS (EFIAPI *EFI_HII_SET_IMAGE_EX)(IN CONST EFI_HII_IMAGE_EX_PROTOCOL *This, IN EFI_HII_HANDLE PackageList, IN EFI_IMAGE_ID ImageId, IN CONST EFI_IMAGE_INPUT *Image);
typedef EFI_STATUS (EFIAPI *EFI_HII_DRAW_IMAGE_EX)(IN CONST EFI_HII_IMAGE_EX_PROTOCOL *This, IN EFI_HII_DRAW_FLAGS Flags, IN CONST EFI_IMAGE_INPUT *Image, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN BltX, IN UINTN BltY);
typedef EFI_STATUS (EFIAPI *EFI_HII_DRAW_IMAGE_ID_EX)(IN CONST EFI_HII_IMAGE_EX_PROTOCOL *This, IN EFI_HII_DRAW_FLAGS Flags, IN EFI_HII_HANDLE PackageList, IN EFI_IMAGE_ID ImageId, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN BltX, IN UINTN BltY);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_IMAGE_INFO)(IN CONST EFI_HII_IMAGE_EX_PROTOCOL *This, IN EFI_HII_HANDLE PackageList, IN EFI_IMAGE_ID ImageId, OUT EFI_IMAGE_OUTPUT *Image);

//------------------------------------------------------------------------------

struct _EFI_HII_IMAGE_EX_PROTOCOL {
    EFI_HII_NEW_IMAGE_EX               NewImageEx;
    EFI_HII_GET_IMAGE_EX               GetImageEx;
    EFI_HII_SET_IMAGE_EX               SetImageEx;
    EFI_HII_DRAW_IMAGE_EX              DrawImageEx;
    EFI_HII_DRAW_IMAGE_ID_EX           DrawImageIdEx;
    EFI_HII_GET_IMAGE_INFO             GetImageInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_IMAGE_EX_PROTOCOL
//------------------------------------------------------------------------------
