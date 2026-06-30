//------------------------------------------------------------------------------
// @file
// EFI IDE Controller Init Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IDE_CONTROLLER_INIT_PROTOCOL
#define _H_EFI_IDE_CONTROLLER_INIT_PROTOCOL
//------------------------------------------------------------------------------
#include <standards/std_atapi.h>
//------------------------------------------------------------------------------

#define EFI_IDE_CONTROLLER_INIT_PROTOCOL_GUID    { 0xA1E37052, 0x80D9, 0x4E65, { 0xA3, 0x17, 0x3E, 0x9A, 0x55, 0xC4, 0x3E, 0xC9 } }

#define EFI_ATAPI_DEVICE_IDENTIFY_DATA           0x8000

#define EFI_SATA_AUTO_SPEED                      0
#define EFI_SATA_GEN1_SPEED                      1
#define EFI_SATA_GEN2_SPEED                      2

//------------------------------------------------------------------------------

typedef enum _EFI_IDE_CONTROLLER_ENUM_PHASE {
    EfiIdeBeforeChannelEnumeration,
    EfiIdeAfterChannelEnumeration,
    EfiIdeBeforeChannelReset,
    EfiIdeAfterChannelReset,
    EfiIdeBusBeforeDevicePresenceDetection,
    EfiIdeBusAfterDevicePresenceDetection,
    EfiIdeResetMode,
    EfiIdeBusPhaseMaximum
} EFI_IDE_CONTROLLER_ENUM_PHASE;

typedef enum _EFI_ATA_EXT_TRANSFER_PROTOCOL {
    EfiAtaSataTransferProtocol
} EFI_ATA_EXT_TRANSFER_PROTOCOL;

typedef union _EFI_IDENTIFY_DATA {
    EFI_ATA_IDENTIFY_DATA              AtaData;
    EFI_ATAPI_IDENTIFY_DATA            AtapiData;
} EFI_IDENTIFY_DATA;

typedef struct _EFI_ATA_MODE {
    BOOLEAN                            Valid;
    UINT32                             Mode;
} EFI_ATA_MODE;

typedef struct {
    EFI_ATA_EXT_TRANSFER_PROTOCOL      TransferProtocol;
    UINT32                             Mode;
} EFI_ATA_EXTENDED_MODE;

typedef struct _EFI_ATA_COLLECTIVE_MODE {
    EFI_ATA_MODE                       PioMode;
    EFI_ATA_MODE                       SingleWordDmaMode;
    EFI_ATA_MODE                       MultiWordDmaMode;
    EFI_ATA_MODE                       UdmaMode;
    UINT32                             ExtModeCount;
    EFI_ATA_EXTENDED_MODE              ExtMode[];
} EFI_ATA_COLLECTIVE_MODE;

struct _EFI_IDE_CONTROLLER_INIT_PROTOCOL;
typedef struct _EFI_IDE_CONTROLLER_INIT_PROTOCOL EFI_IDE_CONTROLLER_INIT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IDE_CONTROLLER_GET_CHANNEL_INFO)(IN EFI_IDE_CONTROLLER_INIT_PROTOCOL *This, IN UINT8 Channel, OUT BOOLEAN *Enabled, OUT UINT8 *MaxDevices);
typedef EFI_STATUS (EFIAPI *EFI_IDE_CONTROLLER_NOTIFY_PHASE)(IN EFI_IDE_CONTROLLER_INIT_PROTOCOL *This, IN EFI_IDE_CONTROLLER_ENUM_PHASE Phase, IN UINT8 Channel);
typedef EFI_STATUS (EFIAPI *EFI_IDE_CONTROLLER_SUBMIT_DATA)(IN EFI_IDE_CONTROLLER_INIT_PROTOCOL *This, IN UINT8 Channel, IN UINT8 Device, IN EFI_IDENTIFY_DATA *IdentifyData);
typedef EFI_STATUS (EFIAPI *EFI_IDE_CONTROLLER_DISQUALIFY_MODE)(IN EFI_IDE_CONTROLLER_INIT_PROTOCOL *This, IN UINT8 Channel, IN UINT8 Device, IN EFI_ATA_COLLECTIVE_MODE *BadModes);
typedef EFI_STATUS (EFIAPI *EFI_IDE_CONTROLLER_CALCULATE_MODE)(IN EFI_IDE_CONTROLLER_INIT_PROTOCOL *This, IN UINT8 Channel, IN UINT8 Device, OUT EFI_ATA_COLLECTIVE_MODE **SupportedModes);
typedef EFI_STATUS (EFIAPI *EFI_IDE_CONTROLLER_SET_TIMING)(IN EFI_IDE_CONTROLLER_INIT_PROTOCOL *This, IN UINT8 Channel, IN UINT8 Device, IN EFI_ATA_COLLECTIVE_MODE *Modes);

//------------------------------------------------------------------------------

struct _EFI_IDE_CONTROLLER_INIT_PROTOCOL {
    EFI_IDE_CONTROLLER_GET_CHANNEL_INFO     GetChannelInfo;
    EFI_IDE_CONTROLLER_NOTIFY_PHASE         NotifyPhase;
    EFI_IDE_CONTROLLER_SUBMIT_DATA          SubmitData;
    EFI_IDE_CONTROLLER_DISQUALIFY_MODE      DisqualifyMode;
    EFI_IDE_CONTROLLER_CALCULATE_MODE       CalculateMode;
    EFI_IDE_CONTROLLER_SET_TIMING           SetTiming;
    BOOLEAN                                 EnumAll;
    UINT8                                   ChannelCount;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_IDE_CONTROLLER_INIT_PROTOCOL
//------------------------------------------------------------------------------
