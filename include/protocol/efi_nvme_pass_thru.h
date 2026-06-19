//------------------------------------------------------------------------------
// @file
// EFI NVME Pass Thru Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_NVME_PASS_THRU_PROTOCOL
#define _H_EFI_NVME_PASS_THRU_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL_GUID  { 0x52C78312, 0x8EDC, 0x4233, { 0x98, 0xF2, 0x1A, 0x1A, 0xA5, 0xE3, 0x88, 0xA5 } }

#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_PHYSICAL      0x0001
#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_LOGICAL       0x0002
#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_NONBLOCKIO    0x0004
#define EFI_NVM_EXPRESS_PASS_THRU_ATTRIBUTES_CMD_SET_NVM   0x0008

#define EFI_NVM_NORMAL_CMD        0x00
#define EFI_NVM_FUSED_FIRST_CMD   0x01
#define EFI_NVM_FUSED_SECOND_CMD  0x02

#define EFI_NVM_CDW2_VALID        0x01
#define EFI_NVM_CDW3_VALID        0x02
#define EFI_NVM_CDW10_VALID       0x04
#define EFI_NVM_CDW11_VALID       0x08
#define EFI_NVM_CDW12_VALID       0x10
#define EFI_NVM_CDW13_VALID       0x20
#define EFI_NVM_CDW14_VALID       0x40
#define EFI_NVM_CDW15_VALID       0x80

//------------------------------------------------------------------------------

typedef struct _EFI_NVM_EXPRESS_PASS_THRU_MODE {
    UINT32                        Attributes;
    UINT32                        IoAlign;
    UINT32                        NvmeVersion;
} EFI_NVM_EXPRESS_PASS_THRU_MODE;

typedef struct _NVME_CDW0 {
    UINT32                        OpCode:8;
    UINT32                        FusedOperation:2;
    UINT32                        Reserved:22;
} NVME_CDW0;

typedef struct _EFI_NVM_EXPRESS_COMMAND {
    NVME_CDW0                     Cdw0;
    UINT8                         Flags;
    UINT32                        Nsid;
    UINT32                        Cdw2;
    UINT32                        Cdw3;
    UINT32                        Cdw10;
    UINT32                        Cdw11;
    UINT32                        Cdw12;
    UINT32                        Cdw13;
    UINT32                        Cdw14;
    UINT32                        Cdw15;
} EFI_NVM_EXPRESS_COMMAND;

typedef struct _EFI_NVM_EXPRESS_COMPLETION {
    UINT32                        DW0;
    UINT32                        DW1;
    UINT32                        DW2;
    UINT32                        DW3;
} EFI_NVM_EXPRESS_COMPLETION;

typedef struct _EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET {
    UINT64                        CommandTimeout;
    VOID                         *TransferBuffer OPTIONAL;
    UINT32                        TransferLength OPTIONAL;
    VOID                         *MetaDataBuffer OPTIONAL;
    UINT32                        MetadataLength OPTIONAL;
    UINT8                         QueueType;
    EFI_NVM_EXPRESS_COMMAND      *NvmeCmd;
    EFI_NVM_EXPRESS_COMPLETION   *NvmeCompletion;
} EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET;

//------------------------------------------------------------------------------

struct  _EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL;
typedef struct  _EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_PASSTHRU)(IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL This, IN UINT32 NamespaceId, IN OUT EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET *Packet, IN EFI_EVENT Event OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_GET_NEXT_NAMESPACE)(IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *This, IN OUT UINT32 *NamespaceId);
typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_BUILD_DEVICE_PATH)(IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *This, IN UINT32 NamespaceId, OUT EFI_DEVICE_PATH_PROTOCOL **DevicePath);
typedef EFI_STATUS (EFIAPI *EFI_NVM_EXPRESS_PASS_THRU_GET_NAMESPACE)(IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *This, IN EFI_DEVICE_PATH_PROTOCOL *DevicePath, OUT UINT32 *NamespaceId);

//------------------------------------------------------------------------------

struct _EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL {
    EFI_NVM_EXPRESS_PASS_THRU_MODE                   *Mode;
    EFI_NVM_EXPRESS_PASS_THRU_PASSTHRU                PassThru;
    EFI_NVM_EXPRESS_PASS_THRU_GET_NEXT_NAMESPACE      GetNextNamespace;
    EFI_NVM_EXPRESS_PASS_THRU_BUILD_DEVICE_PATH       BuildDevicePath;
    EFI_NVM_EXPRESS_PASS_THRU_GET_NAMESPACE           GetNamespace;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_NVME_PASS_THRU_PROTOCOL
//------------------------------------------------------------------------------
