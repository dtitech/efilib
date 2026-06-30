//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Power Button Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL
#define _H_EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL_GUID   { 0xB709EFA0, 0x47A6, 0x4B41, { 0xB9, 0x31, 0x12, 0xEC, 0xE7, 0xA8, 0xEE, 0x56 } }

//------------------------------------------------------------------------------

typedef enum _EFI_POWER_BUTTON_PHASE {
    EfiPowerButtonEntry,
    EfiPowerButtonExit,
    EfiPowerButtonMax
} EFI_POWER_BUTTON_PHASE;

typedef struct _EFI_SMM_POWER_BUTTON_DISPATCH_CONTEXT {
    EFI_POWER_BUTTON_PHASE        Phase;
} EFI_SMM_POWER_BUTTON_DISPATCH_CONTEXT;

struct _EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_POWER_BUTTON_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_POWER_BUTTON_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_POWER_BUTTON_REGISTER)(IN EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_SMM_POWER_BUTTON_DISPATCH DispatchFunction, IN EFI_SMM_POWER_BUTTON_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_POWER_BUTTON_UNREGISTER)(IN EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL {
    EFI_SMM_POWER_BUTTON_REGISTER      Register;
    EFI_SMM_POWER_BUTTON_UNREGISTER    UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
