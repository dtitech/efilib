//------------------------------------------------------------------------------
// @file
// EFI SPI HC Protocol
// ADDED: PI 1.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SPI_HC_PROTOCOL
#define _H_EFI_SPI_HC_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_spi_io.h>
//------------------------------------------------------------------------------

#define EFI_SPI_HOST_GUID              { 0xC74E5DB2, 0xFA96, 0x4AE2, { 0xB3, 0x99, 0x15, 0x97, 0x7F, 0xE3, 0x0, 0x2D } }

// For compatibility reasons, EFI_SPI_HOST_GUID breaks the pattern
#define EFI_SPI_HC_PROTOCOL_GUID       EFI_SPI_HOST_GUID

//------------------------------------------------------------------------------

struct _EFI_SPI_HC_PROTOCOL;
typedef struct _EFI_SPI_HC_PROTOCOL EFI_SPI_HC_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SPI_HC_PROTOCOL_CHIP_SELECT)(IN CONST EFI_SPI_HC_PROTOCOL *This, IN CONST EFI_SPI_PERIPHERAL *SpiPeripheral, IN BOOLEAN PinValue);
typedef EFI_STATUS (EFIAPI *EFI_SPI_HC_PROTOCOL_CLOCK)(IN CONST EFI_SPI_HC_PROTOCOL *This, IN CONST EFI_SPI_PERIPHERAL *SpiPeripheral, IN UINT32 *ClockHz);
typedef EFI_STATUS (EFIAPI *EFI_SPI_HC_PROTOCOL_TRANSACTION)(IN CONST EFI_SPI_HC_PROTOCOL *This, IN EFI_SPI_BUS_TRANSACTION *BusTransaction);

//------------------------------------------------------------------------------

struct _EFI_SPI_HC_PROTOCOL {
    UINT32                             Attributes;
    UINT32                             FrameSizeSupportMask;
    UINT32                             MaximumTransferBytes;
    EFI_SPI_HC_PROTOCOL_CHIP_SELECT    ChipSelect;
    EFI_SPI_HC_PROTOCOL_CLOCK          Clock;
    EFI_SPI_HC_PROTOCOL_TRANSACTION    Transaction;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SPI_HC_PROTOCOL
//------------------------------------------------------------------------------
