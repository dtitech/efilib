//------------------------------------------------------------------------------
// @file
// Platform bit operations for AArch32 (ARM)
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_BITOPS_ARM32
#define _H_EFI_PLATFORM_BITOPS_ARM32
//------------------------------------------------------------------------------
#include <efi_platform_defs.h>
//------------------------------------------------------------------------------
#ifdef MACHINE_ARM32
//------------------------------------------------------------------------------

static inline UINTN _F_CLZ32(UINT32 Val)
  {
    #ifndef COMPILER_MSVC
    return __builtin_clz(Val);
    #else
    return _arm_clz(Val);
    #endif
  }

static inline UINTN _F_CLZ64(UINT64 Val)
  {
    #ifndef COMPILER_MSVC
    return __builtin_clzll(Val);
    #else
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);

    if (i_Hi > 0)
      {
        return _arm_clz(i_Hi);
      }
    else
      {
        return _arm_clz(i_Lo) + 32;
      }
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
    #ifndef COMPILER_MSVC
    return ((sizeof(unsigned int) * 8) - __builtin_clz(Val));
    #else
    return ((sizeof(unsigned int) * 8) - _arm_clz(Val));
    #endif
  }

static inline UINTN _F_FLS64(UINT64 Val)
  {
    #ifndef COMPILER_MSVC
    return ((sizeof(unsigned long long) * 8) - __builtin_clzll(Val));
    #else
    const UINT32        i_Hi      = (UINT32)(Val >> 32);
    const UINT32        i_Lo      = (UINT32)(Val & 0xFFFFFFFF);

    if (i_Hi > 0)
      {
        return 64 - _arm_clz(i_Hi);
      }
    else
      {
        return 32 - _arm_clz(i_Lo);
      }
    #endif
  }

//------------------------------------------------------------------------------

static inline UINTN _F_FFS32(uint32 Val)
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
#endif // _H_EFI_PLATFORM_BITOPS_ARM32
//------------------------------------------------------------------------------
