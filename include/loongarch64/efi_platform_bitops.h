//------------------------------------------------------------------------------
// @file
// Platform bit operations for LoongArch64
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_BITOPS_LOONGARCH64
#define _H_EFI_PLATFORM_BITOPS_LOONGARCH64
//------------------------------------------------------------------------------
#include <efi_platform_defs.h>
//------------------------------------------------------------------------------
#ifdef MACHINE_LOONGARCH64
//------------------------------------------------------------------------------

static inline UINTN _F_CLZ32(UINT32 Val)
  {
    #ifndef COMPILER_MSVC
    return __builtin_clz(Val);
    #else
    return _CountLeadingZeros(Val);
    #endif
  }

static inline UINTN _F_CLZ64(UINT64 Val)
  {
    #ifndef COMPILER_MSVC
    return __builtin_clzll(Val);
    #else
    return _CountLeadingZeros64(Val);
    #endif
  }

//------------------------------------------------------------------------------

static inline UINTN _F_CTZ32(UINT32 Val)
  {
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        return __builtin_ctz(Val);
        #else
        DWORD i_Idx;
        _BitScanForward(&i_Idx, Val);
        return i_Idx;
        #endif
      }

    return 32;
  }

static inline UINTN _F_CTZ64(UINT64 Val)
  {
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        return __builtin_ctzll(Val);
        #else
        DWORD i_Idx;
        _BitScanForward64(&i_Idx, Val);
        return i_Idx;
        #endif
      }

    return 64;
  }

//------------------------------------------------------------------------------

static inline UINTN _F_FLS32(UINT32 Val)
  {
    #ifndef COMPILER_MSVC
    return ((sizeof(unsigned int) * 8) - __builtin_clz(Val));
    #else
    return ((sizeof(unsigned long) * 8) - _CountLeadingZeros(Val));
    #endif
  }

static inline UINTN _F_FLS64(UINT64 Val)
  {
    #ifndef COMPILER_MSVC
    return ((sizeof(unsigned long long) * 8) - __builtin_clzll(Val));
    #else
    return ((sizeof(unsigned long long) * 8) - _CountLeadingZeros64(Val));
    #endif
  }

//------------------------------------------------------------------------------

static inline UINTN _F_FFS32(UINT32 Val)
  {
    #ifndef COMPILER_MSVC
    return __builtin_ffs(Val);
    #else
    if (Val > 0)
      {
        DWORD i_Idx;
        _BitScanForward(&i_Idx, Val);
        return (UINTN)i_Idx + 1;
      }

    return 0;
    #endif
  }

static inline UINTN _F_FFS64(UINT64 Val)
  {
    #ifndef COMPILER_MSVC
    return __builtin_ffsll(Val);
    #else
    if (Val > 0)
      {
        DWORD i_Idx;
        _BitScanForward64(&i_Idx, Val);
        return (UINTN)i_Idx + 1;
      }

    return 0;
    #endif
  }

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
#endif // _H_EFI_PLATFORM_BITOPS_LOONGARCH64
//------------------------------------------------------------------------------
