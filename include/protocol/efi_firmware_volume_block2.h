//------------------------------------------------------------------------------
// @file
// EFI Firmware Volume Block2 Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL
#define _H_EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL_GUID { 0x8F644FA9, 0xE850, 0x4DB1, { 0x9C, 0xE2, 0xB, 0x44, 0x69, 0x8E, 0x8D, 0xA4 } }

#define EFI_LBA_LIST_TERMINATOR        0xFFFFFFFFFFFFFFFF

//------------------------------------------------------------------------------

typedef UINT32 EFI_FVB_ATTRIBUTES_2;

struct _EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL;
typedef struct _EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI * EFI_FVB_GET_ATTRIBUTES)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, OUT EFI_FVB_ATTRIBUTES_2 *Attributes);
typedef EFI_STATUS (EFIAPI * EFI_FVB_SET_ATTRIBUTES)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN OUT EFI_FVB_ATTRIBUTES_2 *Attributes);
typedef EFI_STATUS (EFIAPI * EFI_FVB_GET_PHYSICAL_ADDRESS)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, OUT EFI_PHYSICAL_ADDRESS *Address);
typedef EFI_STATUS (EFIAPI * EFI_FVB_GET_BLOCK_SIZE)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN EFI_LBA Lba, OUT UINTN *BlockSize, OUT UINTN *NumberOfBlocks);
typedef EFI_STATUS (EFIAPI *EFI_FVB_READ)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN EFI_LBA Lba, IN UINTN Offset, IN OUT UINTN *NumBytes, OUT UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI * EFI_FVB_WRITE)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, IN EFI_LBA Lba, IN UINTN Offset, IN OUT UINTN *NumBytes, IN UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI * EFI_FVB_ERASE_BLOCKS)(IN CONST EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL *This, ...);

//------------------------------------------------------------------------------

struct _EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL {
    EFI_FVB_GET_ATTRIBUTES             GetAttributes;
    EFI_FVB_SET_ATTRIBUTES             SetAttributes;
    EFI_FVB_GET_PHYSICAL_ADDRESS       GetPhysicalAddress;
    EFI_FVB_GET_BLOCK_SIZE             GetBlockSize;
    EFI_FVB_READ                       Read;
    EFI_FVB_WRITE                      Write;
    EFI_FVB_ERASE_BLOCKS               EraseBlocks;
    EFI_HANDLE                         ParentHandle;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_VOLUME_BLOCK2_PROTOCOL
//------------------------------------------------------------------------------
