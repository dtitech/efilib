//------------------------------------------------------------------------------
// @file
// EFI Firmware Volume Block Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL
#define _H_EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL_GUID  { 0xDE28BC59, 0x6228, 0x41BD, { 0xBD, 0xF6, 0xA3, 0xB9, 0xAD,0xB5, 0x8D, 0xA1 } }

// For backward compatibility
#define FW_VOLUME_BLOCK_PROTOCOL_GUID EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL_GUID

#define EFI_LBA_LIST_TERMINATOR        0xFFFFFFFFFFFFFFFF

// Attributes bit definitions
#define EFI_FVB_READ_DISABLED_CAP      0x00000001
#define EFI_FVB_READ_ENABLED_CAP       0x00000002
#define EFI_FVB_READ_STATUS            0x00000004
#define EFI_FVB_WRITE_DISABLED_CAP     0x00000008
#define EFI_FVB_WRITE_ENABLED_CAP      0x00000010
#define EFI_FVB_WRITE_STATUS           0x00000020
#define EFI_FVB_LOCK_CAP               0x00000040
#define EFI_FVB_LOCK_STATUS            0x00000080
#define EFI_FVB_STICKY_WRITE           0x00000200
#define EFI_FVB_MEMORY_MAPPED          0x00000400
#define EFI_FVB_ERASE_POLARITY         0x00000800
#define EFI_FVB_ALIGNMENT_CAP          0x00008000
#define EFI_FVB_ALIGNMENT_2            0x00010000
#define EFI_FVB_ALIGNMENT_4            0x00020000
#define EFI_FVB_ALIGNMENT_8            0x00040000
#define EFI_FVB_ALIGNMENT_16           0x00080000
#define EFI_FVB_ALIGNMENT_32           0x00100000
#define EFI_FVB_ALIGNMENT_64           0x00200000
#define EFI_FVB_ALIGNMENT_128          0x00400000
#define EFI_FVB_ALIGNMENT_256          0x00800000
#define EFI_FVB_ALIGNMENT_512          0x01000000
#define EFI_FVB_ALIGNMENT_1K           0x02000000
#define EFI_FVB_ALIGNMENT_2K           0x04000000
#define EFI_FVB_ALIGNMENT_4K           0x08000000
#define EFI_FVB_ALIGNMENT_8K           0x10000000
#define EFI_FVB_ALIGNMENT_16K          0x20000000
#define EFI_FVB_ALIGNMENT_32K          0x40000000
#define EFI_FVB_ALIGNMENT_64K          0x80000000

//------------------------------------------------------------------------------

typedef UINT32 EFI_FVB_ATTRIBUTES;

struct _EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL;
typedef struct _EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_FVB_GET_ATTRIBUTES)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, OUT EFI_FVB_ATTRIBUTES *Attributes);
typedef EFI_STATUS (EFIAPI *EFI_FVB_SET_ATTRIBUTES)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, IN OUT EFI_FVB_ATTRIBUTES *Attributes);
typedef EFI_STATUS (EFIAPI *EFI_FVB_GET_PHYSICAL_ADDRESS)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, OUT EFI_PHYSICAL_ADDRESS *Address);
typedef EFI_STATUS (EFIAPI *EFI_FVB_GET_BLOCK_SIZE)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, IN EFI_LBA Lba, OUT UINTN *BlockSize, OUT UINTN *NumberOfBlocks);
typedef EFI_STATUS (EFIAPI *EFI_FVB_READ)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, IN EFI_LBA Lba, IN UINTN Offset, IN OUT UINTN *NumBytes, OUT UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_FVB_WRITE)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, IN EFI_LBA Lba, IN UINTN Offset, IN OUT UINTN *NumBytes, IN UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_FVB_ERASE_BLOCKS)(IN EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL *This, ...);

//------------------------------------------------------------------------------

typedef struct _EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL {
    EFI_FVB_GET_ATTRIBUTES             GetAttributes;
    EFI_FVB_SET_ATTRIBUTES             SetAttributes;
    EFI_FVB_GET_PHYSICAL_ADDRESS       GetPhysicalAddress;
    EFI_FVB_GET_BLOCK_SIZE             GetBlockSize;
    EFI_FVB_READ                       Read;
    EFI_FVB_WRITE                      Write;
    EFI_FVB_ERASE_BLOCKS               EraseBlocks;
    EFI_HANDLE                         ParentHandle;
} EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL
//------------------------------------------------------------------------------
