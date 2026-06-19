//------------------------------------------------------------------------------
// @file
// Random Number Generator Protocol functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_RNG_PROTOCOL
#define _H_EFILIB_RNG_PROTOCOL
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_rng.h>
//------------------------------------------------------------------------------

extern const EFI_GUID gEFI_RNG_PROTOCOL_GUID;

extern const EFI_GUID gEFI_RNG_ALGORITHM_SP800_90_HASH_256_GUID;
extern const EFI_GUID gEFI_RNG_ALGORITHM_SP800_90_HMAC_256_GUID;
extern const EFI_GUID gEFI_RNG_ALGORITHM_SP800_90_CTR_256_GUID;
extern const EFI_GUID gEFI_RNG_ALGORITHM_X9_31_3DES_GUID;
extern const EFI_GUID gEFI_RNG_ALGORITHM_X9_31_AES_GUID;
extern const EFI_GUID gEFI_RNG_ALGORITHM_RAW;
extern const EFI_GUID gEFI_RNG_ALGORITHM_ARM_RNDR;

extern EFI_RNG_PROTOCOL * gRNG;

//------------------------------------------------------------------------------

// Check if Alg is in list
BOOLEAN EFIAPI _F_RNG_AlgInList(const EFI_RNG_ALGORITHM * List, UINTN Count, const EFI_RNG_ALGORITHM * Alg);

// Get list of supported algorithms, from Protocol Handle
EFI_STATUS EFIAPI _F_RNG_GetInfoP(EFI_RNG_PROTOCOL * Protocol, EFI_RNG_ALGORITHM ** List, UINTN * Count);

// Get list of supported algorithms
static EFI_STATUS EFIAPI _F_RNG_GetInfo(EFI_RNG_ALGORITHM ** List, UINTN * Count)
{
    if (gRNG)
        return _F_RNG_GetInfoP(gRNG, List, Count);

    return EFI_NOT_STARTED;
}

// Fill buffer with random data using Alg
EFI_STATUS EFIAPI _F_RNG_FillA(EFI_RNG_ALGORITHM * Alg, BYTE * Buffer, UINTN Size);

// Initialize RNG protocol interface
EFI_STATUS EFIAPI _F_RNG_Init();

//------------------------------------------------------------------------------
#endif // _H_EFILIB_RNG_PROTOCOL
//------------------------------------------------------------------------------
