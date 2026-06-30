//------------------------------------------------------------------------------
// @file
// EFI System Management Mode CPU IO Interface
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_CPU_IO_INTERFACE
#define _H_EFI_SMM_CPU_IO_INTERFACE
//------------------------------------------------------------------------------
#include <guid/efi_status_code_data.h>
//------------------------------------------------------------------------------

#define EFI_SMM_CPU_IO_INTERFACE_GUID       { 0x5F439A0B, 0x45D8, 0x4682, { 0xA4, 0xF4, 0xF0, 0x57, 0x6B, 0x51, 0x34, 0x41 } }

// For backward compatibility
#define EFI_SMM_CPU_IO_GUID EFI_SMM_CPU_IO_PROTOCOL_GUID

//------------------------------------------------------------------------------

typedef enum _EFI_SMM_IO_WIDTH {
    SMM_IO_UINT8 = 0,
    SMM_IO_UINT16 = 1,
    SMM_IO_UINT32 = 2,
    SMM_IO_UINT64 = 3
} EFI_SMM_IO_WIDTH;

struct _EFI_SMM_CPU_IO_INTERFACE;
typedef struct _EFI_SMM_CPU_IO_INTERFACE EFI_SMM_CPU_IO_INTERFACE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI * EFI_SMM_CPU_IO)(IN struct _EFI_SMM_CPU_IO_INTERFACE *This, IN EFI_SMM_IO_WIDTH Width, IN UINT64 Address, IN UINTN Count, IN OUT VOID *Buffer);

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_IO_ACCESS {
    EFI_SMM_CPU_IO Read;
    EFI_SMM_CPU_IO Write;
} EFI_SMM_IO_ACCESS;

struct _EFI_SMM_CPU_IO_INTERFACE {
    EFI_SMM_IO_ACCESS Mem;
    EFI_SMM_IO_ACCESS Io;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_CPU_IO_INTERFACE
//------------------------------------------------------------------------------
