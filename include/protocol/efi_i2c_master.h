//------------------------------------------------------------------------------
// @file
// EFI I2C Master Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_I2C_MASTER_PROTOCOL
#define _H_EFI_I2C_MASTER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_I2C_MASTER_PROTOCOL_GUID   { 0xCD72881F, 0x45B5, 0x4FEB, { 0x98, 0xC8, 0x31, 0x3D, 0xA8, 0x11, 0x74, 0x62 } }

#define I2C_FLAG_READ                  0x00000001
#define I2C_FLAG_SMBUS_OPERATION       0x00010000
#define I2C_FLAG_SMBUS_BLOCK           0x00020000
#define I2C_FLAG_SMBUS_PROCESS_CALL    0x00040000
#define I2C_FLAG_SMBUS_PEC             0x00080000

//------------------------------------------------------------------------------

typedef struct _EFI_I2C_OPERATION {
    UINT32                   Flags;
    UINT32                   LengthInBytes;
    UINT8                   *Buffer;
} EFI_I2C_OPERATION;

typedef struct _EFI_I2C_REQUEST_PACKET {
    UINTN                    OperationCount;
    EFI_I2C_OPERATION        Operation[];
} EFI_I2C_REQUEST_PACKET;

typedef struct _EFI_I2C_CONTROLLER_CAPABILITIES {
    UINT32                   StructureSizeInBytes;
    UINT32                   MaximumReceiveBytes;
    UINT32                   MaximumTransmitBytes;
    UINT32                   MaximumTotalBytes;
} EFI_I2C_CONTROLLER_CAPABILITIES;

struct _EFI_I2C_MASTER_PROTOCOL;
typedef struct _EFI_I2C_MASTER_PROTOCOL EFI_I2C_MASTER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_I2C_MASTER_PROTOCOL_SET_BUS_FREQUENCY)(IN CONST EFI_I2C_MASTER_PROTOCOL *This, IN OUT UINTN *BusClockHertz);
typedef EFI_STATUS (EFIAPI *EFI_I2C_MASTER_PROTOCOL_RESET)(IN CONST EFI_I2C_MASTER_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_I2C_MASTER_PROTOCOL_START_REQUEST)(IN CONST EFI_I2C_MASTER_PROTOCOL *This, IN UINTN SlaveAddress, IN EFI_I2C_REQUEST_PACKET *RequestPacket, IN EFI_EVENT Event OPTIONAL, OUT EFI_STATUS *I2cStatus OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_I2C_MASTER_PROTOCOL {
    EFI_I2C_MASTER_PROTOCOL_SET_BUS_FREQUENCY    SetBusFrequency;
    EFI_I2C_MASTER_PROTOCOL_RESET                Reset;
    EFI_I2C_MASTER_PROTOCOL_START_REQUEST        StartRequest;
    CONST EFI_I2C_CONTROLLER_CAPABILITIES       *I2cControllerCapabilities;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_I2C_MASTER_PROTOCOL
//------------------------------------------------------------------------------
