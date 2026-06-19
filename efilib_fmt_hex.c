//------------------------------------------------------------------------------
// @file
// EFILIB - Helpers for Formating Integer to ANSI/UCS-2 Hexadecimal String
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_fmt_hex.h"
//------------------------------------------------------------------------------
#include <efilib_hex.h>
//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_U32toHexA(CHAR8 *Out, UINTN Count, UINT32 In, BOOLEAN Upper, _S_FMT_Str *Fmt)
{
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINT32         i_Num     = In;
    UINTN          i_Digits  = _F_U32_HexDigits(i_Num);
    const CHAR8    i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out--;
        i_Num >>= 4;
        i_Digits--;
      }

    while (Out <= i_Out)
    {
        if (i_Out < i_OEnd)
            *i_Out = i_Fill;
        i_Out--;
    }

    return i_Len;
  }

UINTN EFIAPI _F_FMT_U32toHexW(CHAR16 *Out, UINTN Count, UINT32 In, BOOLEAN Upper, _S_FMT_Str *Fmt)
{
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINT32         i_Num     = In;
    UINTN          i_Digits  = _F_U32_HexDigits(i_Num);
    const CHAR8    i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out--;
        i_Num >>= 4;
        i_Digits--;
      }

    while (Out <= i_Out)
    {
        if (i_Out < i_OEnd)
            *i_Out = i_Fill;
        i_Out--;
    }

    return i_Len;
  }

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_U64toHexA(CHAR8 *Out, UINTN Count, UINT64 In, BOOLEAN Upper, _S_FMT_Str *Fmt)
{
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINT64         i_Num     = In;
    UINTN          i_Digits  = _F_U64_HexDigits(i_Num);
    const CHAR8    i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR8 *i_OLast = Out + i_Len;
    CHAR8 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out--;
        i_Num >>= 4;
        i_Digits--;
      }

    while (Out <= i_Out)
    {
        if (i_Out < i_OEnd)
            *i_Out = i_Fill;
        i_Out--;
    }

    return i_Len;
  }

UINTN EFIAPI _F_FMT_U64toHexW(CHAR16 *Out, UINTN Count, UINT64 In, BOOLEAN Upper, _S_FMT_Str *Fmt)
{
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;
    UINT64         i_Num     = In;
    UINTN          i_Digits  = _F_U64_HexDigits(i_Num);
    const CHAR8    i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out--;
        i_Num >>= 4;
        i_Digits--;
      }

    while (Out <= i_Out)
    {
        if (i_Out < i_OEnd)
            *i_Out = i_Fill;
        i_Out--;
    }

    return i_Len;
  }

//------------------------------------------------------------------------------
