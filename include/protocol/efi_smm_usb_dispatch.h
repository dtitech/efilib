//------------------------------------------------------------------------------
// @file
// EFI System Management Mode USB Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_USB_DISPATCH_PROTOCOL
#define _H_EFI_SMM_USB_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_SMM_USB_DISPATCH_PROTOCOL_GUID  { 0xA05B6FFD, 0x87AF, 0x4E42, { 0x95, 0xC9, 0x62, 0x28, 0xB6, 0x3C, 0xF3, 0xF3 } }

//------------------------------------------------------------------------------

typedef enum _EFI_USB_SMI_TYPE {
    UsbLegacy,
    UsbWake
} EFI_USB_SMI_TYPE;

typedef struct _EFI_SMM_USB_DISPATCH_CONTEXT {
    EFI_USB_SMI_TYPE              Type;
    EFI_DEVICE_PATH_PROTOCOL     *Device;
} EFI_SMM_USB_DISPATCH_CONTEXT;

struct _EFI_SMM_USB_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_USB_DISPATCH_PROTOCOL EFI_SMM_USB_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_USB_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_USB_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_USB_REGISTER)(IN EFI_SMM_USB_DISPATCH_PROTOCOL *This, IN EFI_SMM_USB_DISPATCH DispatchFunction, IN EFI_SMM_USB_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_USB_UNREGISTER)(IN EFI_SMM_USB_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_SMM_USB_DISPATCH_PROTOCOL {
    EFI_SMM_USB_REGISTER          Register;
    EFI_SMM_USB_UNREGISTER        UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_USB_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
