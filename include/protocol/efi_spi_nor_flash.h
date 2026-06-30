//------------------------------------------------------------------------------
// @file
// EFI SPI NOR Flash Protocol
// ADDED: PI 1.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SPI_NOR_FLASH_PROTOCOL
#define _H_EFI_SPI_NOR_FLASH_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_spi_configuration.h>
//------------------------------------------------------------------------------

#define EFI_SPI_NOR_FLASH_PROTOCOL_GUID { 0xB57EC3FE, 0xF833, 0x4BA6, { 0x85, 0x78, 0x2A, 0x7D, 0x6A, 0x87, 0x44, 0x4B } }

//------------------------------------------------------------------------------

struct _EFI_SPI_NOR_FLASH_PROTOCOL;
typedef struct _EFI_SPI_NOR_FLASH_PROTOCOL EFI_SPI_NOR_FLASH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SPI_NOR_FLASH_PROTOCOL_GET_FLASH_ID)(IN CONST EFI_SPI_NOR_FLASH_PROTOCOL *This, OUT UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SPI_NOR_FLASH_PROTOCOL_READ_DATA)(IN CONST EFI_SPI_NOR_FLASH_PROTOCOL *This, IN UINT32 FlashAddress, IN UINT32 LengthInBytes, OUT UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SPI_NOR_FLASH_PROTOCOL_READ_STATUS)(IN CONST EFI_SPI_NOR_FLASH_PROTOCOL *This, IN UINT32 LengthInBytes, OUT UINT8 *FlashStatus);
typedef EFI_STATUS (EFIAPI *EFI_SPI_NOR_FLASH_PROTOCOL_WRITE_STATUS)(IN CONST EFI_SPI_NOR_FLASH_PROTOCOL *This, IN UINT32 LengthInBytes, IN UINT8 *FlashStatus);
typedef EFI_STATUS (EFIAPI *EFI_SPI_NOR_FLASH_PROTOCOL_WRITE_DATA)(IN CONST EFI_SPI_NOR_FLASH_PROTOCOL *This, IN UINT32 FlashAddress, IN UINT32 LengthInBytes, IN UINT8 *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SPI_NOR_FLASH_PROTOCOL_ERASE)(IN CONST EFI_SPI_NOR_FLASH_PROTOCOL *This, IN UINT32 FlashAddress, IN UINT32 BlockCount);

//------------------------------------------------------------------------------

struct _EFI_SPI_NOR_FLASH_PROTOCOL {
    CONST EFI_SPI_PERIPHERAL               *SpiPeripheral;
    UINT32                                  FlashSize;
    UINT8                                   DeviceId[3];
    UINT32                                  EraseBlockBytes;
    EFI_SPI_NOR_FLASH_PROTOCOL_GET_FLASH_ID GetFlashId;
    EFI_SPI_NOR_FLASH_PROTOCOL_READ_DATA    ReadData;
    EFI_SPI_NOR_FLASH_PROTOCOL_READ_DATA    LfReadData;
    EFI_SPI_NOR_FLASH_PROTOCOL_READ_STATUS  ReadStatus;
    EFI_SPI_NOR_FLASH_PROTOCOL_WRITE_STATUS WriteStatus;
    EFI_SPI_NOR_FLASH_PROTOCOL_WRITE_DATA   WriteData;
    EFI_SPI_NOR_FLASH_PROTOCOL_ERASE        Erase;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SPI_NOR_FLASH_PROTOCOL
//------------------------------------------------------------------------------
