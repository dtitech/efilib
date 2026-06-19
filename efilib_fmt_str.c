//------------------------------------------------------------------------------
// @file
// EFILIB - Format ANSI/UCS-2 String to ANSI/UCS-2 String
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_fmt_str.h"
//------------------------------------------------------------------------------
#include <efilib_str.h>
//------------------------------------------------------------------------------

const CHAR8  * _I_FMT_NullStrA = "NIL";
const CHAR16 * _I_FMT_NullStrW = L"NIL";

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_ChrAtoA(CHAR8 *Out, UINTN Count, const CHAR8 In, _S_FMT_Str *Fmt)
{
    CHAR8         *i_Out     = Out;
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINTN          i_PadCnt  = (Fmt->s_Width > 1) ? Fmt->s_Width - 1 : 0;

    if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
    {
        while (i_PadCnt)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x20;
            i_Out++;
            i_PadCnt--;
        }
    }

    if (i_Out < i_OEnd)
        *i_Out = In;
    i_Out++;

    while (i_PadCnt)
    {
        if (i_Out < i_OEnd)
            *i_Out = 0x20;
        i_Out++;
        i_PadCnt--;
    }

    return (i_Out - Out);
}

UINTN EFIAPI _F_FMT_ChrWtoW(CHAR16 *Out, UINTN Count, const CHAR16 In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_Out     = Out;
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    UINTN          i_PadCnt  = (Fmt->s_Width > 1) ? Fmt->s_Width - 1 : 0;

    if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
    {
        while (i_PadCnt)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x20;
            i_Out++;
            i_PadCnt--;
        }
    }

    if (i_Out < i_OEnd)
        *i_Out = In;
    i_Out++;

    while (i_PadCnt)
    {
        if (i_Out < i_OEnd)
            *i_Out = 0x20;
        i_Out++;
        i_PadCnt--;
    }

    return (i_Out - Out);
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_StrUtoU(CHAR8 * Out, UINTN Count, const CHAR8 * In, _S_FMT_Str * Fmt)
{
    CHAR8         *i_Out     = Out;
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_In      = (In != NULL) ? In : _I_FMT_NullStrA;
    UINTN          i_InLen   = _F_StrLenU(i_In);
    UINTN          i_PadCnt  = (Fmt->s_Width > i_InLen) ? Fmt->s_Width - i_InLen : 0;

    if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
    {
        while (i_PadCnt)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x20;
            i_Out++;
            i_PadCnt--;
        }
    }

    while (*i_In != 0)
    {
        if (i_Out < i_OEnd)
            *i_Out = *i_In;
        i_In++;
        i_Out++;
    }

    while (i_PadCnt)
    {
        if (i_Out < i_OEnd)
            *i_Out = 0x20;
        i_Out++;
        i_PadCnt--;
    }

    return (i_Out - Out);
}

UINTN EFIAPI _F_FMT_StrUtoW(CHAR16 *Out, UINTN Count, const CHAR8 *In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_Out     = Out;
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_In      = (In != NULL) ? In : _I_FMT_NullStrA;
    UINTN          i_InLen   = _F_StrLenU(i_In);
    UINTN          i_PadCnt  = (Fmt->s_Width > i_InLen) ? Fmt->s_Width - i_InLen : 0;

    if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
    {
        while (i_PadCnt)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x20;
            i_Out++;
            i_PadCnt--;
        }
    }

    while (*i_In != 0)
    {
        if (*((BYTE *)i_In) < 0x80)
        {
            if (i_Out < i_OEnd)
                *i_Out = *i_In;
            i_In++;
        }
        else if (i_Out < i_OEnd)
            i_In += _F_CharU2W(i_Out, i_In);
        else
            i_In += _F_CharULen(i_In);
        i_Out++;
    }

    while (i_PadCnt)
    {
        if (i_Out < i_OEnd)
            *i_Out = 0x20;
        i_Out++;
        i_PadCnt--;
    }

    return (i_Out - Out);
}

UINTN EFIAPI _F_FMT_StrWtoU(CHAR8 *Out, UINTN Count, const CHAR16 *In, _S_FMT_Str *Fmt)
{
    CHAR8         *i_Out     = Out;
    CHAR8         *i_OEnd    = i_Out ? ((i_Out + Count) - 1) : i_Out;
    const CHAR16  *i_In      = (In != NULL) ? In : _I_FMT_NullStrW;
    UINTN          i_InLen   = _F_StrLenW(i_In);
    UINTN          i_PadCnt  = (Fmt->s_Width > i_InLen) ? Fmt->s_Width - i_InLen : 0;

    if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
    {
        while (i_PadCnt)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x20;
            i_Out++;
            i_PadCnt--;
        }
    }

    while (*i_In != 0)
    {
        if (*i_In < 0x80)
        {
            if (i_Out < i_OEnd)
                *i_Out = (CHAR8)*i_In;
            i_Out++;
        }
        else
            i_Out += _F_CharW2U(i_Out, *i_In, (i_OEnd > i_Out) ? i_OEnd - i_Out : 0);
        i_In++;
    }

    while (i_PadCnt)
    {
        if (i_Out < i_OEnd)
            *i_Out = 0x20;
        i_Out++;
        i_PadCnt--;
    }

    return (i_Out - Out);
}

UINTN EFIAPI _F_FMT_StrWtoW(CHAR16 *Out, UINTN Count, const CHAR16 *In, _S_FMT_Str *Fmt)
{
    CHAR16        *i_Out     = Out;
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR16  *i_In      = (In != NULL) ? In : _I_FMT_NullStrW;
    UINTN          i_InLen   = _F_StrLenW(i_In);
    UINTN          i_PadCnt  = (Fmt->s_Width > i_InLen) ? Fmt->s_Width - i_InLen : 0;

    if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
    {
        while (i_PadCnt)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x20;
            i_Out++;
            i_PadCnt--;
        }
    }

    while (*i_In != 0)
    {
        if (i_Out < i_OEnd)
            *i_Out = *i_In;
        i_In++;
        i_Out++;
    }

    while (i_PadCnt)
    {
        if (i_Out < i_OEnd)
            *i_Out = 0x20;
        i_Out++;
        i_PadCnt--;
    }

    return (i_Out - Out);
}

//------------------------------------------------------------------------------
