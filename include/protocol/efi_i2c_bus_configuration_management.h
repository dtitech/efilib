//------------------------------------------------------------------------------
// @file
// EFI I2C Bus Configuration Management Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL
#define _H_EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL_GUID { 0x55B71FB5, 0x17C6, 0x410E, { 0xB5, 0xBD, 0x5F, 0xA2, 0xE3, 0xD4, 0x46, 0x6B } }

//------------------------------------------------------------------------------

struct _EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL;
typedef struct _EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL_ENABLE_I2C_BUS_CONFIGURATION)(IN CONST EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL *This, IN UINTN I2cBusConfiguration, IN EFI_EVENT Event OPTIONAL, IN EFI_STATUS *I2cStatus OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL {
    EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL_ENABLE_I2C_BUS_CONFIGURATION EnableI2cBusConfiguration;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
