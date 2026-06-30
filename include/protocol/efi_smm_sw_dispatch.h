//------------------------------------------------------------------------------
// @file
// EFI System Management Mode SW Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_SW_DISPATCH_PROTOCOL
#define _H_EFI_SMM_SW_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_SW_DISPATCH_PROTOCOL_GUID   { 0xE541B773, 0xDD11, 0x420C, { 0xB0, 0x26, 0xDF, 0x99, 0x36, 0x53, 0xF8, 0xBF } }

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_SW_DISPATCH_CONTEXT {
    UINTN                    SwSmiInputValue;
} EFI_SMM_SW_DISPATCH_CONTEXT;

struct _EFI_SMM_SW_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_SW_DISPATCH_PROTOCOL EFI_SMM_SW_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_SW_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_SW_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_SW_REGISTER)(IN EFI_SMM_SW_DISPATCH_PROTOCOL *This, IN EFI_SMM_SW_DISPATCH DispatchFunction, IN EFI_SMM_SW_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_SW_UNREGISTER)(IN EFI_SMM_SW_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_SMM_SW_DISPATCH_PROTOCOL {
    EFI_SMM_SW_REGISTER      Register;
    EFI_SMM_SW_UNREGISTER    UnRegister;
    UINTN                    MaximumSwiValue;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_SW_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
