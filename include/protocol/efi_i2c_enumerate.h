//------------------------------------------------------------------------------
// @file
// EFI I2C Enumerate Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_I2C_ENUMERATE_PROTOCOL
#define _H_EFI_I2C_ENUMERATE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_I2C_ENUMERATE_PROTOCOL_GUID { 0xDA8CD7C4, 0x1C00, 0x49E2, { 0x80, 0x3E, 0x52, 0x14, 0xE7, 0x01, 0x89, 0x4C } }

//------------------------------------------------------------------------------

typedef struct _EFI_I2C_DEVICE {
    CONST EFI_GUID          *DeviceGuid;
    UINT32                   DeviceIndex;
    UINT32                   HardwareRevision;
    UINT32                   I2cBusConfiguration;
    UINT32                   SlaveAddressCount;
    CONST UINT32            *SlaveAddressArray;
} EFI_I2C_DEVICE;

struct _EFI_I2C_ENUMERATE_PROTOCOL;
typedef struct _EFI_I2C_ENUMERATE_PROTOCOL EFI_I2C_ENUMERATE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_I2C_ENUMERATE_PROTOCOL_ENUMERATE)(IN CONST EFI_I2C_ENUMERATE_PROTOCOL *This, IN OUT CONST EFI_I2C_DEVICE **Device);
typedef EFI_STATUS (EFIAPI *EFI_I2C_ENUMERATE_PROTOCOL_GET_BUS_FREQUENCY)(IN CONST EFI_I2C_ENUMERATE_PROTOCOL *This, IN UINTN I2cBusConfiguration, OUT UINTN *BusClockHertz);

//------------------------------------------------------------------------------

struct _EFI_I2C_ENUMERATE_PROTOCOL {
    EFI_I2C_ENUMERATE_PROTOCOL_ENUMERATE         Enumerate;
    EFI_I2C_ENUMERATE_PROTOCOL_GET_BUS_FREQUENCY GetBusFrequency;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_I2C_ENUMERATE_PROTOCOL
//------------------------------------------------------------------------------
