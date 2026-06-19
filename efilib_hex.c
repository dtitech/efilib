//------------------------------------------------------------------------------
// @file
// EFILIB - Encoding and decoding ANSI/UCS-2 hexadecimals
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_hex.h"
//------------------------------------------------------------------------------
#include <efilib_mem.h>
//------------------------------------------------------------------------------

#ifdef MACHINE_X86
const UINT8   _I_U32_HexDigits[33] = {
     1,  1,  1,  1,  1,  2,  2,  2,  2,  3,  3,  3,  3,  4,  4,  4,  4,
     5,  5,  5,  5,  6,  6,  6,  6,  7,  7,  7,  7,  8,  8,  8,  8 };
#else
const UINT8   _I_U32_HexDigits[33] = {
     8,  8,  8,  8,  7,  7,  7,  7,  6,  6,  6,  6,  5,  5,  5,  5,
     4,  4,  4,  4,  3,  3,  3,  3,  2,  2,  2,  2,  1,  1,  1,  1, 1 };
#endif

#ifdef MACHINE_X86
const UINT8   _I_U64_HexDigits[65] = {
     1,  1,  1,  1,  1,  2,  2,  2,  2,  3,  3,  3,  3,  4,  4,  4,  4,
     5,  5,  5,  5,  6,  6,  6,  6,  7,  7,  7,  7,  8,  8,  8,  8,
     9,  9,  9,  9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12, 12, 12,
    13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 16 };
#else
const UINT8   _I_U64_HexDigits[65] = {
    16, 16, 16, 16, 15, 15, 15, 15, 14, 14, 14, 14, 13, 13, 13, 13,
    12, 12, 12, 12, 11, 11, 11, 11, 10, 10, 10, 10,  9,  9,  9,  9,
     8,  8,  8,  8,  7,  7,  7,  7,  6,  6,  6,  6,  5,  5,  5,  5,
     4,  4,  4,  4,  3,  3,  3,  3,  2,  2,  2,  2,  1,  1,  1,  1,  1 };
#endif

const CHAR8   _I_HEX_EncUpper[17] = "0123456789ABCDEF";
const CHAR8   _I_HEX_EncLower[17] = "0123456789abcdef";

const BYTE    _I_HEX_TableDec[256] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

//------------------------------------------------------------------------------

UINTN EFIAPI _F_U32_ToHexA(CHAR8 * Out, UINTN Count, UINT32 In, BOOLEAN Upper)
{
    CHAR8        * i_OEnd    = ((Out + Count) - 1);
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINTN          i_Digits  = _F_U32_HexDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_U32_ToHexW(CHAR16 * Out, UINTN Count, UINT32 In, BOOLEAN Upper)
{
    CHAR16       * i_OEnd    = ((Out + Count) - 1);
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINTN          i_Digits  = _F_U32_HexDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_U64_ToHexA(CHAR8 * Out, UINTN Count, UINT64 In, BOOLEAN Upper)
{
    CHAR8        * i_OEnd    = ((Out + Count) - 1);
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINTN          i_Digits  = _F_U64_HexDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_U64_ToHexW(CHAR16 * Out, UINTN Count, UINT64 In, BOOLEAN Upper)
{
    CHAR16       * i_OEnd    = ((Out + Count) - 1);
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINTN          i_Digits  = _F_U64_HexDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[In & 0x0F];
        i_Out--;
        In >>= 4;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_U32_FromHexA(UINT32 * Out, const CHAR8 * In, BOOLEAN Ign)
{
    const CHAR8  * i_In = In;
    UINT32 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Hex = _I_HEX_TableDec[*((UCHAR8 *)i_In)];

        if (i_Hex < 0x10)
        {
            i_Out <<= 4;
            i_Out += i_Hex;
        }
        else if (!Ign)
        {
            *Out = i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = i_Out;
    return i_In - In;
}

SINTN EFIAPI _F_U32_FromHexW(UINT32 * Out, const CHAR16 * In, BOOLEAN Ign)
{
    const CHAR16 * i_In = In;
    UINT32 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Hex = (*i_In < 256) ? _I_HEX_TableDec[*i_In] : 0xFF;

        if (i_Hex < 0x10)
        {
            i_Out <<= 4;
            i_Out += i_Hex;
        }
        else if (!Ign)
        {
            *Out = i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = i_Out;
    return i_In - In;
}

SINTN EFIAPI _F_U64_FromHexA(UINT64 * Out, const CHAR8 * In, BOOLEAN Ign)
{
    const CHAR8  * i_In = In;
    UINT64 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Hex = _I_HEX_TableDec[*((UCHAR8 *)i_In)];

        if (i_Hex < 0x10)
        {
            i_Out <<= 4;
            i_Out += i_Hex;
        }
        else if (!Ign)
        {
            *Out = i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = i_Out;
    return i_In - In;
}

SINTN EFIAPI _F_U64_FromHexW(UINT64 * Out, const CHAR16 * In, BOOLEAN Ign)
{
    const CHAR16 * i_In = In;
    UINT64 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Hex = (*i_In < 256) ? _I_HEX_TableDec[*i_In] : 0xFF;

        if (i_Hex < 0x10)
        {
            i_Out <<= 4;
            i_Out += i_Hex;
        }
        else if (!Ign)
        {
            *Out = i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = i_Out;
    return i_In - In;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_HEX_EncodeA(CHAR8 * Out, UINTN Count, VOID * Data, UINTN Size, BOOLEAN Upper)
{
    if ((Out == NULL) || (Count == 0))
        return Size * 2;

    BYTE         * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    CHAR8        * i_OEnd    = Out + Count;
    const UINTN    i_ConCnt  = (Size < (Count - 1) / 2) ? Size : (Count - 1) / 2;
    UINTN          i_DRem    = Size - i_ConCnt;
    BYTE         * i_DEnd    = i_Data + i_ConCnt;

    while (i_Data < i_DEnd)
    {
        Out[0] = i_Enc[*i_Data >>  4];
        Out[1] = i_Enc[*i_Data & 0xF];
        Out += 2;
        i_Data++;
    }

    if ((i_DRem) && (Out + 1 < i_OEnd))
    {
        *Out = i_Enc[*i_Data >>  4];
        Out++;
    }

    *Out = 0;
    return Size * 2;
}

UINTN EFIAPI _F_HEX_EncodeW(CHAR16 * Out, UINTN Count, VOID * Data, UINTN Size, BOOLEAN Upper)
{
    if ((Out == NULL) || (Count == 0))
        return Size * 2;

    BYTE         * i_Data    = Data;
    const CHAR8  * i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    CHAR16       * i_OEnd    = Out + Count;
    const UINTN    i_ConCnt  = (Size < (Count - 1) / 2) ? Size : (Count - 1) / 2;
    UINTN          i_DRem    = Size - i_ConCnt;
    BYTE         * i_DEnd    = i_Data + i_ConCnt;

    while (i_Data < i_DEnd)
    {
        Out[0] = i_Enc[*i_Data >>  4];
        Out[1] = i_Enc[*i_Data & 0xF];
        Out += 2;
        i_Data++;
    }

    if ((i_DRem) && (Out + 1 < i_OEnd))
    {
        *Out = i_Enc[*i_Data >>  4];
        Out++;
    }

    *Out = 0;
    return Size * 2;
}

CHAR8 * EFIAPI _F_HEX_EncodeDA(VOID * Data, UINTN Size, BOOLEAN Upper)
{
    const UINTN i_Len = Size * 2;
    const UINTN i_Sz = i_Len + 1;

    CHAR8 * i_Out = _F_AllocatePool(i_Sz);
    if (i_Out != NULL)
    {
        const UINTN i_Ret = _F_HEX_EncodeA(i_Out, i_Sz, Data, Size, Upper);
        if (i_Ret != i_Len)
        {
            _F_FreePool(i_Out);
            i_Out = NULL;
        }
    }

    return i_Out;
}

CHAR16 * EFIAPI _F_HEX_EncodeDW(VOID * Data, UINTN Size, BOOLEAN Upper)
{
    const UINTN i_Len = Size * 2;
    const UINTN i_Sz = i_Len + 1;

    CHAR16 * i_Out = _F_AllocatePool(i_Sz * sizeof(CHAR16));
    if (i_Out != NULL)
    {
        const UINTN i_Ret = _F_HEX_EncodeW(i_Out, i_Sz, Data, Size, Upper);
        if (i_Ret != i_Len)
        {
            _F_FreePool(i_Out);
            i_Out = NULL;
        }
    }

    return i_Out;
}

//------------------------------------------------------------------------------
