//------------------------------------------------------------------------------
// @file
// Random Number Generator functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_rng.h"
//------------------------------------------------------------------------------
#include <efilib_mem.h>
//------------------------------------------------------------------------------

const EFI_GUID gEFI_RNG_PROTOCOL_GUID                    = EFI_RNG_PROTOCOL_GUID;

const EFI_GUID gEFI_RNG_ALGORITHM_SP800_90_HASH_256_GUID = EFI_RNG_ALGORITHM_SP800_90_HASH_256_GUID;
const EFI_GUID gEFI_RNG_ALGORITHM_SP800_90_HMAC_256_GUID = EFI_RNG_ALGORITHM_SP800_90_HMAC_256_GUID;
const EFI_GUID gEFI_RNG_ALGORITHM_SP800_90_CTR_256_GUID  = EFI_RNG_ALGORITHM_SP800_90_CTR_256_GUID;
const EFI_GUID gEFI_RNG_ALGORITHM_X9_31_3DES_GUID        = EFI_RNG_ALGORITHM_X9_31_3DES_GUID;
const EFI_GUID gEFI_RNG_ALGORITHM_X9_31_AES_GUID         = EFI_RNG_ALGORITHM_X9_31_AES_GUID;
const EFI_GUID gEFI_RNG_ALGORITHM_RAW                    = EFI_RNG_ALGORITHM_RAW;
const EFI_GUID gEFI_RNG_ALGORITHM_ARM_RNDR               = EFI_RNG_ALGORITHM_ARM_RNDR;


EFI_RNG_PROTOCOL * gRNG = NULL;

//------------------------------------------------------------------------------

BOOLEAN EFIAPI _F_RNG_AlgInList(const EFI_RNG_ALGORITHM * List, UINTN Count, const EFI_RNG_ALGORITHM * Alg)
{
    for (UINTN i_Pos = 0; i_Pos < Count; i_Pos++)
    {
        if (_F_IsEqualGUID(&(List[i_Pos]), Alg))
            return TRUE;
    }

    return FALSE;
}

EFI_STATUS EFIAPI _F_RNG_GetInfoP(EFI_RNG_PROTOCOL * Protocol, EFI_RNG_ALGORITHM ** List, UINTN * Count)
{
    EFI_STATUS i_Ret;
    EFI_RNG_ALGORITHM * i_List = NULL;
    UINTN i_ListSize = 0;

    if ((!Count) || (!List))
        return EFI_INVALID_PARAMETER;

    i_Ret = Protocol->GetInfo(Protocol, &i_ListSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        i_List = _F_AllocatePool(i_ListSize);
        if (!i_List)
            return EFI_OUT_OF_RESOURCES;

        i_Ret = Protocol->GetInfo(Protocol, &i_ListSize, i_List);
        if (EFI_ERROR(i_Ret))
        {
            _F_FreePool(i_List);
            i_ListSize = 0;
            i_List = NULL;
        }
    }

    *Count = i_ListSize / sizeof(EFI_RNG_ALGORITHM);
    *List = i_List;
    return i_Ret;
}

EFI_STATUS EFIAPI _F_RNG_FillA(EFI_RNG_ALGORITHM * Alg, BYTE * Buffer, UINTN Size)
{
   if (gRNG)
   {
       if ((!Alg) || (!Buffer))
           return EFI_INVALID_PARAMETER;

       return gRNG->GetRNG(gRNG, Alg, Size, (UINT8 *)Buffer);
   }

   return EFI_NOT_STARTED;
}

EFI_STATUS EFIAPI _F_RNG_Init()
{
    return gBS->HandleProtocol(gIH, (EFI_GUID *)(&gEFI_RNG_PROTOCOL_GUID), (VOID **)&gRNG);
}

//------------------------------------------------------------------------------
