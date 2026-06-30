//------------------------------------------------------------------------------
// @file
// EFI UFS Device Config Protocol
// ADDED: UEFI 2.7
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_UFS_DEVICE_CONFIG_PROTOCOL
#define _H_EFI_UFS_DEVICE_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_UFS_DEVICE_CONFIG_GUID     { 0xB81BFAB0, 0xEB3, 0x4CF9, { 0x84, 0x65, 0x7F, 0xA9, 0x86, 0x36, 0x16, 0x64 } }

//------------------------------------------------------------------------------

struct _EFI_UFS_DEVICE_CONFIG_PROTOCOL;
typedef struct _EFI_UFS_DEVICE_CONFIG_PROTOCOL EFI_UFS_DEVICE_CONFIG_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_UFS_DEVICE_CONFIG_RW_DESCRIPTOR)(IN EFI_UFS_DEVICE_CONFIG_PROTOCOL *This, IN BOOLEAN Read, IN UINT8 DescId, IN UINT8 Index, IN UINT8 Selector, IN OUT UINT8 Descriptor, IN OUT UINT32 *DescSize);
typedef EFI_STATUS (EFIAPI *EFI_UFS_DEVICE_CONFIG_RW_FLAG)(IN EFI_UFS_DEVICE_CONFIG_PROTOCOL *This, IN BOOLEAN Read, IN UINT8 FlagId, IN OUT UINT8 *Flag);
typedef EFI_STATUS (EFIAPI *EFI_UFS_DEVICE_CONFIG_RW_ATTRIBUTE)(IN EFI_UFS_DEVICE_CONFIG_PROTOCOL *This, IN BOOLEAN Read, IN UINT8 AttrId, IN UINT8 Index, IN UINT8 Selector, IN OUT UINT8 *Attribute, IN OUT UINT32 *AttrSize);

//------------------------------------------------------------------------------

typedef struct _EFI_UFS_DEVICE_CONFIG_PROTOCOL {
  EFI_UFS_DEVICE_CONFIG_RW_DESCRIPTOR        RwUfsDescriptor;
  EFI_UFS_DEVICE_CONFIG_RW_FLAG              RwUfsFlag;
  EFI_UFS_DEVICE_CONFIG_RW_ATTRIBUTE         RwUfsAttribute;
} EFI_UFS_DEVICE_CONFIG_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_UFS_DEVICE_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
