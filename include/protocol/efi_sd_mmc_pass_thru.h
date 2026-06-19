//------------------------------------------------------------------------------
// @file
// EFI SD MMC Pass Thru Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SD_MMC_PASS_THRU_PROTOCOL
#define _H_EFI_SD_MMC_PASS_THRU_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_SD_MMC_PASS_THRU_PROTOCOL_GUID  { 0x716EF0D9, 0xFF83, 0x4F69, { 0x81, 0xE9, 0x51, 0x8B, 0xD3, 0x9A, 0x8E, 0x70 } }

//------------------------------------------------------------------------------

typedef struct _EFI_SD_MMC_COMMAND_BLOCK {
    UINT16                        CommandIndex;
    UINT32                        CommandArgument;
    UINT32                        CommandType;        // One of the EFI_SD_MMC_COMMAND_TYPE values
    UINT32                        ResponseType;       // One of the EFI_SD_MMC_RESPONSE_TYPE values
} EFI_SD_MMC_COMMAND_BLOCK;

typedef struct _EFI_SD_MMC_STATUS_BLOCK {
    UINT32                        Resp0;
    UINT32                        Resp1;
    UINT32                        Resp2;
    UINT32                        Resp3;
} EFI_SD_MMC_STATUS_BLOCK;

typedef enum _EFI_SD_MMC_COMMAND_TYPE {
    SdMmcCommandTypeBc,           // Broadcast commands, no response
    SdMmcCommandTypeBcr,          // Broadcast commands with response
    SdMmcCommandTypeAc,           // Addressed(point-to-point) commands
    SdMmcCommandTypeAdtc          // Addressed(point-to-point) data transfer commands
} EFI_SD_MMC_COMMAND_TYPE;

typedef enum _EFI_SD_MMC_RESPONSE_TYPE {
    SdMmcResponseTypeR1,
    SdMmcResponseTypeR1b,
    SdMmcResponseTypeR2,
    SdMmcResponseTypeR3,
    SdMmcResponseTypeR4,
    SdMmcResponseTypeR5,
    SdMmcResponseTypeR5b,
    SdMmcResponseTypeR6,
    SdMmcResponseTypeR7
} EFI_SD_MMC_RESPONSE_TYPE;

typedef struct _EFI_SD_MMC_PASS_THRU_COMMAND_PACKET {
    EFI_SD_MMC_COMMAND_BLOCK     *SdMmcCmdBlk;
    EFI_SD_MMC_STATUS_BLOCK      *SdMmcStatusBlk;
    UINT64                        Timeout;
    VOID                         *InDataBuffer;
    VOID                         *OutDataBuffer;
    UINT32                        InTransferLength;
    UINT32                        OutTransferLength;
    EFI_STATUS                    TransactionStatus;
} EFI_SD_MMC_PASS_THRU_COMMAND_PACKET;

//------------------------------------------------------------------------------

struct _EFI_SD_MMC_PASS_THRU_PROTOCOL;
typedef struct _EFI_SD_MMC_PASS_THRU_PROTOCOL EFI_SD_MMC_PASS_THRU_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_PASSTHRU)(IN EFI_SD_MMC_PASS_THRU_PROTOCOL *This, IN UINT8 Slot, IN OUT EFI_SD_MMC_PASS_THRU_COMMAND_PACKET *Packet, IN EFI_EVENT Event OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_GET_NEXT_SLOT)(IN EFI_SD_MMC_PASS_THRU_PROTOCOL *This, IN OUT UINT8 *Slot);
typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_BUILD_DEVICE_PATH)(IN EFI_SD_MMC_PASS_THRU_PROTOCOL *This, IN UINT8 Slot, OUT EFI_DEVICE_PATH_PROTOCOL **DevicePath);
typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_GET_SLOT_NUMBER)(IN EFI_SD_MMC_PASS_THRU_PROTOCOL *This, IN EFI_DEVICE_PATH_PROTOCOL *DevicePath, OUT UINT8 *Slot);
typedef EFI_STATUS (EFIAPI *EFI_SD_MMC_PASS_THRU_RESET_DEVICE)(IN EFI_SD_MMC_PASS_THRU_PROTOCOL *This, IN UINT8 Slot);

//------------------------------------------------------------------------------

typedef struct _EFI_SD_MMC_PASS_THRU_PROTOCOL {
    UINTN                                        IoAlign;
    EFI_SD_MMC_PASS_THRU_PASSTHRU                PassThru;
    EFI_SD_MMC_PASS_THRU_GET_NEXT_SLOT           GetNextSlot;
    EFI_SD_MMC_PASS_THRU_BUILD_DEVICE_PATH       BuildDevicePath;
    EFI_SD_MMC_PASS_THRU_GET_SLOT_NUMBER         GetSlotNumber;
    EFI_SD_MMC_PASS_THRU_RESET_DEVICE            ResetDevice;
} EFI_SD_MMC_PASS_THRU_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_SD_MMC_PASS_THRU_PROTOCOL
//------------------------------------------------------------------------------
