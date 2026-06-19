//------------------------------------------------------------------------------
// @file
// EFI PeImage definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PEIMAGE
#define _H_EFI_PEIMAGE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// PE32+ Subsystem type for EFI images
#define EFI_IMAGE_SUBSYSTEM_EFI_APPLICATION           10
#define EFI_IMAGE_SUBSYSTEM_EFI_BOOT_SERVICE_DRIVER   11
#define EFI_IMAGE_SUBSYSTEM_EFI_RUNTIME_DRIVER        12

// PE32+ Machine type for EFI images
#define IMAGE_FILE_MACHINE_I386             0x014C
#define IMAGE_FILE_MACHINE_IA64             0x0200
#define IMAGE_FILE_MACHINE_EBC              0x0EBC
#define IMAGE_FILE_MACHINE_X64              0x8664
#define IMAGE_FILE_MACHINE_ARMTHUMB_MIXED   0x01C2
#define IMAGE_FILE_MACHINE_AARCH64          0xAA64
#define IMAGE_FILE_MACHINE_RISCV32          0x5032
#define IMAGE_FILE_MACHINE_RISCV64          0x5064
#define IMAGE_FILE_MACHINE_RISCV128         0x5128
#define IMAGE_FILE_MACHINE_LOONGARCH32      0x6232
#define IMAGE_FILE_MACHINE_LOONGARCH64      0x6264

//------------------------------------------------------------------------------
#endif // _H_EFI_PEIMAGE
//------------------------------------------------------------------------------
