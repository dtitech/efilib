//------------------------------------------------------------------------------
// @file
// EFILIB - Memory functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_MEM
#define _H_EFILIB_MEM
//------------------------------------------------------------------------------
#include <efilib_global.h>
//------------------------------------------------------------------------------

VOID * EFIAPI _F_AllocatePoolT(UINTN PoolType, UINTN Size);
VOID * EFIAPI _F_AllocateZeroPoolT(UINTN PoolType, UINTN Size);
VOID * EFIAPI _F_ReallocatePoolT(UINTN PoolType, VOID * Ptr, UINTN OldSize, UINTN NewSize);
EFI_STATUS EFIAPI _F_FreePool(VOID * Ptr);

//------------------------------------------------------------------------------

static VOID * EFIAPI _F_AllocatePool(UINTN Size)
{
    return _F_AllocatePoolT(_M_DefaultAllocType, Size);
}

static VOID * EFIAPI _F_AllocateZeroPool(UINTN Size)
{
    return _F_AllocateZeroPoolT(_M_DefaultAllocType, Size);
}

static VOID * EFIAPI _F_ReallocatePool(VOID * Ptr, UINTN OldSize, UINTN NewSize)
{
    return _F_ReallocatePoolT(_M_DefaultAllocType, Ptr, OldSize, NewSize);
}

//------------------------------------------------------------------------------
#endif // _H_EFILIB_MEM
//------------------------------------------------------------------------------
