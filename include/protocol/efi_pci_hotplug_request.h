//------------------------------------------------------------------------------
// @file
// EFI PCI Hot Plug Request Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PCI_HOTPLUG_REQUEST_PROTOCOL
#define _H_EFI_PCI_HOTPLUG_REQUEST_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_PCI_HOTPLUG_REQUEST_PROTOCOL_GUID    { 0x19CB87AB, 0x2CB9, 0x4665, { 0x83, 0x60, 0xDD, 0xCF, 0x60, 0x54, 0xF7, 0x9D } }

//------------------------------------------------------------------------------

typedef enum _EFI_PCI_HOTPLUG_OPERATION {
    EfiPciHotPlugRequestAdd,
    EfiPciHotplugRequestRemove
} EFI_PCI_HOTPLUG_OPERATION;

struct _EFI_PCI_HOTPLUG_REQUEST_PROTOCOL;
typedef struct _EFI_PCI_HOTPLUG_REQUEST_PROTOCOL EFI_PCI_HOTPLUG_REQUEST_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_PCI_HOTPLUG_REQUEST_NOTIFY)(IN EFI_PCI_HOTPLUG_REQUEST_PROTOCOL *This, IN EFI_PCI_HOTPLUG_OPERATION Operation, IN EFI_HANDLE Controller, IN EFI_DEVICE_PATH_PROTOCOL *RemainingDevicePath OPTIONAL, IN OUT UINT8 NumberOfChildren, IN OUT EFI_HANDLE *ChildHandleBuffer);

//------------------------------------------------------------------------------

struct _EFI_PCI_HOTPLUG_REQUEST_PROTOCOL {
    EFI_PCI_HOTPLUG_REQUEST_NOTIFY     Notify;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PCI_HOTPLUG_REQUEST_PROTOCOL
//------------------------------------------------------------------------------
