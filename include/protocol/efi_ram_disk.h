//------------------------------------------------------------------------------
// @file
// EFI Ram Disk Protocol
// ADDED: UEFI 2.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_RAM_DISK_PROTOCOL
#define _H_EFI_RAM_DISK_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_RAM_DISK_PROTOCOL_GUID     { 0xAB38A0DF, 0x6873, 0x44A9, { 0x87, 0xE6, 0xD4, 0xEB, 0x56, 0x14, 0x84, 0x49 } }

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_RAM_DISK_REGISTER_RAMDISK)(IN UINT64 RamDiskBase, IN UINT64 RamDiskSize, IN EFI_GUID *RamDiskType, IN EFI_DEVICE_PATH_PROTOCOL *ParentDevicePath OPTIONAL, OUT EFI_DEVICE_PATH_PROTOCOL **DevicePath);
typedef EFI_STATUS (EFIAPI *EFI_RAM_DISK_UNREGISTER_RAMDISK)(IN EFI_DEVICE_PATH_PROTOCOL *DevicePath);

//------------------------------------------------------------------------------

typedef struct _EFI_RAM_DISK_PROTOCOL {
    EFI_RAM_DISK_REGISTER_RAMDISK              Register;
    EFI_RAM_DISK_UNREGISTER_RAMDISK            Unregister;
} EFI_RAM_DISK_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_RAM_DISK_PROTOCOL
//------------------------------------------------------------------------------
