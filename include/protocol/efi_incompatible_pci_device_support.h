//------------------------------------------------------------------------------
// @file
// EFI Incompatible PCI Device Support Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL
#define _H_EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL_GUID { 0xEB23F55A, 0x7863, 0x4AC2, { 0x8D, 0x3D, 0x95, 0x65, 0x35, 0xDE, 0x3, 0x75 } }

//------------------------------------------------------------------------------

struct _EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL;
typedef struct _EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_CHECK_DEVICE)(IN EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL *This, IN UINTN VendorId, IN UINTN DeviceId, IN UINTN RevisionId, IN UINTN SubsystemVendorId, IN UINTN SubsystemDeviceId, OUT VOID **Configuration);

//------------------------------------------------------------------------------

struct _EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL {
    EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_CHECK_DEVICE  CheckDevice;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_INCOMPATIBLE_PCI_DEVICE_SUPPORT_PROTOCOL
//------------------------------------------------------------------------------
