//------------------------------------------------------------------------------
// @file
// EFI PCI Hot Plug Init Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PCI_HOT_PLUG_INIT_PROTOCOL
#define _H_EFI_PCI_HOT_PLUG_INIT_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_PCI_HOT_PLUG_INIT_PROTOCOL_GUID { 0xAA0E8BC1, 0xDABC, 0x46B0, { 0xA8, 0x44, 0x37, 0xB8, 0x16, 0x9B, 0x2B, 0xEA } }

#define EFI_HPC_STATE_INITIALIZED      0x01
#define EFI_HPC_STATE_ENABLED          0x02

//------------------------------------------------------------------------------

typedef UINT16 EFI_HPC_STATE;

typedef enum _EFI_HPC_PADDING_ATTRIBUTES {
    EfiPaddingPciBus,
    EfiPaddingPciRootBridge
} EFI_HPC_PADDING_ATTRIBUTES;

typedef struct _EFI_HPC_LOCATION {
    EFI_DEVICE_PATH_PROTOCOL     *HpcDevicePath;
    EFI_DEVICE_PATH_PROTOCOL     *HpbDevicePath;
} EFI_HPC_LOCATION;

struct _EFI_PCI_HOT_PLUG_INIT_PROTOCOL;
typedef struct _EFI_PCI_HOT_PLUG_INIT_PROTOCOL EFI_PCI_HOT_PLUG_INIT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_GET_ROOT_HPC_LIST)(IN EFI_PCI_HOT_PLUG_INIT_PROTOCOL *This, OUT UINTN *HpcCount, OUT EFI_HPC_LOCATION **HpcList);
typedef EFI_STATUS (EFIAPI *EFI_INITIALIZE_ROOT_HPC)(IN EFI_PCI_HOT_PLUG_INIT_PROTOCOL *This, IN EFI_DEVICE_PATH_PROTOCOL *HpcDevicePath, IN UINT64 HpcPciAddress, IN EFI_EVENT Event OPTIONAL, OUT EFI_HPC_STATE *HpcState);
typedef EFI_STATUS (EFIAPI *EFI_GET_HOT_PLUG_PADDING)(IN EFI_PCI_HOT_PLUG_INIT_PROTOCOL *This, IN EFI_DEVICE_PATH_PROTOCOL *HpcDevicePath, IN UINT64 HpcPciAddress, OUT EFI_HPC_STATE *HpcState, OUT VOID **Padding, OUT EFI_HPC_PADDING_ATTRIBUTES *Attributes);

//------------------------------------------------------------------------------

struct _EFI_PCI_HOT_PLUG_INIT_PROTOCOL {
    EFI_GET_ROOT_HPC_LIST         GetRootHpcList;
    EFI_INITIALIZE_ROOT_HPC       InitializeRootHpc;
    EFI_GET_HOT_PLUG_PADDING      GetResourcePadding;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PCI_HOT_PLUG_INIT_PROTOCOL
//------------------------------------------------------------------------------
