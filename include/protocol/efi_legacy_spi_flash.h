//------------------------------------------------------------------------------
// @file
// EFI Legacy SPI Flash Protocol
// ADDED: PI 1.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_SPI_FLASH_PROTOCOL
#define _H_EFI_LEGACY_SPI_FLASH_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_spi_nor_flash.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_SPI_FLASH_PROTOCOL_GUID { 0xF01BED57, 0x04BC, 0x4F3F, { 0x96, 0x60, 0xD6, 0xF2, 0xEA, 0x22, 0x82, 0x59 } }

//------------------------------------------------------------------------------

struct _EFI_LEGACY_SPI_FLASH_PROTOCOL;
typedef struct _EFI_LEGACY_SPI_FLASH_PROTOCOL EFI_LEGACY_SPI_FLASH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_LEGACY_SPI_FLASH_PROTOCOL_BIOS_BASE_ADDRESS)(IN CONST EFI_LEGACY_SPI_FLASH_PROTOCOL *This, IN UINT32 BiosBaseAddress);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_SPI_FLASH_PROTOCOL_CLEAR_SPI_PROTECT)(IN CONST EFI_LEGACY_SPI_FLASH_PROTOCOL *This);
typedef BOOLEAN (EFIAPI *EFI_LEGACY_SPI_FLASH_PROTOCOL_IS_RANGE_PROTECTED)(IN CONST EFI_LEGACY_SPI_FLASH_PROTOCOL *This, IN UINT32 BiosAddress, IN UINT32 BlocksToProtect);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_SPI_FLASH_PROTOCOL_PROTECT_NEXT_RANGE)(IN CONST EFI_LEGACY_SPI_FLASH_PROTOCOL *This, IN UINT32 BiosAddress, IN UINT32 BlocksToProtect);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_SPI_FLASH_PROTOCOL_LOCK_CONTROLLER)(IN CONST EFI_LEGACY_SPI_FLASH_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_SPI_FLASH_PROTOCOL {
  EFI_SPI_NOR_FLASH_PROTOCOL                          FlashProtocol;
  EFI_LEGACY_SPI_FLASH_PROTOCOL_BIOS_BASE_ADDRESS     BiosBaseAddress;
  EFI_LEGACY_SPI_FLASH_PROTOCOL_CLEAR_SPI_PROTECT     ClearSpiProtect;
  EFI_LEGACY_SPI_FLASH_PROTOCOL_IS_RANGE_PROTECTED    IsRangeProtected;
  EFI_LEGACY_SPI_FLASH_PROTOCOL_PROTECT_NEXT_RANGE    ProtectNextRange;
  EFI_LEGACY_SPI_FLASH_PROTOCOL_LOCK_CONTROLLER       LockController;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_SPI_FLASH_PROTOCOL
//------------------------------------------------------------------------------
