//------------------------------------------------------------------------------
// @file
// EFI Platform bit operations definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_BITOPS
#define _H_EFI_PLATFORM_BITOPS
//------------------------------------------------------------------------------
#include <arm32/efi_platform_bitops.h>
#include <arm64/efi_platform_bitops.h>
#include <x86_32/efi_platform_bitops.h>
#include <x86_64/efi_platform_bitops.h>
#include <riscv64/efi_platform_bitops.h>
#include <loongarch64/efi_platform_bitops.h>
//------------------------------------------------------------------------------

#ifdef MACHINE64
#define _F_CLZN(Val)         _F_CLZ64(Val) // Count Leading Zeros
#define _F_CTZN(Val)         _F_CTZ64(Val) // Count Trailing Zeros
#define _F_FLSN(Val)         _F_FLS64(Val) // Find the Last Bit Set
#define _F_FFSN(Val)         _F_FFS64(Val) // Find the First Bit Set
#else
#define _F_CLZN(Val)         _F_CLZ32(Val) // Count Leading Zeros
#define _F_CTZN(Val)         _F_CTZ32(Val) // Count Trailing Zeros
#define _F_FLSN(Val)         _F_FLS32(Val) // Find the Last Bit Set
#define _F_FFSN(Val)         _F_FFS32(Val) // Find the First Bit Set
#endif

//------------------------------------------------------------------------------
#endif // _H_EFI_PLATFORM_BITOPS
//------------------------------------------------------------------------------
