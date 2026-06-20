//------------------------------------------------------------------------------
// @file
// EFI Managament Mode SX Dispatch Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_SX_DISPATCH_PROTOCOL
#define _H_EFI_MM_SX_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_SX_DISPATCH_PROTOCOL_GUID    { 0x456D2859, 0xA84B, 0x4E47, { 0xA2, 0xEE, 0x32, 0x76, 0xD8, 0x86, 0x99, 0x7D } }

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

typedef struct _EFI_MM_SX_REGISTER_CONTEXT {
    EFI_SLEEP_TYPE                Type;
    EFI_SLEEP_PHASE               Phase;
} EFI_MM_SX_REGISTER_CONTEXT;

struct _EFI_MM_SX_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_SX_DISPATCH_PROTOCOL EFI_MM_SX_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_SX_REGISTER)(IN CONST EFI_MM_SX_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN CONST EFI_MM_SX_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_SX_UNREGISTER)(IN CONST EFI_MM_SX_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_SX_DISPATCH_PROTOCOL {
    EFI_MM_SX_REGISTER            Register;
    EFI_MM_SX_UNREGISTER          UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_SX_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
