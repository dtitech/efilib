//------------------------------------------------------------------------------
// @file
// EFI SCSI Pass Thru Protocol
// ADDED: EFI 1.0
// DEPRECATED: UEFI 2.0
// Replaced by EFI_EXT_SCSI_PASS_THRU_PROTOCOL
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SCSI_PASS_THRU_PROTOCOL
#define _H_EFI_SCSI_PASS_THRU_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_SCSI_PASS_THRU_PROTOCOL_GUID    { 0xA59E8FCF, 0xBDA0, 0x43BB, { 0x90, 0xB1, 0xD3, 0x73, 0x2E, 0xCA, 0xA8, 0x77 } }

#define EFI_SCSI_PASS_THRU_ATTRIBUTES_PHYSICAL   0x0001
#define EFI_SCSI_PASS_THRU_ATTRIBUTES_LOGICAL    0x0002
#define EFI_SCSI_PASS_THRU_ATTRIBUTES_NONBLOCKIO 0x0004

// HostAdapterStatus
#define EFI_SCSI_STATUS_HOST_ADAPTER_OK                    0x00
#define EFI_SCSI_STATUS_HOST_ADAPTER_TIMEOUT_COMMAND       0x09
#define EFI_SCSI_STATUS_HOST_ADAPTER_TIMEOUT               0x0B
#define EFI_SCSI_STATUS_HOST_ADAPTER_MESSAGE_REJECT        0x0D
#define EFI_SCSI_STATUS_HOST_ADAPTER_BUS_RESET             0x0E
#define EFI_SCSI_STATUS_HOST_ADAPTER_PARITY_ERROR          0x0F
#define EFI_SCSI_STATUS_HOST_ADAPTER_REQUEST_SENSE_FAILED  0x10
#define EFI_SCSI_STATUS_HOST_ADAPTER_SELECTION_TIMEOUT     0x11
#define EFI_SCSI_STATUS_HOST_ADAPTER_DATA_OVERRUN_UNDERRUN 0x12
#define EFI_SCSI_STATUS_HOST_ADAPTER_BUS_FREE              0x13
#define EFI_SCSI_STATUS_HOST_ADAPTER_PHASE_ERROR           0x14
#define EFI_SCSI_STATUS_HOST_ADAPTER_OTHER                 0x7F

// TargetStatus
#define EFI_SCSI_STATUS_TARGET_GOOD                        0x00
#define EFI_SCSI_STATUS_TARGET_CHECK_CONDITION             0x02
#define EFI_SCSI_STATUS_TARGET_CONDITION_MET               0x04
#define EFI_SCSI_STATUS_TARGET_BUSY                        0x08
#define EFI_SCSI_STATUS_TARGET_INTERMEDIATE                0x10
#define EFI_SCSI_STATUS_TARGET_INTERMEDIATE_CONDITION_MET  0x14
#define EFI_SCSI_STATUS_TARGET_RESERVATION_CONFLICT        0x18
#define EFI_SCSI_STATUS_TARGET_COMMAND_TERMINATED          0x22
#define EFI_SCSI_STATUS_TARGET_QUEUE_FULL                  0x28

//------------------------------------------------------------------------------

typedef struct _EFI_SCSI_PASS_THRU_MODE {
    CHAR16                  *ControllerName;
    CHAR16                  *ChannelName;
    UINT32                   AdapterId;
    UINT32                   Attributes;
    UINT32                   IoAlign;
} EFI_SCSI_PASS_THRU_MODE;

typedef struct {
    UINT64                   Timeout;
    VOID                    *DataBuffer;
    VOID                    *SenseData;
    VOID                    *Cdb;
    UINT32                   TransferLength;
    UINT8                    CdbLength;
    UINT8                    DataDirection;
    UINT8                    HostAdapterStatus;
    UINT8                    TargetStatus;
    UINT8                    SenseDataLength;
} EFI_SCSI_PASS_THRU_SCSI_REQUEST_PACKET;

struct _EFI_SCSI_PASS_THRU_PROTOCOL;
typedef struct _EFI_SCSI_PASS_THRU_PROTOCOL EFI_SCSI_PASS_THRU_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SCSI_PASS_THRU_PASSTHRU)(IN EFI_SCSI_PASS_THRU_PROTOCOL *This, IN UINT32 Target, IN UINT64 Lun, IN OUT EFI_SCSI_PASS_THRU_SCSI_REQUEST_PACKET *Packet, IN EFI_EVENT Event OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SCSI_PASS_THRU_GET_NEXT_DEVICE)(IN EFI_SCSI_PASS_THRU_PROTOCOL *This, IN OUT UINT32 *Target, IN OUT UINT64 *Lun);
typedef EFI_STATUS (EFIAPI *EFI_SCSI_PASS_THRU_BUILD_DEVICE_PATH)(IN EFI_SCSI_PASS_THRU_PROTOCOL *This, IN UINT32 Target, IN UINT64 Lun, IN OUT EFI_DEVICE_PATH_PROTOCOL **DevicePath);
typedef EFI_STATUS (EFIAPI *EFI_SCSI_PASS_THRU_GET_TARGET_LUN)(IN EFI_SCSI_PASS_THRU_PROTOCOL *This, IN EFI_DEVICE_PATH_PROTOCOL *DevicePath, OUT UINT32 *Target, OUT UINT64 *Lun);
typedef EFI_STATUS (EFIAPI *EFI_SCSI_PASS_THRU_RESET_CHANNEL)(IN EFI_SCSI_PASS_THRU_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_SCSI_PASS_THRU_RESET_TARGET)(IN EFI_SCSI_PASS_THRU_PROTOCOL *This, IN UINT32 Target, IN UINT64 Lun);

//------------------------------------------------------------------------------

struct _EFI_SCSI_PASS_THRU_PROTOCOL {
    EFI_SCSI_PASS_THRU_MODE                *Mode;
    EFI_SCSI_PASS_THRU_PASSTHRU             PassThru;
    EFI_SCSI_PASS_THRU_GET_NEXT_DEVICE      GetNextDevice;
    EFI_SCSI_PASS_THRU_BUILD_DEVICE_PATH    BuildDevicePath;
    EFI_SCSI_PASS_THRU_GET_TARGET_LUN       GetTargetLun;
    EFI_SCSI_PASS_THRU_RESET_CHANNEL        ResetChannel;
    EFI_SCSI_PASS_THRU_RESET_TARGET         ResetTarget;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SCSI_PASS_THRU_PROTOCOL
//------------------------------------------------------------------------------
