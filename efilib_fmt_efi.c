//------------------------------------------------------------------------------
// @file
// EFILIB - Helpers for Formating EFI specific items
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_fmt_efi.h"
//------------------------------------------------------------------------------
#include <efilib_hex.h>
#include <efilib_str.h>
#include <efilib_status.h>
#include <efilib_devpath.h>
#include <efilib_fmt_dec.h>
#include <efilib_fmt_hex.h>
#include <efilib_fmt_str.h>
//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_EFI_GuidA(CHAR8 *Out, UINTN Count, const EFI_GUID * In, BOOLEAN Upper)
{
    CHAR8         *i_Out     = Out;
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;

    if ((Out == NULL) || (Count == 0))
        return 36;

    for (UINTN i_Pos = 0; i_Pos < 3; i_Pos++)
    {
        UINTN i_Num;
        UINTN i_Digits;

        switch (i_Pos)
        {
            case 0:
                i_Num = In->Data1;
                i_Digits = 8;
                break;
            case 1:
                i_Num = In->Data2;
                i_Digits = 4;
                break;
            case 2:
                i_Num = In->Data3;
                i_Digits = 4;
                break;
        }

        i_Out += i_Digits;
        CHAR8 * i_COut = i_Out;
        while (i_Digits > 0)
          {
            i_COut--;
            if (i_COut < i_OEnd)
                *i_COut = i_Enc[i_Num & 0x0F];
            i_Num >>= 4;
            i_Digits--;
          }

        if (i_Out < i_OEnd)
            *i_Out = 0x2D; // '-'
        else
            return 36;
        i_Out++;
    }

    for (UINTN i_Pos = 0; i_Pos < 8; i_Pos++)
    {
        UINTN i_Num = In->Data4[i_Pos];

        if (i_Out < i_OEnd)
            *i_Out = i_Enc[(i_Num >> 4) & 0x0F];
        i_Out++;
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out++;

        if (i_Pos == 1)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x2D; // '-'
            i_Out++;
        }

        if (i_Out >= i_OEnd)
            return 36;
    }

    return 36;
}

UINTN EFIAPI _F_FMT_EFI_GuidW(CHAR16 *Out, UINTN Count, const EFI_GUID * In, BOOLEAN Upper)
{
    CHAR16        *i_Out     = Out;
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;
    const CHAR8   *i_Enc     = (Upper) ? _I_HEX_EncUpper : _I_HEX_EncLower;

    if ((Out == NULL) || (Count == 0))
        return 36;

    for (UINTN i_Pos = 0; i_Pos < 3; i_Pos++)
    {
        UINTN i_Num;
        UINTN i_Digits;

        switch (i_Pos)
        {
            case 0:
                i_Num = In->Data1;
                i_Digits = 8;
                break;
            case 1:
                i_Num = In->Data2;
                i_Digits = 4;
                break;
            case 2:
                i_Num = In->Data3;
                i_Digits = 4;
                break;
        }

        i_Out += i_Digits;
        CHAR16 * i_COut = i_Out;
        while (i_Digits > 0)
          {
            i_COut--;
            if (i_COut < i_OEnd)
                *i_COut = i_Enc[i_Num & 0x0F];
            i_Num >>= 4;
            i_Digits--;
          }

        if (i_Out < i_OEnd)
            *i_Out = 0x2D; // '-'
        else
            return 36;
        i_Out++;
    }

    for (UINTN i_Pos = 0; i_Pos < 8; i_Pos++)
    {
        UINTN i_Num = In->Data4[i_Pos];

        if (i_Out < i_OEnd)
            *i_Out = i_Enc[(i_Num >> 4) & 0x0F];
        i_Out++;
        if (i_Out < i_OEnd)
            *i_Out = i_Enc[i_Num & 0x0F];
        i_Out++;

        if (i_Pos == 1)
        {
            if (i_Out < i_OEnd)
                *i_Out = 0x2D; // '-'
            i_Out++;
        }

        if (i_Out >= i_OEnd)
            return 36;
    }

    return 36;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_EFI_TimeA(CHAR8 *Out, UINTN Count, const EFI_TIME * In)
{
    CHAR8         *i_Out     = Out;
    CHAR8         *i_OEnd    = Out ? ((Out + Count) - 1) : Out;

    if ((Out == NULL) || (Count == 0))
        return 16;

    for (UINTN i_Pos = 0; i_Pos < 5; i_Pos++)
    {
        BYTE i_Sep = 0;
        UINTN i_Num;
        UINTN i_Digits;

        switch (i_Pos)
        {
            case 0:
                i_Sep = 0x2F; // '/'
                i_Num = In->Month;
                i_Digits = 2;
                break;
            case 1:
                i_Sep = 0x2F; // '/'
                i_Num = In->Day;
                i_Digits = 2;
                break;
            case 2:
                i_Sep = 0x20; // ' '
                i_Num = In->Year;
                i_Digits = 4;
                break;
            case 3:
                i_Sep = 0x3A; // ':'
                i_Num = In->Hour;
                i_Digits = 2;
                break;
            case 4:
                i_Sep = 0;
                i_Num = In->Minute;
                i_Digits = 2;
                break;
        }

        i_Out += i_Digits;
        CHAR8 * i_COut = i_Out;
        while (i_Digits > 0)
          {
            i_COut--;
            if (i_COut < i_OEnd)
                *i_COut = 0x30 + (CHAR8)(i_Num % 10);
            i_Num /= 10;
            i_Digits--;
          }

        if (i_Sep != 0)
        {
            if (i_Out < i_OEnd)
                *i_Out = i_Sep;
            else
                return 16;
            i_Out++;
        }
    }

    return 16;
}

UINTN EFIAPI _F_FMT_EFI_TimeW(CHAR16 *Out, UINTN Count, const EFI_TIME * In)
{
    CHAR16        *i_Out     = Out;
    CHAR16        *i_OEnd    = Out ? ((Out + Count) - 1) : Out;

    if ((Out == NULL) || (Count == 0))
        return 16;

    for (UINTN i_Pos = 0; i_Pos < 5; i_Pos++)
    {
        BYTE i_Sep = 0;
        UINTN i_Num;
        UINTN i_Digits;

        switch (i_Pos)
        {
            case 0:
                i_Sep = 0x2F; // '/'
                i_Num = In->Month;
                i_Digits = 2;
                break;
            case 1:
                i_Sep = 0x2F; // '/'
                i_Num = In->Day;
                i_Digits = 2;
                break;
            case 2:
                i_Sep = 0x20; // ' '
                i_Num = In->Year;
                i_Digits = 4;
                break;
            case 3:
                i_Sep = 0x3A; // ':'
                i_Num = In->Hour;
                i_Digits = 2;
                break;
            case 4:
                i_Sep = 0;
                i_Num = In->Minute;
                i_Digits = 2;
                break;
        }

        i_Out += i_Digits;
        CHAR16 * i_COut = i_Out;
        while (i_Digits > 0)
          {
            i_COut--;
            if (i_COut < i_OEnd)
                *i_COut = 0x30 + (CHAR8)(i_Num % 10);
            i_Num /= 10;
            i_Digits--;
          }

        if (i_Sep != 0)
        {
            if (i_Out < i_OEnd)
                *i_Out = i_Sep;
            else
                return 16;
            i_Out++;
        }
    }

    return 16;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_EFI_StatusTA(CHAR8 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt)
{
    return _F_FMT_StrUtoU(Out, Count, _F_EFI_StatusToStrTA(In), Fmt);
}

UINTN EFIAPI _F_FMT_EFI_StatusTW(CHAR16 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt)
{
    return _F_FMT_StrUtoW(Out, Count, _F_EFI_StatusToStrTA(In), Fmt);
}

UINTN EFIAPI _F_FMT_EFI_StatusHA(CHAR8 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt)
{
    return _F_FMT_StrUtoU(Out, Count, _F_EFI_StatusToStrHA(In), Fmt);
}

UINTN EFIAPI _F_FMT_EFI_StatusHW(CHAR16 *Out, UINTN Count, const EFI_STATUS In, _S_FMT_Str *Fmt)
{
    return _F_FMT_StrUtoW(Out, Count, _F_EFI_StatusToStrHA(In), Fmt);
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_EFI_DevicePathU(CHAR8 *Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * In)
{
    SINTN i_Ret = _F_DEVPATH_ToTextU(Out, Count, In, TRUE, TRUE);
    if (i_Ret >= 0)
        return i_Ret;

    _S_FMT_Str i_Fmt;
    memset(&i_Fmt, 0, sizeof(_S_FMT_Str));

    return _F_FMT_StrUtoU(Out, Count, "INVALID PATH", &i_Fmt);
}

UINTN EFIAPI _F_FMT_EFI_DevicePathW(CHAR16 *Out, UINTN Count, const EFI_DEVICE_PATH_PROTOCOL * In)
{
    SINTN i_Ret = _F_DEVPATH_ToTextW(Out, Count, In, TRUE, TRUE);
    if (i_Ret >= 0)
        return i_Ret;

    _S_FMT_Str i_Fmt;
    memset(&i_Fmt, 0, sizeof(_S_FMT_Str));

    return _F_FMT_StrUtoW(Out, Count, "INVALID PATH", &i_Fmt);
}

//------------------------------------------------------------------------------
