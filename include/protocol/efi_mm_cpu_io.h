//------------------------------------------------------------------------------
// @file
// EFI Management Mode CPU IO Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_CPU_IO_PROTOCOL
#define _H_EFI_MM_CPU_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MM_CPU_IO_PROTOCOL_GUID    { 0x3242A9D8, 0xCE70, 0x4AA0, { 0x95, 0x5D, 0x5E, 0x7B, 0x14, 0x0D, 0xE4, 0xD2 } }

//------------------------------------------------------------------------------

typedef enum _EFI_MM_IO_WIDTH {
    MM_IO_UINT8 = 0,
    MM_IO_UINT16 = 1,
    MM_IO_UINT32 = 2,
    MM_IO_UINT64 = 3
} EFI_MM_IO_WIDTH;

struct _EFI_MM_CPU_IO_PROTOCOL;
typedef struct _EFI_MM_CPU_IO_PROTOCOL EFI_MM_CPU_IO_PROTOCOL;
typedef struct _EFI_MM_CPU_IO_PROTOCOL EFI_SMM_CPU_IO2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_CPU_IO)(IN CONST EFI_MM_CPU_IO_PROTOCOL *This, IN EFI_MM_IO_WIDTH Width, IN UINT64 Address, IN UINTN Count, IN OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_MM_CPU_IO)(IN CONST EFI_MM_CPU_IO_PROTOCOL *This, IN EFI_MM_IO_WIDTH Width, IN UINT64 Address, IN UINTN Count, IN OUT VOID *Buffer);

//------------------------------------------------------------------------------

typedef struct _EFI_MM_IO_ACCESS {
    EFI_MM_CPU_IO       Read;
    EFI_MM_CPU_IO       Write;
} EFI_MM_IO_ACCESS;

struct _EFI_MM_CPU_IO_PROTOCOL {
    EFI_MM_IO_ACCESS              Mem;
    EFI_MM_IO_ACCESS              Io;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_CPU_IO_PROTOCOL
//------------------------------------------------------------------------------
