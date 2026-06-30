//------------------------------------------------------------------------------
// @file
// EFI Management Mode Power Button Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL
#define _H_EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
#include <protocol/efi_smm_power_button_dispatch.h>
//------------------------------------------------------------------------------

#define EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL_GUID    { 0x1B1183FA, 0x1823, 0x46A7, { 0x88, 0x72, 0x9C, 0x57, 0x87, 0x55, 0x40, 0x9D } }

//------------------------------------------------------------------------------

typedef struct _EFI_MM_POWER_BUTTON_REGISTER_CONTEXT {
    EFI_POWER_BUTTON_PHASE             Phase;
} EFI_MM_POWER_BUTTON_REGISTER_CONTEXT;

struct _EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL EFI_SMM_POWER_BUTTON_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_POWER_BUTTON_REGISTER)(IN CONST EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN EFI_MM_POWER_BUTTON_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_POWER_BUTTON_UNREGISTER)(IN CONST EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL {
    EFI_MM_POWER_BUTTON_REGISTER       Register;
    EFI_MM_POWER_BUTTON_UNREGISTER     UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_POWER_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
