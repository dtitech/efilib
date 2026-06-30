//------------------------------------------------------------------------------
// @file
// EFI PCI Platform Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PCI_PLATFORM_PROTOCOL
#define _H_EFI_PCI_PLATFORM_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_pci_host_bridge_resource_allocation.h>
//------------------------------------------------------------------------------

#define EFI_PCI_PLATFORM_PROTOCOL_GUID { 0x07D75280, 0x27D4, 0x4D69, { 0x90, 0xD0, 0x56, 0x43, 0xE2, 0x38, 0xB3, 0x41 } }

// EFI_PCI_PLATYFORM_POLICY is a bitmask with the following legal combinations
#define  EFI_RESERVE_NONE_IO_ALIAS     0x0000
#define  EFI_RESERVE_ISA_IO_ALIAS      0x0001
#define  EFI_RESERVE_ISA_IO_NO_ALIAS   0x0002
#define  EFI_RESERVE_VGA_IO_ALIAS      0x0004
#define  EFI_RESERVE_VGA_IO_NO_ALIAS   0x0008

//------------------------------------------------------------------------------

typedef UINT32 EFI_PCI_PLATFORM_POLICY;

typedef enum _EFI_PCI_EXECUTION_PHASE {
    BeforePciHostBridge = 0,
    ChipsetEntry        = 0,
    AfterPciHostBridge  = 1,
    ChipsetExit         = 1,
    MaximumExecutionPhase
} EFI_PCI_EXECUTION_PHASE;

typedef EFI_PCI_EXECUTION_PHASE EFI_PCI_CHIPSET_EXECUTION_PHASE;

struct _EFI_PCI_PLATFORM_PROTOCOL;
typedef struct _EFI_PCI_PLATFORM_PROTOCOL EFI_PCI_PLATFORM_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_PCI_PLATFORM_PHASE_NOTIFY)(IN CONST EFI_PCI_PLATFORM_PROTOCOL *This, IN EFI_HANDLE HostBridge, IN EFI_PCI_HOST_BRIDGE_RESOURCE_ALLOCATION_PHASE Phase, IN EFI_PCI_EXECUTION_PHASE ExecPhase);
typedef EFI_STATUS (EFIAPI *EFI_PCI_PLATFORM_PREPROCESS_CONTROLLER)(IN CONST EFI_PCI_PLATFORM_PROTOCOL *This, IN EFI_HANDLE HostBridge, IN EFI_HANDLE RootBridge, IN EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL_PCI_ADDRESS PciAddress, IN EFI_PCI_CONTROLLER_RESOURCE_ALLOCATION_PHASE Phase, IN EFI_PCI_EXECUTION_PHASE ExecPhase);
typedef EFI_STATUS (EFIAPI *EFI_PCI_PLATFORM_GET_PLATFORM_POLICY)(IN CONST EFI_PCI_PLATFORM_PROTOCOL *This, OUT EFI_PCI_PLATFORM_POLICY *PciPolicy);
typedef EFI_STATUS (EFIAPI *EFI_PCI_PLATFORM_GET_PCI_ROM)(IN CONST EFI_PCI_PLATFORM_PROTOCOL *This, IN EFI_HANDLE PciHandle, OUT VOID **RomImage, OUT UINTN *RomSize);

//------------------------------------------------------------------------------

struct _EFI_PCI_PLATFORM_PROTOCOL {
    EFI_PCI_PLATFORM_PHASE_NOTIFY           PlatformNotify;
    EFI_PCI_PLATFORM_PREPROCESS_CONTROLLER  PlatformPrepController;
    EFI_PCI_PLATFORM_GET_PLATFORM_POLICY    GetPlatformPolicy;
    EFI_PCI_PLATFORM_GET_PCI_ROM            GetPciRom;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PCI_PLATFORM_PROTOCOL
//------------------------------------------------------------------------------
