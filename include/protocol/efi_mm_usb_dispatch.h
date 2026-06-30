//------------------------------------------------------------------------------
// @file
// EFI Management Mode USB Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_USB_DISPATCH_PROTOCOL
#define _H_EFI_MM_USB_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
#include <protocol/efi_smm_usb_dispatch.h>
//------------------------------------------------------------------------------

#define EFI_MM_USB_DISPATCH_PROTOCOL_GUID   { 0xEE9B8D90, 0xC5A6, 0x40A2, { 0xBD, 0xE2, 0x52, 0x55, 0x8D, 0x33, 0xCC, 0xA1 } }

//------------------------------------------------------------------------------

typedef EFI_USB_SMI_TYPE EFI_USB_MMI_TYPE;

typedef struct _EFI_MM_USB_REGISTER_CONTEXT {
    EFI_USB_MMI_TYPE              Type;
    EFI_DEVICE_PATH_PROTOCOL     *Device;
} EFI_MM_USB_REGISTER_CONTEXT;

struct _EFI_MM_USB_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_USB_DISPATCH_PROTOCOL EFI_MM_USB_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_USB_DISPATCH_PROTOCOL EFI_SMM_USB_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_USB_REGISTER)(IN CONST EFI_MM_USB_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN CONST EFI_MM_USB_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_USB_UNREGISTER)(IN CONST EFI_MM_USB_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_USB_DISPATCH_PROTOCOL {
    EFI_MM_USB_REGISTER           Register;
    EFI_MM_USB_UNREGISTER         UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_USB_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
