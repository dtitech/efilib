//------------------------------------------------------------------------------
// @file
// Platform bit operations for x64 (AMD64)
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_BITOPS_X86_64
#define _H_EFI_PLATFORM_BITOPS_X86_64
//------------------------------------------------------------------------------
#include <efi_platform_defs.h>
//------------------------------------------------------------------------------
#ifdef MACHINE_X86_64
//------------------------------------------------------------------------------

static inline UINTN _F_CLZ32(UINT32 Val)
  {
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        return __builtin_clz(Val);
        #else
        DWORD i_Idx;
        _BitScanReverse(&i_Idx, Val);
        return 31 - i_Idx;
        #endif
      }

    return 32;
  }

static inline UINTN _F_CLZ64(UINT64 Val)
  {
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        return __builtin_clzll(Val);
        #else
        DWORD i_Idx;
        _BitScanReverse64(&i_Idx, Val);
        return 63 - i_Idx;
        #endif
      }

    return 64;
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
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        UINT32          i_Out;

        __asm__ ("bsr\t%[val], %[out]" : [out] "=r" (i_Out) : [val] "r" (Val));

        return i_Out + 1;
        #else
        DWORD i_Idx;
        _BitScanReverse(&i_Idx, Val);
        return (UINTN)i_Idx + 1;
        #endif
      }

    return 0;
  }

static inline UINTN _F_FLS64(UINT64 Val)
  {
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        UINT64          i_Out;

        __asm__ ("bsr\t%[val], %[out]" : [out] "=r" (i_Out) : [val] "r" (Val));

        return i_Out + 1;
        #else
        DWORD i_Idx;
        _BitScanReverse64(&i_Idx, Val);
        return (UINTN)i_Idx + 1;
        #endif
      }

    return 0;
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
#endif // _H_EFI_PLATFORM_BITOPS_X86_64
//------------------------------------------------------------------------------
