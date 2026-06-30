//------------------------------------------------------------------------------
// @file
// EFI I2C Host Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_I2C_HOST_PROTOCOL
#define _H_EFI_I2C_HOST_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_i2c_master.h>
//------------------------------------------------------------------------------

#define EFI_I2C_HOST_PROTOCOL_GUID     { 0xA5AAB9E3, 0xC727, 0x48CD, { 0x8B, 0xBF, 0x42, 0x72, 0x33, 0x85, 0x49, 0x48 } }

//------------------------------------------------------------------------------

struct _EFI_I2C_HOST_PROTOCOL;
typedef struct _EFI_I2C_HOST_PROTOCOL EFI_I2C_HOST_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_I2C_HOST_PROTOCOL_QUEUE_REQUEST)(IN CONST EFI_I2C_HOST_PROTOCOL *This, IN UINTN I2cBusConfiguration, IN UINTN SlaveAddress, IN EFI_EVENT Event OPTIONAL, IN EFI_I2C_REQUEST_PACKET *RequestPacket, OUT EFI_STATUS *I2cStatus OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_I2C_HOST_PROTOCOL {
    EFI_I2C_HOST_PROTOCOL_QUEUE_REQUEST     QueueRequest;
    CONST EFI_I2C_CONTROLLER_CAPABILITIES  *I2cControllerCapabilities;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_I2C_HOST_PROTOCOL
//------------------------------------------------------------------------------
