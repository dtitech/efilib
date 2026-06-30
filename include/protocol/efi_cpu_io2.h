//------------------------------------------------------------------------------
// @file
// EFI CPU IO 2 Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CPU_IO_PROTOCOL
#define _H_EFI_CPU_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_CPU_IO2_PROTOCOL_GUID      { 0xAD61F191, 0xAE5F, 0x4C0E, { 0xB9, 0xFA, 0xE8, 0x69, 0xD2, 0x88, 0xC6, 0x4F } }

//------------------------------------------------------------------------------

typedef enum _EFI_CPU_IO_PROTOCOL_WIDTH {
    EfiCpuIoWidthUint8,
    EfiCpuIoWidthUint16,
    EfiCpuIoWidthUint32,
    EfiCpuIoWidthUint64,
    EfiCpuIoWidthFifoUint8,
    EfiCpuIoWidthFifoUint16,
    EfiCpuIoWidthFifoUint32,
    EfiCpuIoWidthFifoUint64,
    EfiCpuIoWidthFillUint8,
    EfiCpuIoWidthFillUint16,
    EfiCpuIoWidthFillUint32,
    EfiCpuIoWidthFillUint64,
    EfiCpuIoWidthMaximum
} EFI_CPU_IO_PROTOCOL_WIDTH;

struct _EFI_CPU_IO2_PROTOCOL;
typedef struct _EFI_CPU_IO2_PROTOCOL EFI_CPU_IO2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_CPU_IO_PROTOCOL_IO_MEM)(IN EFI_CPU_IO2_PROTOCOL *This, IN EFI_CPU_IO_PROTOCOL_WIDTH Width, IN UINT64 Address, IN UINTN Count, IN OUT VOID *Buffer);

//------------------------------------------------------------------------------

typedef struct _EFI_CPU_IO_PROTOCOL_ACCESS {
    EFI_CPU_IO_PROTOCOL_IO_MEM         Read;
    EFI_CPU_IO_PROTOCOL_IO_MEM         Write;
} EFI_CPU_IO_PROTOCOL_ACCESS;

struct _EFI_CPU_IO2_PROTOCOL {
    EFI_CPU_IO_PROTOCOL_ACCESS         Mem;
    EFI_CPU_IO_PROTOCOL_ACCESS         Io;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_CPU_IO_PROTOCOL
//------------------------------------------------------------------------------
