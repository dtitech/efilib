//------------------------------------------------------------------------------
// @file
// EFILIB - Encoding and decoding ANSI/UCS-2 decimals
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_DEC
#define _H_EFILIB_DEC
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------

typedef struct _S_U32_DecDigits
{
    UINT32 s_Limit;
    UINT32 s_Digits;
} _T_U32_DecDigits;

typedef struct _S_U64_DecDigits
{
    UINT64 s_Limit;
    UINTN  s_Digits;
} _T_U64_DecDigits;

//------------------------------------------------------------------------------

extern const _T_U32_DecDigits  _I_U32_DecDigits[33];
extern const _T_U64_DecDigits  _I_U64_DecDigits[65];

extern const BYTE _I_DEC_TableDec[256];

//------------------------------------------------------------------------------

// Calculate number decimals UINT32
static inline int _F_U32_DecDigits(UINT32 In)
{
    #ifdef MACHINE_X86
    const _T_U32_DecDigits * i_Digits = &_I_U32_DecDigits[_F_FLS32(In)];
    #else
    const _T_U32_DecDigits * i_Digits = &_I_U32_DecDigits[_F_CLZ32(In)];
    #endif
    return (int)(i_Digits->s_Digits + (In >= i_Digits->s_Limit));
}

// Calculate number decimals UINT64
static inline int _F_U64_DecDigits(UINT64 In)
{
    #ifdef MACHINE_X86
    const _T_U64_DecDigits * i_Digits = &_I_U64_DecDigits[_F_FLS64(In)];
    #else
    const _T_U64_DecDigits * i_Digits = &_I_U64_DecDigits[_F_CLZ64(In)];
    #endif
    return (int)(i_Digits->s_Digits + (In >= i_Digits->s_Limit));
}

//------------------------------------------------------------------------------

// Write signed integer to string, Count is size of Out in elements
// Out can be NULL, and Count can be 0
// Return value is number of elements that would be written excluding NUL
UINTN EFIAPI _F_S32_ToStrA(CHAR8 * Out, UINTN Count, SINT32 In);
UINTN EFIAPI _F_S32_ToStrW(CHAR16 * Out, UINTN Count, SINT32 In);
UINTN EFIAPI _F_S64_ToStrA(CHAR8 * Out, UINTN Count, SINT64 In);
UINTN EFIAPI _F_S64_ToStrW(CHAR16 * Out, UINTN Count, SINT64 In);

// Write unsigned integer to string, Count is size of Out in elements
// Out can be NULL, and Count can be 0
// Return value is number of elements that would be written excluding NUL
UINTN EFIAPI _F_U32_ToStrA(CHAR8 * Out, UINTN Count, UINT32 In);
UINTN EFIAPI _F_U32_ToStrW(CHAR16 * Out, UINTN Count, UINT32 In);
UINTN EFIAPI _F_U64_ToStrA(CHAR8 * Out, UINTN Count, UINT64 In);
UINTN EFIAPI _F_U64_ToStrW(CHAR16 * Out, UINTN Count, UINT64 In);

//------------------------------------------------------------------------------

// Get signed integer from string, if Ign is set all invalid characters are ignored
// On success, Return value is number of elements processed
// On failure, Return value is index of invalid element ((Idx + 1) * -1)
SINTN EFIAPI _F_S32_FromStrA(SINT32 * Out, const CHAR8 * In, BOOLEAN Ign);
SINTN EFIAPI _F_S32_FromStrW(SINT32 * Out, const CHAR16 * In, BOOLEAN Ign);
SINTN EFIAPI _F_S64_FromStrA(SINT64 * Out, const CHAR8 * In, BOOLEAN Ign);
SINTN EFIAPI _F_S64_FromStrW(SINT64 * Out, const CHAR16 * In, BOOLEAN Ign);

// Get unsigned integer from string, if Ign is set all invalid characters are ignored
// Same as signed version, except - and + are invalid characters
SINTN EFIAPI _F_U32_FromStrA(UINT32 * Out, const CHAR8 * In, BOOLEAN Ign);
SINTN EFIAPI _F_U32_FromStrW(UINT32 * Out, const CHAR16 * In, BOOLEAN Ign);
SINTN EFIAPI _F_U64_FromStrA(UINT64 * Out, const CHAR8 * In, BOOLEAN Ign);
SINTN EFIAPI _F_U64_FromStrW(UINT64 * Out, const CHAR16 * In, BOOLEAN Ign);

// Get signed integer with scale from string, all else same as above
// Accepts numbers with decimal point, with Scale of numbers after decimal point processed
// For example 20.25 with scale 4, would be converted to 202500
SINTN EFIAPI _F_S32S_FromStrA(SINT32 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign);
SINTN EFIAPI _F_S32S_FromStrW(SINT32 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign);
SINTN EFIAPI _F_S64S_FromStrA(SINT64 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign);
SINTN EFIAPI _F_S64S_FromStrW(SINT64 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign);

// Get unsigned integer with scale from string, all else same as above
// Same as signed version, except - and + are invalid characters
SINTN EFIAPI _F_U32S_FromStrA(UINT32 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign);
SINTN EFIAPI _F_U32S_FromStrW(UINT32 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign);
SINTN EFIAPI _F_U64S_FromStrA(UINT64 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign);
SINTN EFIAPI _F_U64S_FromStrW(UINT64 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_DEC
//------------------------------------------------------------------------------
