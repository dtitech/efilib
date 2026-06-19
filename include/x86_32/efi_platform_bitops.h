//------------------------------------------------------------------------------
// @file
// Platform bit operations for x86 (IA-32)
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_BITOPS_X86_32
#define _H_EFI_PLATFORM_BITOPS_X86_32
//------------------------------------------------------------------------------
#include <efi_platform_defs.h>
//------------------------------------------------------------------------------
#ifdef MACHINE_X86_32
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
    #ifndef COMPILER_MSVC
    if (Val > 0)
      {
        return __builtin_clzll(Val);
      }

    return 64;
    #else
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);

    if (i_Hi > 0)
      {
        DWORD i_Idx;
        _BitScanReverse(&i_Idx, i_Hi);
        return 31 - (UINTN)i_Idx;
      }
    else if (i_Lo > 0)
      {
        DWORD i_Idx;
        _BitScanReverse(&i_Idx, i_Lo);
        return 63 - (UINTN)i_Idx;
      }

    return 64;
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
    #ifndef COMPILER_MSVC
    if (Val > 0)
      {
        return __builtin_ctzll(Val);
      }

    return 64;
    #else
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);

    if (i_Lo > 0)
      {
        DWORD i_Idx;
        _BitScanForward(&i_Idx, i_Lo);
        return (UINTN)i_Idx;
      }
    else if (i_Hi > 0)
      {
        DWORD i_Idx;
        _BitScanForward(&i_Idx, i_Hi);
        return (UINTN)i_Idx + 32;
      }

    return 64;
    #endif
  }

//------------------------------------------------------------------------------

static inline UINTN _F_FLS32(UINT32 Val)
  {
    if (Val > 0)
      {
        #ifndef COMPILER_MSVC
        UINT32          i_Out;

        asm ("bsr\t%[val], %[out]" : [out] "=r" (i_Out) : [val] "r" (Val));

        return (UINTN)i_Out + 1;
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
    #ifndef COMPILER_MSVC
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);
    UINT32              i_Out;

    if (i_Hi > 0)
      {
        asm ("bsr\t%[hi], %[out]" : [out] "=r" (i_Out) : [hi] "r" (i_Hi));
        return i_Out + 33;
      }
    else if (i_Lo > 0)
      {
        asm ("bsr\t%[lo], %[out]" : [out] "=r" (i_Out) : [lo] "r" (i_Lo));
        return i_Out + 1;
      }

    return 0;
    #else
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);

    if (i_Hi > 0)
      {
        DWORD i_Idx;
        _BitScanReverse(&i_Idx, i_Hi);
        return (UINTN)i_Idx + 33;
      }
    else if (i_Lo > 0)
      {
        DWORD i_Idx;
        _BitScanReverse(&i_Idx, i_Lo);
        return (UINTN)i_Idx + 1;
      }

    return 0;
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
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);

    if (i_Lo > 0)
      {
        DWORD i_Idx;
        _BitScanForward(&i_Idx, i_Lo);
        return (UINTN)i_Idx + 1;
      }
    else if (i_Hi > 0)
      {
        DWORD i_Idx;
        _BitScanForward(&i_Idx, i_Hi);
        return (UINTN)i_Idx + 33;
      }

    return 0;
    #endif
  }

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
#endif // _H_EFI_PLATFORM_BITOPS_X86_32
//------------------------------------------------------------------------------
