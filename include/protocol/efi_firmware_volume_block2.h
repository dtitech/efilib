//------------------------------------------------------------------------------
// @file
// EFI Firmware Volume Block 2 Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL
#define _H_EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_firmware_volume_block.h>
//------------------------------------------------------------------------------

#define EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL_GUID { 0x8F644FA9, 0xE850, 0x4DB1, { 0x9C, 0xE2, 0xB, 0x44, 0x69, 0x8E, 0x8D, 0xA4 } }

// Attributes bit definitions
#define EFI_FVB2_READ_DISABLED_CAP     0x00000001
#define EFI_FVB2_READ_ENABLED_CAP      0x00000002
#define EFI_FVB2_READ_STATUS           0x00000004
#define EFI_FVB2_WRITE_DISABLED_CAP    0x00000008
#define EFI_FVB2_WRITE_ENABLED_CAP     0x00000010
#define EFI_FVB2_WRITE_STATUS          0x00000020
#define EFI_FVB2_LOCK_CAP              0x00000040
#define EFI_FVB2_LOCK_STATUS           0x00000080
#define EFI_FVB2_STICKY_WRITE          0x00000200
#define EFI_FVB2_MEMORY_MAPPED         0x00000400
#define EFI_FVB2_ERASE_POLARITY        0x00000800
#define EFI_FVB2_READ_LOCK_CAP         0x00001000
#define EFI_FVB2_READ_LOCK_STATUS      0x00002000
#define EFI_FVB2_WRITE_LOCK_CAP        0x00004000
#define EFI_FVB2_WRITE_LOCK_STATUS     0x00008000
#define EFI_FVB2_ALIGNMENT             0x001F0000
#define EFI_FVB2_ALIGNMENT_1           0x00000000
#define EFI_FVB2_ALIGNMENT_2           0x00010000
#define EFI_FVB2_ALIGNMENT_4           0x00020000
#define EFI_FVB2_ALIGNMENT_8           0x00030000
#define EFI_FVB2_ALIGNMENT_16          0x00040000
#define EFI_FVB2_ALIGNMENT_32          0x00050000
#define EFI_FVB2_ALIGNMENT_64          0x00060000
#define EFI_FVB2_ALIGNMENT_128         0x00070000
#define EFI_FVB2_ALIGNMENT_256         0x00080000
#define EFI_FVB2_ALIGNMENT_512         0x00090000
#define EFI_FVB2_ALIGNMENT_1K          0x000A0000
#define EFI_FVB2_ALIGNMENT_2K          0x000B0000
#define EFI_FVB2_ALIGNMENT_4K          0x000C0000
#define EFI_FVB2_ALIGNMENT_8K          0x000D0000
#define EFI_FVB2_ALIGNMENT_16K         0x000E0000
#define EFI_FVB2_ALIGNMENT_32K         0x000F0000
#define EFI_FVB2_ALIGNMENT_64K         0x00100000
#define EFI_FVB2_ALIGNMENT_128K        0x00110000
#define EFI_FVB2_ALIGNMENT_256K        0x00120000
#define EFI_FVB2_ALIGNMENT_512K        0x00130000
#define EFI_FVB2_ALIGNMENT_1M          0x00140000
#define EFI_FVB2_ALIGNMENT_2M          0x00150000
#define EFI_FVB2_ALIGNMENT_4M          0x00160000
#define EFI_FVB2_ALIGNMENT_8M          0x00170000
#define EFI_FVB2_ALIGNMENT_16M         0x00180000
#define EFI_FVB2_ALIGNMENT_32M         0x00190000
#define EFI_FVB2_ALIGNMENT_64M         0x001A0000
#define EFI_FVB2_ALIGNMENT_128M        0x001B0000
#define EFI_FVB2_ALIGNMENT_256M        0x001C0000
#define EFI_FVB2_ALIGNMENT_512M        0x001D0000
#define EFI_FVB2_ALIGNMENT_1G          0x001E0000
#define EFI_FVB2_ALIGNMENT_2G          0x001F0000

//------------------------------------------------------------------------------

typedef UINT32 EFI_FVB_ATTRIBUTES_2;

struct _EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL;
typedef struct _EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_FVB2_GET_ATTRIBUTES)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, OUT EFI_FVB_ATTRIBUTES_2 *Attributes);
typedef EFI_STATUS (EFIAPI *EFI_FVB2_SET_ATTRIBUTES)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN OUT EFI_FVB_ATTRIBUTES_2 *Attributes);
typedef EFI_STATUS (EFIAPI *EFI_FVB2_GET_PHYSICAL_ADDRESS)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, OUT EFI_PHYSICAL_ADDRESS *Address);
typedef EFI_STATUS (EFIAPI *EFI_FVB2_GET_BLOCK_SIZE)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN EFI_LBA Lba, OUT UINTN *BlockSize, OUT UINTN *NumberOfBlocks);
typedef EFI_STATUS (EFIAPI *EFI_FVB2_READ)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN EFI_LBA Lba, IN UINTN Offset, IN OUT UINTN *NumBytes, OUT UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_FVB2_WRITE)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN EFI_LBA Lba, IN UINTN Offset, IN OUT UINTN *NumBytes, IN UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_FVB2_ERASE_BLOCKS)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, ...);

//------------------------------------------------------------------------------

struct _EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL {
    EFI_FVB2_GET_ATTRIBUTES            GetAttributes;
    EFI_FVB2_SET_ATTRIBUTES            SetAttributes;
    EFI_FVB2_GET_PHYSICAL_ADDRESS      GetPhysicalAddress;
    EFI_FVB2_GET_BLOCK_SIZE            GetBlockSize;
    EFI_FVB2_READ                      Read;
    EFI_FVB2_WRITE                     Write;
    EFI_FVB2_ERASE_BLOCKS              EraseBlocks;
    EFI_HANDLE                         ParentHandle;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL
//------------------------------------------------------------------------------
