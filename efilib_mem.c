//------------------------------------------------------------------------------
// @file
// EFILIB - Memory functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_mem.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
//------------------------------------------------------------------------------

VOID * EFIAPI _F_AllocatePoolT(UINTN PoolType, UINTN Size)
{
    VOID * i_Out;

    if (Size == 0)
        return NULL;

    if (gBS->AllocatePool(PoolType, Size, &i_Out) != EFI_SUCCESS)
        return NULL;

    return i_Out;
}

VOID * EFIAPI _F_AllocateZeroPoolT(UINTN PoolType, UINTN Size)
{
    VOID * i_Out;

    if (Size == 0)
        return NULL;

    if (gBS->AllocatePool(PoolType, Size, &i_Out) != EFI_SUCCESS)
        return NULL;

    memset(i_Out, 0, Size);
    return i_Out;
}

VOID * EFIAPI _F_ReallocatePoolT(UINTN PoolType, VOID * Ptr, UINTN OldSize, UINTN NewSize)
{
    if (OldSize == NewSize)
        return Ptr;

    if (NewSize == 0)
    {
        gBS->FreePool(Ptr);
        return NULL;
    }

    VOID * i_Out;

    if (gBS->AllocatePool(PoolType, NewSize, &i_Out) != EFI_SUCCESS)
        return NULL;

    if (Ptr)
    {
        const UINTN i_CpySize = (OldSize < NewSize) ? NewSize : OldSize;

        if (i_CpySize > 0)
            memcpy(i_Out, Ptr, i_CpySize);

        gBS->FreePool(Ptr);
    }

    return i_Out;
}

EFI_STATUS EFIAPI _F_FreePool(VOID * Ptr)
{
    return gBS->FreePool(Ptr);
}

//------------------------------------------------------------------------------
