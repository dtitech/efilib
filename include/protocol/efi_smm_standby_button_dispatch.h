//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Standby Button Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL
#define _H_EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL_GUID { 0x78965B98, 0xB0BF, 0x449E, { 0x8B, 0x22, 0xD2, 0x91, 0x4E, 0x49, 0x8A, 0x98 } }

//------------------------------------------------------------------------------

typedef enum _EFI_STANDBY_BUTTON_PHASE {
    EfiStandbyButtonEntry,
    EfiStandbyButtonExit,
    EfiStandbyButtonMax
} EFI_STANDBY_BUTTON_PHASE;

typedef struct _EFI_SMM_STANDBY_BUTTON_DISPATCH_CONTEXT {
    EFI_STANDBY_BUTTON_PHASE      Phase;
} EFI_SMM_STANDBY_BUTTON_DISPATCH_CONTEXT;

struct _EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_STANDBY_BUTTON_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_STANDBY_BUTTON_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_STANDBY_BUTTON_REGISTER)(IN EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_SMM_STANDBY_BUTTON_DISPATCH DispatchFunction, IN EFI_SMM_STANDBY_BUTTON_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_STANDBY_BUTTON_UNREGISTER)(IN EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL *This, IN EFI_HANDLE *DispatchHandle);

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL {
    EFI_SMM_STANDBY_BUTTON_REGISTER    Register;
    EFI_SMM_STANDBY_BUTTON_UNREGISTER  UnRegister;
} EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_STANDBY_BUTTON_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
