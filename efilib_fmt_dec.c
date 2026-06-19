//------------------------------------------------------------------------------
// @file
// EFILIB - Helpers for Formating Integer to ANSI/UCS-2 Decimal String
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_fmt_dec.h"
//------------------------------------------------------------------------------
#include <efilib_dec.h>
//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_S32toDecA(CHAR8 *Out, UINTN Count, SINT32 In, _S_FMT_Str *Fmt)
{
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT32         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U32_DecDigits(i_Num);
    const UINT8    i_Sign    = _M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Sign) ? 1 : (In < 0);
    const CHAR8    i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits + i_Sign;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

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

    if (i_Sign)
    {
        const CHAR8 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (i_Fill != 0x30)
        {
            if (i_Out < i_OEnd)
                *i_Out = i_Char;
            i_Out--;
        }
        else
        {
            if (Out < i_OEnd)
                *Out = i_Char;
            Out++;
        }
    }

    while (Out <= i_Out)
    {
        if (i_Out < i_OEnd)
            *i_Out = i_Fill;
        i_Out--;
    }

    return i_Len;
}

UINTN EFIAPI _F_FMT_S32toDecW(CHAR16 *Out, UINTN Count, SINT32 In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT32         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U32_DecDigits(i_Num);
    const UINT8    i_Sign    = _M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Sign) ? 1 : (In < 0);
    const CHAR16   i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits + i_Sign;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR16)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
        i_Digits--;
      }

    if (i_Sign)
    {
        const CHAR16 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (i_Fill != 0x30)
        {
            if (i_Out < i_OEnd)
                *i_Out = i_Char;
            i_Out--;
        }
        else
        {
            if (Out < i_OEnd)
                *Out = i_Char;
            Out++;
        }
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

UINTN EFIAPI _F_FMT_S64toDecA(CHAR8 *Out, UINTN Count, SINT64 In, _S_FMT_Str *Fmt)
{
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT64         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U64_DecDigits(i_Num);
    const UINT8    i_Sign    = _M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Sign) ? 1 : (In < 0);
    const UCHAR8   i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits + i_Sign;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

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

    if (i_Sign)
    {
        const CHAR8 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (i_Fill != 0x30)
        {
            if (i_Out < i_OEnd)
                *i_Out = i_Char;
            i_Out--;
        }
        else
        {
            if (Out < i_OEnd)
                *Out = i_Char;
            Out++;
        }
    }

    while (Out <= i_Out)
    {
        if (i_Out < i_OEnd)
            *i_Out = i_Fill;
        i_Out--;
    }

    return i_Len;
}

UINTN EFIAPI _F_FMT_S64toDecW(CHAR16 *Out, UINTN Count, SINT64 In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT64         i_Num     = (In < 0) ? -In : In;
    UINTN          i_Digits  = _F_U64_DecDigits(i_Num);
    const UINT8    i_Sign    = _M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Sign) ? 1 : (In < 0);
    const CHAR16   i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
    UINTN          i_Len     = i_Digits + i_Sign;

    if (Fmt->s_Width > i_Len)
        i_Len = Fmt->s_Width;

    if ((Out == NULL) || (Count == 0))
        return i_Len;

    CHAR16 *i_OLast = Out + i_Len;
    CHAR16 *i_Out = i_OLast - 1;

    while (i_Digits > 0)
      {
        if (i_Out < i_OEnd)
            *i_Out = 0x30 + (CHAR16)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
        i_Digits--;
      }

    if (i_Sign)
    {
        const CHAR16 i_Char = (In < 0) ? 0x2D : 0x2B;
        if (i_Fill != 0x30)
        {
            if (i_Out < i_OEnd)
                *i_Out = i_Char;
            i_Out--;
        }
        else
        {
            if (Out < i_OEnd)
                *Out = i_Char;
            Out++;
        }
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

UINTN EFIAPI _F_FMT_U32toDecA(CHAR8 *Out, UINTN Count, UINT32 In, _S_FMT_Str *Fmt)
{
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT32         i_Num     = In;
    UINTN          i_Digits  = _F_U32_DecDigits(i_Num);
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
            *i_Out = 0x30 + (CHAR8)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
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

UINTN EFIAPI _F_FMT_U32toDecW(CHAR16 *Out, UINTN Count, UINT32 In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT32         i_Num     = In;
    UINTN          i_Digits  = _F_U32_DecDigits(i_Num);
    const UCHAR8   i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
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
            *i_Out = 0x30 + (CHAR16)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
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

UINTN EFIAPI _F_FMT_U64toDecA(CHAR8 *Out, UINTN Count, UINT64 In, _S_FMT_Str *Fmt)
{
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT64         i_Num     = In;
    UINTN          i_Digits  = _F_U64_DecDigits(i_Num);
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
            *i_Out = 0x30 + (CHAR8)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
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

UINTN EFIAPI _F_FMT_U64toDecW(CHAR16 *Out, UINTN Count, UINT64 In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINT64         i_Num     = In;
    UINTN          i_Digits  = _F_U64_DecDigits(i_Num);
    const UCHAR8   i_Fill    = (Fmt->s_Fill == 0) ? 0x20 : Fmt->s_Fill;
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
            *i_Out = 0x30 + (CHAR16)(i_Num % 10);
        i_Out--;
        i_Num /= 10;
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
