//------------------------------------------------------------------------------
// @file
// EFI Debug Support Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEBUG_SUPPORT_PROTOCOL
#define _H_EFI_DEBUG_SUPPORT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_peimage.h>
#include <protocol/efi_cpu_arch.h>
//------------------------------------------------------------------------------

#define EFI_DEBUG_SUPPORT_PROTOCOL_GUID { 0x2755590C, 0x6F3C, 0x42FA, { 0x9E, 0xA4, 0xA3, 0xBA, 0x54, 0x3C, 0xDA, 0x25 } }

//------------------------------------------------------------------------------

// Machine type definition
typedef enum _EFI_INSTRUCTION_SET_ARCHITECTURE {
    IsaIa32        = IMAGE_FILE_MACHINE_I386,              // 0x014C
    IsaX64         = IMAGE_FILE_MACHINE_X64,               // 0x8664
    IsaIpf         = IMAGE_FILE_MACHINE_IA64,              // 0x0200
    IsaEbc         = IMAGE_FILE_MACHINE_EBC,               // 0x0EBC
    IsaArm         = IMAGE_FILE_MACHINE_ARMTHUMB_MIXED,    // 0x01C2
    IsaAArch64     = IMAGE_FILE_MACHINE_AARCH64,           // 0xAA64
    IsaRISCV32     = IMAGE_FILE_MACHINE_RISCV32,           // 0x5032
    IsaRISCV64     = IMAGE_FILE_MACHINE_RISCV64,           // 0x5064
    IsaRISCV128    = IMAGE_FILE_MACHINE_RISCV128,          // 0x5128
    IsaLoongArch32 = IMAGE_FILE_MACHINE_LOONGARCH32,       // 0x6232
    IsaLoongArch64 = IMAGE_FILE_MACHINE_LOONGARCH64        // 0x6264
} EFI_INSTRUCTION_SET_ARCHITECTURE;

struct _EFI_DEBUG_SUPPORT_PROTOCOL;
typedef struct _EFI_DEBUG_SUPPORT_PROTOCOL EFI_DEBUG_SUPPORT_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (*EFI_PERIODIC_CALLBACK)(IN OUT EFI_SYSTEM_CONTEXT SystemContext);
typedef VOID (*EFI_EXCEPTION_CALLBACK)(IN EFI_EXCEPTION_TYPE ExceptionType, IN OUT EFI_SYSTEM_CONTEXT SystemContext);

typedef EFI_STATUS (EFIAPI *EFI_GET_MAXIMUM_PROCESSOR_INDEX)(IN EFI_DEBUG_SUPPORT_PROTOCOL *This, OUT UINTN *MaxProcessorIndex);
typedef EFI_STATUS (EFIAPI *EFI_REGISTER_PERIODIC_CALLBACK)(IN EFI_DEBUG_SUPPORT_PROTOCOL *This, IN UINTN ProcessorIndex, IN EFI_PERIODIC_CALLBACK PeriodicCallback);
typedef EFI_STATUS (EFIAPI *EFI_REGISTER_EXCEPTION_CALLBACK)(IN EFI_DEBUG_SUPPORT_PROTOCOL *This, IN UINTN ProcessorIndex, IN EFI_EXCEPTION_CALLBACK ExceptionCallback, IN EFI_EXCEPTION_TYPE ExceptionType);
typedef EFI_STATUS (EFIAPI *EFI_INVALIDATE_INSTRUCTION_CACHE)(IN EFI_DEBUG_SUPPORT_PROTOCOL *This, IN UINTN ProcessorIndex, IN VOID *Start, IN UINT64 Length);

//------------------------------------------------------------------------------

struct _EFI_DEBUG_SUPPORT_PROTOCOL {
    EFI_INSTRUCTION_SET_ARCHITECTURE        Isa;
    EFI_GET_MAXIMUM_PROCESSOR_INDEX         GetMaximumProcessorIndex;
    EFI_REGISTER_PERIODIC_CALLBACK          RegisterPeriodicCallback;
    EFI_REGISTER_EXCEPTION_CALLBACK         RegisterExceptionCallback;
    EFI_INVALIDATE_INSTRUCTION_CACHE        InvalidateInstructionCache;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DEBUG_SUPPORT_PROTOCOL
//------------------------------------------------------------------------------
