//------------------------------------------------------------------------------
// @file
// EFI System Management Mode SX Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_SX_DISPATCH_PROTOCOL
#define _H_EFI_SMM_SX_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_SX_DISPATCH_PROTOCOL_GUID   { 0x14FC52BE, 0x01DC, 0x426C, { 0x91, 0xAE, 0xA2, 0x3C, 0x3E, 0x22, 0x0A, 0xE8 } }

//------------------------------------------------------------------------------

typedef enum _EFI_SLEEP_TYPE {
    SxS0,
    SxS1,
    SxS2,
    SxS3,
    SxS4,
    SxS5,
    EfiMaximumSleepType
} EFI_SLEEP_TYPE;

typedef enum _EFI_SLEEP_PHASE {
    SxEntry,
    SxExit,
    EfiMaximumPhase
} EFI_SLEEP_PHASE;

typedef struct _EFI_SMM_SX_DISPATCH_CONTEXT {
    EFI_SLEEP_TYPE           Type;
    EFI_SLEEP_PHASE          Phase;
} EFI_SMM_SX_DISPATCH_CONTEXT;

struct _EFI_SMM_SX_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_SX_DISPATCH_PROTOCOL EFI_SMM_SX_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_SX_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_SX_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_SX_REGISTER)(IN EFI_SMM_SX_DISPATCH_PROTOCOL *This, IN EFI_SMM_SX_DISPATCH DispatchFunction, IN EFI_SMM_SX_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_SX_UNREGISTER)(IN struct _EFI_SMM_SX_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_SMM_SX_DISPATCH_PROTOCOL {
    EFI_SMM_SX_REGISTER      Register;
    EFI_SMM_SX_UNREGISTER    UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_SX_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
