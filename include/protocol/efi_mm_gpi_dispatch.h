//------------------------------------------------------------------------------
// @file
// EFI Management Mode General Purpose Input Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_GPI_DISPATCH_PROTOCOL
#define _H_EFI_MM_GPI_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_GPI_DISPATCH_PROTOCOL_GUID   { 0x25566B03, 0xB577, 0x4CBF, { 0x95, 0x8C, 0xED, 0x66, 0x3E, 0xA2, 0x43, 0x80 } }

//------------------------------------------------------------------------------

typedef struct _EFI_MM_GPI_REGISTER_CONTEXT {
    UINT64                        GpiNum;
} EFI_MM_GPI_REGISTER_CONTEXT;

struct _EFI_MM_GPI_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_GPI_DISPATCH_PROTOCOL EFI_MM_GPI_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_GPI_DISPATCH_PROTOCOL EFI_MM_GPI_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_GPI_REGISTER)(IN CONST EFI_MM_GPI_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN CONST EFI_MM_GPI_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_GPI_UNREGISTER)(IN CONST EFI_MM_GPI_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_GPI_DISPATCH_PROTOCOL {
    EFI_MM_GPI_REGISTER           Register;
    EFI_MM_GPI_UNREGISTER         UnRegister;
    UINTN                         NumSupportedGpis;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_GPI_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
