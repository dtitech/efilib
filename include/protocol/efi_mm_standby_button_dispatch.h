//------------------------------------------------------------------------------
// @file
// EFI Management Mode Standby Button Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL
#define _H_EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
#include <protocol/efi_smm_standby_button_dispatch.h>
//------------------------------------------------------------------------------

#define EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL_GUID  { 0x7300C4A1, 0x43F2, 0x4017, { 0xA5, 0x1B, 0xC8, 0x1A, 0x7F, 0x40, 0x58, 0x5B } }

//------------------------------------------------------------------------------

typedef struct _EFI_MM_STANDBY_BUTTON_REGISTER_CONTEXT {
    EFI_STANDBY_BUTTON_PHASE           Phase;
} EFI_MM_STANDBY_BUTTON_REGISTER_CONTEXT;

struct _EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL EFI_MM_STANDBY_BUTTON_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_STANDBY_BUTTON_REGISTER)(IN CONST EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN EFI_MM_STANDBY_BUTTON_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_STANDBY_BUTTON_UNREGISTER)(IN CONST EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_HANDLE *DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL {
    EFI_MM_STANDBY_BUTTON_REGISTER     Register;
    EFI_MM_STANDBY_BUTTON_UNREGISTER   UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_STANDBY_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
