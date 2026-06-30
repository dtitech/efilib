//------------------------------------------------------------------------------
// @file
// EFI SPI IO Protocol
// ADDED: PI 1.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SPI_IO_PROTOCOL
#define _H_EFI_SPI_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_spi_configuration.h>
#include <protocol/efi_legacy_spi_controller.h>
//------------------------------------------------------------------------------

// The SPI peripheral layer provides the GUID for this interface!

//------------------------------------------------------------------------------

typedef enum _EFI_SPI_TRANSACTION_TYPE {
    SPI_TRANSACTION_FULL_DUPLEX        = 0,
    SPI_TRANSACTION_WRITE_ONLY,
    SPI_TRANSACTION_READ_ONLY,
    SPI_TRANSACTION_WRITE_THEN_READ
} EFI_SPI_TRANSACTION_TYPE;

typedef struct _EFI_SPI_BUS_TRANSACTION {
    CONST EFI_SPI_PERIPHERAL          *SpiPeripheral;
    EFI_SPI_TRANSACTION_TYPE           TransactionType;
    BOOLEAN                            DebugTransaction;
    UINT32                             BusWidth;
    UINT32                             FrameSize;
    UINT32                             WriteBytes;
    UINT8                             *WriteBuffer;
    UINT32                             ReadBytes;
    UINT8                             *ReadBuffer;
} EFI_SPI_BUS_TRANSACTION;

struct _EFI_SPI_IO_PROTOCOL;
typedef struct _EFI_SPI_IO_PROTOCOL EFI_SPI_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SPI_IO_PROTOCOL_TRANSACTION)(IN CONST EFI_SPI_IO_PROTOCOL *This, IN EFI_SPI_TRANSACTION_TYPE TransactionType, IN BOOLEAN DebugTransaction, IN UINT32 ClockHz OPTIONAL, IN UINT32 BusWidth, IN UINT32 FrameSize, IN UINT32 WriteBytes, IN UINT8  *WriteBuffer, IN UINT32 ReadBytes, OUT UINT8 *ReadBuffer);
typedef EFI_STATUS (EFIAPI *EFI_SPI_IO_PROTOCOL_UPDATE_SPI_PERIPHERAL)(IN CONST EFI_SPI_IO_PROTOCOL *This, IN CONST EFI_SPI_PERIPHERAL *SpiPeripheral);

//------------------------------------------------------------------------------

struct _EFI_SPI_IO_PROTOCOL {
  CONST EFI_SPI_PERIPHERAL                      *SpiPeripheral;
  CONST EFI_SPI_PERIPHERAL                      *OriginalSpiPeripheral;
  UINT32                                         FrameSizeSupportMask;
  UINT32                                         MaximumTransferBytes;
  UINT32                                         Attributes;
  CONST EFI_LEGACY_SPI_CONTROLLER_PROTOCOL      *LegacySpiProtocol;
  EFI_SPI_IO_PROTOCOL_TRANSACTION                Transaction;
  EFI_SPI_IO_PROTOCOL_UPDATE_SPI_PERIPHERAL      UpdateSpiPeripheral;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SPI_IO_PROTOCOL
//------------------------------------------------------------------------------
