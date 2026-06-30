//------------------------------------------------------------------------------
// @file
// EFI Management Mode SW Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_SW_DISPATCH_PROTOCOL
#define _H_EFI_MM_SW_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_SW_DISPATCH_PROTOCOL_GUID    { 0x18A3C6DC, 0x5EEA, 0x48C8, { 0xA1, 0xC1, 0xB5, 0x33, 0x89, 0xF9, 0x89, 0x99 } }

//------------------------------------------------------------------------------

typedef struct _EFI_MM_SW_CONTEXT {
    UINTN                         SwMmiCpuIndex;
    UINT8                         CommandPort;
    UINT8                         DataPort;
} EFI_MM_SW_CONTEXT;

typedef struct _EFI_MM_SW_REGISTER_CONTEXT {
    UINTN                         SwMmiInputValue;
} EFI_MM_SW_REGISTER_CONTEXT;

struct _EFI_MM_SW_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_SW_DISPATCH_PROTOCOL EFI_MM_SW_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_SW_DISPATCH_PROTOCOL EFI_SMM_SW_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_SW_REGISTER)(IN CONST EFI_MM_SW_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN EFI_MM_SW_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_SW_UNREGISTER)(IN CONST EFI_MM_SW_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_SW_DISPATCH_PROTOCOL {
    EFI_MM_SW_REGISTER            Register;
    EFI_MM_SW_UNREGISTER          UnRegister;
    UINTN                         MaximumSwiValue;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_SW_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
