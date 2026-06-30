//------------------------------------------------------------------------------
// @file
// EFI I2C IO Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_I2C_IO_PROTOCOL
#define _H_EFI_I2C_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_i2c_master.h>
//------------------------------------------------------------------------------

#define EFI_I2C_IO_PROTOCOL_GUID       { 0xB60A3E6B, 0x18C4, 0x46E5, { 0xA2, 0x9A, 0xC9, 0xA1, 0x06, 0x65, 0xA2, 0x8E } }

//------------------------------------------------------------------------------

struct _EFI_I2C_IO_PROTOCOL;
typedef struct _EFI_I2C_IO_PROTOCOL EFI_I2C_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_I2C_IO_PROTOCOL_QUEUE_REQUEST)(IN CONST EFI_I2C_IO_PROTOCOL *This, IN UINTN SlaveAddressIndex, IN EFI_EVENT Event OPTIONAL, IN EFI_I2C_REQUEST_PACKET *RequestPacket, OUT EFI_STATUS *I2cStatus OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_I2C_IO_PROTOCOL {
    EFI_I2C_IO_PROTOCOL_QUEUE_REQUEST       QueueRequest;
    CONST EFI_GUID                         *DeviceGuid;
    UINT32                                  DeviceIndex;
    UINT32                                  HardwareRevision;
    CONST EFI_I2C_CONTROLLER_CAPABILITIES  *I2cControllerCapabilities;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_I2C_IO_PROTOCOL
//------------------------------------------------------------------------------
