//------------------------------------------------------------------------------
// @file
// EFI Management Mode Periodic Timer Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL
#define _H_EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL_GUID  { 0x4CEC368E, 0x8E8E, 0x4D71, { 0x8B, 0xE1, 0x95, 0x8C, 0x45, 0xFC, 0x8A, 0x53 } }

//------------------------------------------------------------------------------

typedef struct _EFI_MM_PERIODIC_TIMER_REGISTER_CONTEXT {
    UINT64              Period;
    UINT64              MmiTickInterval;
} EFI_MM_PERIODIC_TIMER_REGISTER_CONTEXT;

typedef struct _EFI_MM_PERIODIC_TIMER_CONTEXT {
    UINT64              ElapsedTime;
} EFI_MM_PERIODIC_TIMER_CONTEXT;

struct _EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL EFI_SMM_PERIODIC_TIMER_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_PERIODIC_TIMER_REGISTER)(IN CONST EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN CONST EFI_MM_PERIODIC_TIMER_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_PERIODIC_TIMER_UNREGISTER)(IN CONST EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_PERIODIC_TIMER_INTERVAL)(IN CONST EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL *This, IN OUT UINT64 **MmiTickInterval);

//------------------------------------------------------------------------------

struct _EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL {
    EFI_MM_PERIODIC_TIMER_REGISTER          Register;
    EFI_MM_PERIODIC_TIMER_UNREGISTER        UnRegister;
    EFI_MM_PERIODIC_TIMER_INTERVAL          GetNextShorterInterval;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_PERIODIC_TIMER_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
