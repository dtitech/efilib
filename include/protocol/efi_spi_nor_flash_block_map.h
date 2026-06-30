//------------------------------------------------------------------------------
// @file
// EFI SPI NOR Flash Block Map Protocol
// ADDED: PI 1.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL
#define _H_EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_spi_configuration.h>
//------------------------------------------------------------------------------

#define EFI_SPI_NOR_FLASH_BLOCK_MAP_GUID {0xEEFF0EF1, 0x6A4C, 0x4B4B, { 0x9F, 0x84, 0x59, 0x04, 0x5C, 0x63, 0x4B, 0xC3 } }

// For compatibility reasons, EFI_SPI_NOR_FLASH_BLOCK_MAP_GUID breaks the pattern
#define EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL_GUID EFI_SPI_NOR_FLASH_BLOCK_MAP_GUID

//------------------------------------------------------------------------------

struct _EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL;
typedef struct _EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL;

//------------------------------------------------------------------------------

typedef struct {
    UINT32         RegionAddress;
    UINT32         RegionSize;
    UINT32         BlockSize;
} EFI_SPI_NOR_FLASH_BLOCK_MAP;

//------------------------------------------------------------------------------

struct _EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL {
    EFI_SPI_PERIPHERAL                *SpiPeriphral;
    EFI_SPI_NOR_FLASH_BLOCK_MAP        SpiBlockMap[];
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SPI_NOR_FLASH_BLOCK_MAP_PROTOCOL
//------------------------------------------------------------------------------
