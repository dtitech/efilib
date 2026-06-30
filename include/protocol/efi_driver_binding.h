//------------------------------------------------------------------------------
// @file
// EFI Driver Binding Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DRIVER_BINDING_PROTOCOL
#define _H_EFI_DRIVER_BINDING_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_DRIVER_BINDING_PROTOCOL_GUID    { 0x18A031AB, 0xB443, 0x4D1A, { 0xA5, 0xC0, 0x0C, 0x09, 0x26, 0x1E, 0x9F, 0x71 } }

//------------------------------------------------------------------------------

struct _EFI_DRIVER_BINDING_PROTOCOL;
typedef struct _EFI_DRIVER_BINDING_PROTOCOL EFI_DRIVER_BINDING_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DRIVER_BINDING_PROTOCOL_SUPPORTED)(IN EFI_DRIVER_BINDING_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_DEVICE_PATH_PROTOCOL *RemainingDevicePath OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DRIVER_BINDING_PROTOCOL_START)(IN EFI_DRIVER_BINDING_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_DEVICE_PATH_PROTOCOL *RemainingDevicePath OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DRIVER_BINDING_PROTOCOL_STOP)(IN EFI_DRIVER_BINDING_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN UINTN NumberOfChildren, IN EFI_HANDLE *ChildHandleBuffer OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_DRIVER_BINDING_PROTOCOL {
    EFI_DRIVER_BINDING_PROTOCOL_SUPPORTED        Supported;
    EFI_DRIVER_BINDING_PROTOCOL_START            Start;
    EFI_DRIVER_BINDING_PROTOCOL_STOP             Stop;
    UINT32                                       Version;
    EFI_HANDLE                                   ImageHandle;
    EFI_HANDLE                                   DriverBindingHandle;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DRIVER_BINDING_PROTOCOL
//------------------------------------------------------------------------------
