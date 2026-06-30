//------------------------------------------------------------------------------
// @file
// EFI System Management Mode GPI Dispatch Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_GPI_DISPATCH_PROTOCOL
#define _H_EFI_SMM_GPI_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_GPI_DISPATCH_PROTOCOL_GUID  { 0xE0744B81, 0x9513, 0x49CD, { 0x8C, 0xEA, 0xE9, 0x24, 0x5E, 0x70, 0x39, 0xDA } }

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_GPI_DISPATCH_CONTEXT {
    UINTN                         GpiNum;
} EFI_SMM_GPI_DISPATCH_CONTEXT;

struct _EFI_SMM_GPI_DISPATCH_PROTOCOL;
typedef struct _EFI_SMM_GPI_DISPATCH_PROTOCOL EFI_SMM_GPI_DISPATCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_SMM_GPI_DISPATCH)(IN EFI_HANDLE DispatchHandle, IN EFI_SMM_GPI_DISPATCH_CONTEXT *DispatchContext);

typedef EFI_STATUS (EFIAPI *EFI_SMM_GPI_REGISTER)(IN EFI_SMM_GPI_DISPATCH_PROTOCOL *This, IN EFI_SMM_GPI_DISPATCH DispatchFunction, IN EFI_SMM_GPI_DISPATCH_CONTEXT *DispatchContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_GPI_UNREGISTER)(IN EFI_SMM_GPI_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_SMM_GPI_DISPATCH_PROTOCOL {
    EFI_SMM_GPI_REGISTER          Register;
    EFI_SMM_GPI_UNREGISTER        UnRegister;
    UINTN                         NumSupportedGpis;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_GPI_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
