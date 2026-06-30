//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Periodic Timer Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_PERIODIC_TIMER_PROTOCOL
#define _H_EFI_SMM_PERIODIC_TIMER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL_GUID { 0x9CCA03FC, 0x4C9E, 0x4A19, { 0x9B, 0x06, 0xED, 0x7B, 0x47, 0x9B, 0xDE, 0x55 } }

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_PERIODIC_TIMER_DISPATCH_CONTEXT {
    UINT64                   Period;
    UINT64                   SmiTickInterval;
    UINT64                   ElapsedTime;
} EFI_SMM_PERIODIC_TIMER_DISPATCH_CONTEXT;

struct _EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_PERIODIC_TIMER_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_PERIODIC_TIMER_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_PERIODIC_TIMER_REGISTER)(IN EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL *This, IN EFI_SMM_PERIODIC_TIMER_DISPATCH DispatchFunction, IN EFI_SMM_PERIODIC_TIMER_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_PERIODIC_TIMER_UNREGISTER)(IN EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_PERIODIC_TIMER_INTERVAL)(IN EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL *This, IN OUT UINT64 **SmiTickInterval);

//------------------------------------------------------------------------------

struct _EFI_SMM_PERIODIC_TIMER_DISPATCH_PROTOCOL {
    EFI_SMM_PERIODIC_TIMER_REGISTER         Register;
    EFI_SMM_PERIODIC_TIMER_UNREGISTER       UnRegister;
    EFI_SMM_PERIODIC_TIMER_INTERVAL         GetNextShorterInterval;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_PERIODIC_TIMER_PROTOCOL
//------------------------------------------------------------------------------
