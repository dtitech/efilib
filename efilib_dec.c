//------------------------------------------------------------------------------
// @file
// EFILIB - Encoding and decoding ANSI/UCS-2 decimals
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_dec.h"
//------------------------------------------------------------------------------

#define _M_UINT32_9x09       0x3B9AC9FFlu // 999999999
#define _M_UINT32_9x08       0x05F5E0FFlu // 99999999
#define _M_UINT32_9x07       0x0098967Flu // 9999999
#define _M_UINT32_9x06       0x000F423Flu // 999999
#define _M_UINT32_9x05       0x0001869Flu // 99999
#define _M_UINT32_9x04       0x0000270Flu // 9999
#define _M_UINT32_9x03       0x000003E7lu // 999
#define _M_UINT32_9x02       0x00000063lu // 99
#define _M_UINT32_9x01       0x00000009lu // 9

#define _M_UINT64_9x19       0x8AC7230489E7FFFFllu // 9999999999999999999
#define _M_UINT64_9x18       0x0DE0B6B3A763FFFFllu // 999999999999999999
#define _M_UINT64_9x17       0x016345785D89FFFFllu // 99999999999999999
#define _M_UINT64_9x16       0x002386F26FC0FFFFllu // 9999999999999999
#define _M_UINT64_9x15       0x00038D7EA4C67FFFllu // 999999999999999
#define _M_UINT64_9x14       0x00005AF3107A3FFFllu // 99999999999999
#define _M_UINT64_9x13       0x000009184E729FFFllu // 9999999999999
#define _M_UINT64_9x12       0x000000E8D4A50FFFllu // 999999999999
#define _M_UINT64_9x11       0x000000174876E7FFllu // 99999999999
#define _M_UINT64_9x10       0x00000002540BE3FFllu // 9999999999
#define _M_UINT64_9x09       0x000000003B9AC9FFllu // 999999999
#define _M_UINT64_9x08       0x0000000005F5E0FFllu // 99999999
#define _M_UINT64_9x07       0x000000000098967Fllu // 9999999
#define _M_UINT64_9x06       0x00000000000F423Fllu // 999999
#define _M_UINT64_9x05       0x000000000001869Fllu // 99999
#define _M_UINT64_9x04       0x000000000000270Fllu // 9999
#define _M_UINT64_9x03       0x00000000000003E7llu // 999
#define _M_UINT64_9x02       0x0000000000000063llu // 99
#define _M_UINT64_9x01       0x0000000000000009llu // 9

//------------------------------------------------------------------------------

#ifdef MACHINE_X86
const _T_U32_DecDigits _I_U32_DecDigits[33] = {
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { _M_UINT32_9x01 + 1, 1 }, { _M_UINT32_9x01 + 1, 1 }, { _M_UINT32_9x01 + 1, 1 },
    { _M_UINT32_9x02 + 1, 2 }, { _M_UINT32_9x02 + 1, 2 }, { _M_UINT32_9x02 + 1, 2 },
    { _M_UINT32_9x03 + 1, 3 }, { _M_UINT32_9x03 + 1, 3 }, { _M_UINT32_9x03 + 1, 3 }, { _M_UINT32_9x03 + 1, 3 },
    { _M_UINT32_9x04 + 1, 4 }, { _M_UINT32_9x04 + 1, 4 }, { _M_UINT32_9x04 + 1, 4 },
    { _M_UINT32_9x05 + 1, 5 }, { _M_UINT32_9x05 + 1, 5 }, { _M_UINT32_9x05 + 1, 5 },
    { _M_UINT32_9x06 + 1, 6 }, { _M_UINT32_9x06 + 1, 6 }, { _M_UINT32_9x06 + 1, 6 }, { _M_UINT32_9x06 + 1, 6 },
    { _M_UINT32_9x07 + 1, 7 }, { _M_UINT32_9x07 + 1, 7 }, { _M_UINT32_9x07 + 1, 7 },
    { _M_UINT32_9x08 + 1, 8 }, { _M_UINT32_9x08 + 1, 8 }, { _M_UINT32_9x08 + 1, 8 },
    { _M_UINT32_9x09 + 1, 9 }, { _M_UINT32_9x09 + 1, 9 }, { _M_UINT32_9x09 + 1, 9 }};
#else
const _T_U32_DecDigits _I_U32_DecDigits[33] = {
    { _M_UINT32_9x09 + 1, 9 }, { _M_UINT32_9x09 + 1, 9 }, { _M_UINT32_9x09 + 1, 9 },
    { _M_UINT32_9x08 + 1, 8 }, { _M_UINT32_9x08 + 1, 8 }, { _M_UINT32_9x08 + 1, 8 },
    { _M_UINT32_9x07 + 1, 7 }, { _M_UINT32_9x07 + 1, 7 }, { _M_UINT32_9x07 + 1, 7 },
    { _M_UINT32_9x06 + 1, 6 }, { _M_UINT32_9x06 + 1, 6 }, { _M_UINT32_9x06 + 1, 6 }, { _M_UINT32_9x06 + 1, 6 },
    { _M_UINT32_9x05 + 1, 5 }, { _M_UINT32_9x05 + 1, 5 }, { _M_UINT32_9x05 + 1, 5 },
    { _M_UINT32_9x04 + 1, 4 }, { _M_UINT32_9x04 + 1, 4 }, { _M_UINT32_9x04 + 1, 4 },
    { _M_UINT32_9x03 + 1, 3 }, { _M_UINT32_9x03 + 1, 3 }, { _M_UINT32_9x03 + 1, 3 }, { _M_UINT32_9x03 + 1, 3 },
    { _M_UINT32_9x02 + 1, 2 }, { _M_UINT32_9x02 + 1, 2 }, { _M_UINT32_9x02 + 1, 2 },
    { _M_UINT32_9x01 + 1, 1 }, { _M_UINT32_9x01 + 1, 1 }, { _M_UINT32_9x01 + 1, 1 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }};
#endif

#ifdef MACHINE_X86
const _T_U64_DecDigits _I_U64_DecDigits[65]= {
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { _M_UINT64_9x01 + 1, 1 }, { _M_UINT64_9x01 + 1, 1 }, { _M_UINT64_9x01 + 1, 1 },
    { _M_UINT64_9x02 + 1, 2 }, { _M_UINT64_9x02 + 1, 2 }, { _M_UINT64_9x02 + 1, 2 },
    { _M_UINT64_9x03 + 1, 3 }, { _M_UINT64_9x03 + 1, 3 }, { _M_UINT64_9x03 + 1, 3 }, { _M_UINT64_9x03 + 1, 3 },
    { _M_UINT64_9x04 + 1, 4 }, { _M_UINT64_9x04 + 1, 4 }, { _M_UINT64_9x04 + 1, 4 },
    { _M_UINT64_9x05 + 1, 5 }, { _M_UINT64_9x05 + 1, 5 }, { _M_UINT64_9x05 + 1, 5 },
    { _M_UINT64_9x06 + 1, 6 }, { _M_UINT64_9x06 + 1, 6 }, { _M_UINT64_9x06 + 1, 6 }, { _M_UINT64_9x06 + 1, 6 },
    { _M_UINT64_9x07 + 1, 7 }, { _M_UINT64_9x07 + 1, 7 }, { _M_UINT64_9x07 + 1, 7 },
    { _M_UINT64_9x08 + 1, 8 }, { _M_UINT64_9x08 + 1, 8 }, { _M_UINT64_9x08 + 1, 8 },
    { _M_UINT64_9x09 + 1, 9 }, { _M_UINT64_9x09 + 1, 9 }, { _M_UINT64_9x09 + 1, 9 }, { _M_UINT64_9x09 + 1, 9 },
    { _M_UINT64_9x10 + 1, 10 }, { _M_UINT64_9x10 + 1, 10 }, { _M_UINT64_9x10 + 1, 10 },
    { _M_UINT64_9x11 + 1, 11 }, { _M_UINT64_9x11 + 1, 11 }, { _M_UINT64_9x11 + 1, 11 },
    { _M_UINT64_9x12 + 1, 12 }, { _M_UINT64_9x12 + 1, 12 }, { _M_UINT64_9x12 + 1, 12 }, { _M_UINT64_9x12 + 1, 12 },
    { _M_UINT64_9x13 + 1, 13 }, { _M_UINT64_9x13 + 1, 13 }, { _M_UINT64_9x13 + 1, 13 },
    { _M_UINT64_9x14 + 1, 14 }, { _M_UINT64_9x14 + 1, 14 }, { _M_UINT64_9x14 + 1, 14 },
    { _M_UINT64_9x15 + 1, 15 }, { _M_UINT64_9x15 + 1, 15 }, { _M_UINT64_9x15 + 1, 15 }, { _M_UINT64_9x15 + 1, 15 },
    { _M_UINT64_9x16 + 1, 16 }, { _M_UINT64_9x16 + 1, 16 }, { _M_UINT64_9x16 + 1, 16 },
    { _M_UINT64_9x17 + 1, 17 }, { _M_UINT64_9x17 + 1, 17 }, { _M_UINT64_9x17 + 1, 17 },
    { _M_UINT64_9x18 + 1, 18 }, { _M_UINT64_9x18 + 1, 18 }, { _M_UINT64_9x18 + 1, 18 }, { _M_UINT64_9x18 + 1, 18 },
    { _M_UINT64_9x19 + 1, 19 }};
#else
const _T_U64_DecDigits _I_U64_DecDigits[65] = {
    { _M_UINT64_9x19 + 1, 19 },
    { _M_UINT64_9x18 + 1, 18 }, { _M_UINT64_9x18 + 1, 18 }, { _M_UINT64_9x18 + 1, 18 }, { _M_UINT64_9x18 + 1, 18 },
    { _M_UINT64_9x17 + 1, 17 }, { _M_UINT64_9x17 + 1, 17 }, { _M_UINT64_9x17 + 1, 17 },
    { _M_UINT64_9x16 + 1, 16 }, { _M_UINT64_9x16 + 1, 16 }, { _M_UINT64_9x16 + 1, 16 },
    { _M_UINT64_9x15 + 1, 15 }, { _M_UINT64_9x15 + 1, 15 }, { _M_UINT64_9x15 + 1, 15 }, { _M_UINT64_9x15 + 1, 15 },
    { _M_UINT64_9x14 + 1, 14 }, { _M_UINT64_9x14 + 1, 14 }, { _M_UINT64_9x14 + 1, 14 },
    { _M_UINT64_9x13 + 1, 13 }, { _M_UINT64_9x13 + 1, 13 }, { _M_UINT64_9x13 + 1, 13 },
    { _M_UINT64_9x12 + 1, 12 }, { _M_UINT64_9x12 + 1, 12 }, { _M_UINT64_9x12 + 1, 12 }, { _M_UINT64_9x12 + 1, 12 },
    { _M_UINT64_9x11 + 1, 11 }, { _M_UINT64_9x11 + 1, 11 }, { _M_UINT64_9x11 + 1, 11 },
    { _M_UINT64_9x10 + 1, 10 }, { _M_UINT64_9x10 + 1, 10 }, { _M_UINT64_9x10 + 1, 10 },
    { _M_UINT64_9x09 + 1, 9 }, { _M_UINT64_9x09 + 1, 9 }, { _M_UINT64_9x09 + 1, 9 }, { _M_UINT64_9x09 + 1, 9 },
    { _M_UINT64_9x08 + 1, 8 }, { _M_UINT64_9x08 + 1, 8 }, { _M_UINT64_9x08 + 1, 8 },
    { _M_UINT64_9x07 + 1, 7 }, { _M_UINT64_9x07 + 1, 7 }, { _M_UINT64_9x07 + 1, 7 },
    { _M_UINT64_9x06 + 1, 6 }, { _M_UINT64_9x06 + 1, 6 }, { _M_UINT64_9x06 + 1, 6 }, { _M_UINT64_9x06 + 1, 6 },
    { _M_UINT64_9x05 + 1, 5 }, { _M_UINT64_9x05 + 1, 5 }, { _M_UINT64_9x05 + 1, 5 },
    { _M_UINT64_9x04 + 1, 4 }, { _M_UINT64_9x04 + 1, 4 }, { _M_UINT64_9x04 + 1, 4 },
    { _M_UINT64_9x03 + 1, 3 }, { _M_UINT64_9x03 + 1, 3 }, { _M_UINT64_9x03 + 1, 3 }, { _M_UINT64_9x03 + 1, 3 },
    { _M_UINT64_9x02 + 1, 2 }, { _M_UINT64_9x02 + 1, 2 }, { _M_UINT64_9x02 + 1, 2 },
    { _M_UINT64_9x01 + 1, 1 }, { _M_UINT64_9x01 + 1, 1 }, { _M_UINT64_9x01 + 1, 1 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }};
#endif

//------------------------------------------------------------------------------

// 0-9 = 0x00-0x09
// . = 0x0A
// , = 0x0B
const BYTE _I_DEC_TableDec[256] = {
//     0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F
//  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----  ----
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 0
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 1
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x0B, 0xFF, 0x0A, 0xFF,  // 2
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 3
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 4
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 5
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 6
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 7
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 8
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // 9
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // A
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // B
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // C
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // D
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,  // E
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // F

//------------------------------------------------------------------------------

UINTN EFIAPI _F_S32_ToStrA(CHAR8 * Out, UINTN Count, SINT32 In)
{
    CHAR8         *i_OEnd    = ((Out + Count) - 1);
    UINT32         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U32_DecDigits(i_Num);
    const UINTN    i_Len     = i_Digits + (In < 0);

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
        i_Digits--;
      }

    if (In < 0)
    {
        const CHAR8 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (Out < i_OEnd)
            *Out = i_Char;
        Out++;
    }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_S32_ToStrW(CHAR16 * Out, UINTN Count, SINT32 In)
{
    CHAR16        *i_OEnd    = ((Out + Count) - 1);
    UINT32         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U32_DecDigits(i_Num);
    const UINTN    i_Len     = i_Digits + (In < 0);

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
        i_Digits--;
      }

    if (In < 0)
    {
        const CHAR8 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (Out < i_OEnd)
            *Out = i_Char;
        Out++;
    }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_S64_ToStrA(CHAR8 * Out, UINTN Count, SINT64 In)
{
    CHAR8         *i_OEnd    = ((Out + Count) - 1);
    UINT64         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U64_DecDigits(i_Num);
    const UINTN    i_Len     = i_Digits + (In < 0);

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
        i_Digits--;
      }

    if (In < 0)
    {
        const CHAR8 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (Out < i_OEnd)
            *Out = i_Char;
        Out++;
    }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_S64_ToStrW(CHAR16 * Out, UINTN Count, SINT64 In)
{
    CHAR16        *i_OEnd    = ((Out + Count) - 1);
    UINT64         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U64_DecDigits(i_Num);
    const UINTN    i_Len     = i_Digits + (In < 0);

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
        i_Digits--;
      }

    if (In < 0)
    {
        const CHAR8 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (Out < i_OEnd)
            *Out = i_Char;
        Out++;
    }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_U32_ToStrA(CHAR8 * Out, UINTN Count, UINT32 In)
{
    CHAR8         *i_OEnd    = ((Out + Count) - 1);
    UINTN          i_Digits  = _F_U32_DecDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_U32_ToStrW(CHAR16 * Out, UINTN Count, UINT32 In)
{
    CHAR16        *i_OEnd    = ((Out + Count) - 1);
    UINTN          i_Digits  = _F_U32_DecDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_U64_ToStrA(CHAR8 * Out, UINTN Count, UINT64 In)
{
    CHAR8         *i_OEnd    = ((Out + Count) - 1);
    UINTN          i_Digits  = _F_U64_DecDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

UINTN EFIAPI _F_U64_ToStrW(CHAR16 * Out, UINTN Count, UINT64 In)
{
    CHAR16        *i_OEnd    = ((Out + Count) - 1);
    UINTN          i_Digits  = _F_U64_DecDigits(In);
    const UINTN    i_Len     = i_Digits;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR8)(In % 10);
        i_Out--;
        In /= 10;
        i_Digits--;
      }

    if (i_OLast < i_OEnd)
        *i_OLast = 0;
    else
        *i_OEnd = 0;

    return i_Len;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_S32_FromStrA(SINT32 * Out, const CHAR8 * In, BOOLEAN Ign)
{
    BOOLEAN i_Neg = FALSE;
    const CHAR8 * i_In = In;
    UINT32 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        const BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (!Ign)
        {
            *Out = (i_Neg) ? (i_Out * -1) : i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return i_In - In;
}

SINTN EFIAPI _F_S32_FromStrW(SINT32 * Out, const CHAR16 * In, BOOLEAN Ign)
{
    BOOLEAN i_Neg = FALSE;
    const CHAR16 * i_In = In;
    UINT32 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        const BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (!Ign)
        {
            *Out = (i_Neg) ? (i_Out * -1) : i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return i_In - In;
}

SINTN EFIAPI _F_S64_FromStrA(SINT64 * Out, const CHAR8 * In, BOOLEAN Ign)
{
    BOOLEAN i_Neg = FALSE;
    const CHAR8 * i_In = In;
    UINT64 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        const BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (!Ign)
        {
            *Out = (i_Neg) ? (i_Out * -1) : i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return i_In - In;
}

SINTN EFIAPI _F_S64_FromStrW(SINT64 * Out, const CHAR16 * In, BOOLEAN Ign)
{
    BOOLEAN i_Neg = FALSE;
    const CHAR16 * i_In = In;
    UINT64 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        const BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (!Ign)
        {
            *Out = (i_Neg) ? (i_Out * -1) : i_Out;
            return ((i_In - In) + 1) * -1;
        }

        i_In++;
    }

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return i_In - In;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_U32_FromStrA(UINT32 * Out, const CHAR8 * In, BOOLEAN Ign)
{
    const CHAR8 * i_In = In;
    UINT32 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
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

SINTN EFIAPI _F_U32_FromStrW(UINT32 * Out, const CHAR16 * In, BOOLEAN Ign)
{
    const CHAR16 * i_In = In;
    UINT32 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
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

SINTN EFIAPI _F_U64_FromStrA(UINT64 * Out, const CHAR8 * In, BOOLEAN Ign)
{
    const CHAR8 * i_In = In;
    UINT64 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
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

SINTN EFIAPI _F_U64_FromStrW(UINT64 * Out, const CHAR16 * In, BOOLEAN Ign)
{
    const CHAR16 * i_In = In;
    UINT64 i_Out = 0;

    while (*i_In)
    {
        const BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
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

SINTN EFIAPI _F_S32S_FromStrA(SINT32 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    BOOLEAN i_Neg = FALSE;
    const CHAR8 * i_In = In;
    SINT32 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

SINTN EFIAPI _F_S32S_FromStrW(SINT32 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    BOOLEAN i_Neg = FALSE;
    const CHAR16 * i_In = In;
    SINT32 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

SINTN EFIAPI _F_S64S_FromStrA(SINT64 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    BOOLEAN i_Neg = FALSE;
    const CHAR8 * i_In = In;
    SINT64 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

SINTN EFIAPI _F_S64S_FromStrW(SINT64 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    BOOLEAN i_Neg = FALSE;
    const CHAR16 * i_In = In;
    SINT64 i_Out = 0;

    switch (*i_In)
    {
        case 0x2D: // '-'
            i_Neg = TRUE;
        case 0x2B: // '+'
            i_In++;
            break;
        default:
            break;
    }

    while (*i_In)
    {
        BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = (i_Neg) ? (i_Out * -1) : i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_U32S_FromStrA(UINT32 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    const CHAR8 * i_In = In;
    UINT32 i_Out = 0;

    while (*i_In)
    {
        BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

SINTN EFIAPI _F_U32S_FromStrW(UINT32 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    const CHAR16 * i_In = In;
    UINT32 i_Out = 0;

    while (*i_In)
    {
        BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

SINTN EFIAPI _F_U64S_FromStrA(UINT64 * Out, const CHAR8 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    const CHAR8 * i_In = In;
    UINT64 i_Out = 0;

    while (*i_In)
    {
        BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = _I_DEC_TableDec[*((UCHAR8 *)i_In)];

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

SINTN EFIAPI _F_U64S_FromStrW(UINT64 * Out, const CHAR16 * In, UINTN Scale, BOOLEAN Ign)
{
    BOOLEAN i_Err = FALSE;
    const CHAR16 * i_In = In;
    UINT64 i_Out = 0;

    while (*i_In)
    {
        BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

        if (i_Dec < 10)
        {
            i_Out *= 10;
            i_Out += i_Dec;
        }
        else if (i_Dec == 0x0A)
        {
            i_In++;
            break;
        }
        else if (!Ign)
        {
            i_Err = TRUE;
            break;
        }

        i_In++;
    }

    if (!i_Err)
    {
        while (*i_In)
        {
            BYTE i_Dec = (*i_In < 256) ? _I_DEC_TableDec[*i_In] : 0xFF;

            if (i_Dec < 10)
            {
                if (Scale > 0)
                {
                    Scale--;
                    i_Out *= 10;
                    i_Out += i_Dec;
                }
            }
            else if (!Ign)
            {
                i_Err = TRUE;
                break;
            }

            i_In++;
        }
    }

    for (; Scale > 0; Scale--)
        i_Out *= 10;

    *Out = i_Out;
    return (!i_Err) ? (i_In - In) : ((i_In - In) + 1) * -1;
}

//------------------------------------------------------------------------------
