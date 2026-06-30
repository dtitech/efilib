//------------------------------------------------------------------------------
// @file
// EFI SPI Configuration Protocol
// ADDED: PI 1.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SPI_CONFIGURATION_PROTOCOL
#define _H_EFI_SPI_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_SPI_CONFIGURATION_GUID     { 0x85A6D3E6, 0xB65B, 0x4AFC, { 0xB3, 0x8F, 0xC6, 0xD5, 0x4A, 0xF6, 0xDD, 0xC8 } }

//------------------------------------------------------------------------------

typedef struct _EFI_SPI_PART
{
    CONST CHAR16                      *Vendor;
    CONST CHAR16                      *PartNumber;
    UINT32                             MinClockHz;
    UINT32                             MaxClockHz;
    BOOLEAN                            ChipSelectPolarity;
} EFI_SPI_PART;

struct _EFI_SPI_PERIPHERAL;
typedef struct _EFI_SPI_PERIPHERAL EFI_SPI_PERIPHERAL;

struct _EFI_SPI_BUS;
typedef struct _EFI_SPI_BUS EFI_SPI_BUS;

struct _EFI_SPI_CONFIGURATION_PROTOCOL;
typedef struct _EFI_SPI_CONFIGURATION_PROTOCOL EFI_SPI_CONFIGURATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SPI_CHIP_SELECT)(IN CONST EFI_SPI_PERIPHERAL *SpiPeripheral, IN BOOLEAN PinValue);
typedef EFI_STATUS (EFIAPI *EFI_SPI_CLOCK)(IN CONST EFI_SPI_PERIPHERAL *SpiPeripheral, IN UINT32 *ClockHz);

//------------------------------------------------------------------------------

struct _EFI_SPI_PERIPHERAL
{
    CONST EFI_SPI_PERIPHERAL          *NextSpiPeripheral;
    CONST CHAR16                      *FriendlyName;
    CONST EFI_GUID                    *SpiPeripheralDriverGuid;
    CONST EFI_SPI_PART                *SpiPart;
    UINT32                             MaxClockHz;
    BOOLEAN                            ClockPolarity;
    BOOLEAN                            ClockPhase;
    UINT32                             Attributes;
    CONST VOID                        *ConfigurationData;
    CONST EFI_SPI_BUS                 *SpiBus;
    EFI_SPI_CHIP_SELECT                ChipSelect;
    VOID                              *ChipSelectParameter;
};

struct _EFI_SPI_BUS {
    CONST CHAR16                      *FriendlyName;
    CONST EFI_SPI_PERIPHERAL          *Peripherallist;
    CONST EFI_DEVICE_PATH_PROTOCOL    *ControllerPath;
    EFI_SPI_CLOCK                      Clock;
    VOID                              *ClockParameter;
};

struct _EFI_SPI_CONFIGURATION_PROTOCOL {
    UINT32                             BusCount;
    CONST EFI_SPI_BUS *CONST *CONST    Buslist;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SPI_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
