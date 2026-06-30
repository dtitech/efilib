//------------------------------------------------------------------------------
// @file
// EFI Management Mode IO Trap Dispatch Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_IO_TRAP_DISPATCH_PROTOCOL
#define _H_EFI_MM_IO_TRAP_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_IO_TRAP_DISPATCH_PROTOCOL_GUID    { 0x58DC368D, 0x7BFA, 0x4E77, { 0xAB, 0xBC, 0x0E, 0x29, 0x41, 0x8D, 0xF9, 0x30 } }

//------------------------------------------------------------------------------

typedef enum _EFI_MM_IO_TRAP_DISPATCH_TYPE {
    WriteTrap,
    ReadTrap,
    ReadWriteTrap,
    IoTrapTypeMaximum
} EFI_MM_IO_TRAP_DISPATCH_TYPE;

typedef struct _EFI_MM_IO_TRAP_REGISTER_CONTEXT {
    UINT16                             Address;
    UINT16                             Length;
    EFI_MM_IO_TRAP_DISPATCH_TYPE       Type;
} EFI_MM_IO_TRAP_REGISTER_CONTEXT;

typedef struct _EFI_MM_IO_TRAP_CONTEXT {
    UINT32                             WriteData;
} EFI_MM_IO_TRAP_CONTEXT;

struct _EFI_MM_IO_TRAP_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_IO_TRAP_DISPATCH_PROTOCOL EFI_MM_IO_TRAP_DISPATCH_PROTOCOL;
typedef struct _EFI_MM_IO_TRAP_DISPATCH_PROTOCOL EFI_SMM_IO_TRAP_DISPATCH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_IO_TRAP_DISPATCH_REGISTER)(IN CONST EFI_MM_IO_TRAP_DISPATCH_PROTOCOL *This, IN EFI_MM_HANDLER_ENTRY_POINT DispatchFunction, IN OUT EFI_MM_IO_TRAP_REGISTER_CONTEXT *RegisterContext, OUT EFI_HANDLE *DispatchHandle);
typedef EFI_STATUS (EFIAPI *EFI_MM_IO_TRAP_DISPATCH_UNREGISTER)(IN CONST EFI_MM_IO_TRAP_DISPATCH_PROTOCOL *This, IN EFI_HANDLE DispatchHandle);

//------------------------------------------------------------------------------

struct _EFI_MM_IO_TRAP_DISPATCH_PROTOCOL {
    EFI_MM_IO_TRAP_DISPATCH_REGISTER   Register;
    EFI_MM_IO_TRAP_DISPATCH_UNREGISTER UnRegister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_IO_TRAP_DISPATCH_PROTOCOL
//------------------------------------------------------------------------------
