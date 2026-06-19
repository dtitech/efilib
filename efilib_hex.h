//------------------------------------------------------------------------------
// @file
// EFILIB - Encoding and decoding ANSI/UCS-2 hexadecimals
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_HEX
#define _H_EFILIB_HEX
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------

extern const UINT8 _I_U32_HexDigits[33];
extern const UINT8 _I_U64_HexDigits[65];

extern const CHAR8 _I_HEX_EncUpper[17];
extern const CHAR8 _I_HEX_EncLower[17];

//------------------------------------------------------------------------------

// Calculate number hexadecimals UINT32
static inline int _F_U32_HexDigits(UINT32 In)
{
    #ifdef MACHINE_X86
    return (int)_I_U32_HexDigits[_F_FLS32(In)];
    #else
    return (int)_I_U32_HexDigits[_F_CLZ32(In)];
    #endif
}

// Calculate number hexadecimals UINT64
static inline int _F_U64_HexDigits(UINT64 In)
{
    #ifdef MACHINE_X86
    return (int)_I_U64_HexDigits[_F_FLS64(In)];
    #else
    return (int)_I_U64_HexDigits[_F_CLZ64(In)];
    #endif
}

//------------------------------------------------------------------------------

// Write unsigned integer to hex string, Count is size of Out in elements
// Out can be NULL, and Count can be 0
// Return value is number of elements that would be written excluding NUL
UINTN EFIAPI _F_U32_ToHexA(CHAR8 * Out, UINTN Count, UINT32 In, BOOLEAN Upper);
UINTN EFIAPI _F_U32_ToHexW(CHAR16 * Out, UINTN Count, UINT32 In, BOOLEAN Upper);
UINTN EFIAPI _F_U64_ToHexA(CHAR8 * Out, UINTN Count, UINT64 In, BOOLEAN Upper);
UINTN EFIAPI _F_U64_ToHexW(CHAR16 * Out, UINTN Count, UINT64 In, BOOLEAN Upper);

//------------------------------------------------------------------------------

// Get unsigned integer from hex string, if Ign is set all invalid characters are ignored
// On success, Return value is number of elements processed
// On failure, Return value is index of invalid element ((Idx + 1) * -1)
SINTN EFIAPI _F_U32_FromHexA(UINT32 * Out, const CHAR8 * In, BOOLEAN Ign);
SINTN EFIAPI _F_U32_FromHexW(UINT32 * Out, const CHAR16 * In, BOOLEAN Ign);
SINTN EFIAPI _F_U64_FromHexA(UINT64 * Out, const CHAR8 * In, BOOLEAN Ign);
SINTN EFIAPI _F_U64_FromHexW(UINT64 * Out, const CHAR16 * In, BOOLEAN Ign);

//------------------------------------------------------------------------------

// Convert Data to Out as Hexadecimal String, max Count elements including NUL would be written
// Return value is Count of elements to be written, in this case this is always Size * 2
UINTN EFIAPI _F_HEX_EncodeA(CHAR8 * Out, UINTN Count, VOID * Data, UINTN Size, BOOLEAN Upper);
UINTN EFIAPI _F_HEX_EncodeW(CHAR16 * Out, UINTN Count, VOID * Data, UINTN Size, BOOLEAN Upper);

// Create dynamic string containing Data in Hexadecimal form
// NULL is returned only if there is not enough memory
CHAR8 * EFIAPI _F_HEX_EncodeDA(VOID * Data, UINTN Size, BOOLEAN Upper);
CHAR16 * EFIAPI _F_HEX_EncodeDW(VOID * Data, UINTN Size, BOOLEAN Upper);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_HEX
//------------------------------------------------------------------------------
