//------------------------------------------------------------------------------
// @file
// EFILIB - ANSI/UCS-2 String formating functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_fmt.h"
//------------------------------------------------------------------------------
#include <efilib_mem.h>
#include <efilib_str.h>
#include <efilib_fmt_dec.h>
#include <efilib_fmt_hex.h>
#include <efilib_fmt_str.h>
#include <efilib_fmt_efi.h>
//------------------------------------------------------------------------------

BYTE _I_FMT_TypeMap[128] = {
//     0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 0
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 1
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 2
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 3
    0x00, 0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 4
    0x06, 0x00, 0x0A, 0x03, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 5
    0x00, 0x02, 0x00, 0x01, 0x04, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 6
    0x06, 0x00, 0x0A, 0x03, 0x09, 0x05, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 7
};

//------------------------------------------------------------------------------

static SINTN EFIAPI _F_FMT_OptA(const UCHAR8 *In, const UINTN Count, _S_FMT_Str *Fmt)
{
    const UCHAR8 *i_End = In + Count;

    while (In < i_End)
    {
        switch (*In)
        {
            case 0x20: // ' '
            case 0x30: // 0
                if (Fmt->s_Fill == 0)
                {
                    Fmt->s_Fill = *In;
                    In++;
                    continue;
                }
                break;
            case 0x23: // #
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Cross))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_Cross;
                    In++;
                    continue;
                }
                break;
            case 0x2B: // +
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Sign))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_Sign;
                    In++;
                    continue;
                }
                break;
            case 0x2C: // ,
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Comma))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_Comma;
                    In++;
                    continue;
                }
                break;
            case 0x2D: // -
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_LeftJustify;
                    In++;
                    continue;
                }
                break;
        }
        break;
    }

    if (In >= i_End)
        return 0;

    if (*In == 0x2A) // *
    {
        Fmt->s_Flags |= _D_FMT_StrFlag_WidthInArg;
        In++;
    }
    else do
    {
        if ((*In >= 0x30) && (*In <= 0x39)) // 0 to 9
        {
            Fmt->s_Width = (Fmt->s_Width * 10) + (*In - 0x30);
            In++;
        }
        else
            break;
    }
    while (In < i_End);

    if (In >= i_End)
        return 0;

    if (*In == 0x2E) // .
    {
        In++;

        if (In >= i_End)
            return ((SINTN)(i_End - In) + 1) * -1;

        if (*In == 0x2A) // *
        {
            Fmt->s_Flags |= _D_FMT_StrFlag_PrecisionInArg;
            In++;
        }
        else do
        {
            if ((*In >= 0x30) && (*In <= 0x39)) // 0 to 9
            {
                Fmt->s_Width = (Fmt->s_Width * 10) + (*In - 0x30);
                In++;
            }
            else
                break;
        }
        while (In < i_End);

        if (In >= i_End)
            return 0;
    }

    switch (*In)
    {
        case 0x68: // h
            Fmt->s_Type = 2;
            In++;
            if ((In < i_End) && (*In == 0x68)) // h
            {
                Fmt->s_Type = 1;
                In++;
            }
            break;
        case 0x6C: // l
            Fmt->s_Type = 3;
            In++;
            if ((In < i_End) && (*In == 0x6C)) // l
            {
                Fmt->s_Type = 4;
                In++;
            }
            break;
        case 0x7A: // z SIZE_T
            #ifdef MACHINE_32
            Fmt->s_Type = 3;
            #else
            Fmt->s_Type = 4;
            #endif
            In++;
            break;
        case 0x49: // I
            {
                UINTN i_TmpLen = 0;

                In++;
                if (In >= i_End)
                    return -1;

                do
                {
                    if ((*In >= 0x30) && (*In <= 0x39))
                    {
                        i_TmpLen = (i_TmpLen * 10) + (*In - 0x30);
                        In++;
                    }
                }
                while (In < i_End);

                switch (i_TmpLen)
                {
                    case (sizeof(UINT8) * 8):
                        Fmt->s_Type = 1;
                        break;
                    case (sizeof(UINT16) * 8):
                        Fmt->s_Type = 2;
                        break;
                    case (sizeof(UINT32) * 8):
                        Fmt->s_Type = 3;
                        break;
                    case (sizeof(UINT64) * 8):
                        Fmt->s_Type = 4;
                        break;
                    default:
                        return ((SINTN)(i_End - In) + 1) * -1;
                }
            }
            break;
    }

    if (In >= i_End)
        return 0;
    return ((SINTN)(i_End - In) + 1) * -1;
}

static SINTN EFIAPI _F_FMT_OptW(const CHAR16 *In, const UINTN Count, _S_FMT_Str *Fmt)
{
    const CHAR16 *i_End = In + Count;

    while (In < i_End)
    {
        switch (*In)
        {
            case 0x20: // ' '
            case 0x30: // 0
                if (Fmt->s_Fill == 0)
                {
                    Fmt->s_Fill = (CHAR8)*In;
                    In++;
                    continue;
                }
                break;
            case 0x23: // #
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Cross))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_Cross;
                    In++;
                    continue;
                }
                break;
            case 0x2B: // +
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Sign))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_Sign;
                    In++;
                    continue;
                }
                break;
            case 0x2C: // ,
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_Comma))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_Comma;
                    In++;
                    continue;
                }
                break;
            case 0x2D: // -
                if (!_M_IsBitSet(Fmt->s_Flags, _D_FMT_StrFlag_LeftJustify))
                {
                    Fmt->s_Flags |= _D_FMT_StrFlag_LeftJustify;
                    In++;
                    continue;
                }
                break;
        }
        break;
    }

    if (In >= i_End)
        return 0;

    if (*In == 0x2A) // *
    {
        Fmt->s_Flags |= _D_FMT_StrFlag_WidthInArg;
        In++;
    }
    else do
    {
        if ((*In >= 0x30) && (*In <= 0x39)) // 0 to 9
        {
            Fmt->s_Width = (Fmt->s_Width * 10) + (*In - 0x30);
            In++;
        }
        else
            break;
    }
    while (In < i_End);

    if (In >= i_End)
        return 0;

    if (*In == 0x2E) // .
    {
        In++;

        if (In >= i_End)
            return ((SINTN)(i_End - In) + 1) * -1;

        if (*In == 0x2A) // *
        {
            Fmt->s_Flags |= _D_FMT_StrFlag_PrecisionInArg;
            In++;
        }
        else do
        {
            if ((*In >= 0x30) && (*In <= 0x39)) // 0 to 9
            {
                Fmt->s_Width = (Fmt->s_Width * 10) + (*In - 0x30);
                In++;
            }
            else
                break;
        }
        while (In < i_End);

        if (In >= i_End)
            return 0;
    }

    switch (*In)
    {
        case 0x68: // h
            Fmt->s_Type = 2;
            In++;
            if ((In < i_End) && (*In == 0x68)) // h
            {
                Fmt->s_Type = 1;
                In++;
            }
            break;
        case 0x6C: // l
            Fmt->s_Type = 3;
            In++;
            if ((In < i_End) && (*In == 0x6C)) // l
            {
                Fmt->s_Type = 4;
                In++;
            }
            break;
        case 0x7A: // z SIZE_T
            #ifdef MACHINE_32
            Fmt->s_Type = 3;
            #else
            Fmt->s_Type = 4;
            #endif
            In++;
            break;
        case 0x49: // I
            {
                UINTN i_TmpLen = 0;

                In++;
                if (In >= i_End)
                    return -1;

                do
                {
                    if ((*In >= 0x30) && (*In <= 0x39))
                    {
                        i_TmpLen = (i_TmpLen * 10) + (*In - 0x30);
                        In++;
                    }
                }
                while (In < i_End);

                switch (i_TmpLen)
                {
                    case (sizeof(UINT8) * 8):
                        Fmt->s_Type = 1;
                        break;
                    case (sizeof(UINT16) * 8):
                        Fmt->s_Type = 2;
                        break;
                    case (sizeof(UINT32) * 8):
                        Fmt->s_Type = 3;
                        break;
                    case (sizeof(UINT64) * 8):
                        Fmt->s_Type = 4;
                        break;
                    default:
                        return ((SINTN)(i_End - In) + 1) * -1;
                }
            }
            break;
    }

    if (In >= i_End)
        return 0;
    return ((SINTN)(i_End - In) + 1) * -1;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_StrFormatVA(CHAR8 *Out, UINTN Count, const CHAR8 *Format, VA_LIST VA)
{
	const UCHAR8     *i_Fmt  = (const UCHAR8 *)Format;
	CHAR8            *i_Out  = Out;
	UINTN             i_OLen = 0;

    while (*i_Fmt != 0)
    {
        while (*i_Fmt != 0)
        {
            if ((*i_Fmt != 0x25) && (*i_Fmt != 0x5C)) // Is not '%' or '\'
            {
                if (i_OLen + 1 < Count)
                {
                    *i_Out = *i_Fmt;
                    i_Out++;
                }
                i_OLen++;
                i_Fmt++;
            }
            else
                break;
        }

        if (*i_Fmt == 0x5C) // Is '\'
        {
            i_Fmt++;
            if (*i_Fmt == 0)
                return ((SINTN)(i_Fmt - (const UCHAR8 *)Format) + 1) * -1;

            if (i_OLen + 1 < Count)
            {
                *i_Out = *i_Fmt;
                i_Out++;
            }
            i_OLen++;
            i_Fmt++;
        }
        else if (*i_Fmt == 0x25) // Is '%'
        {
            UINTN i_Type = 0;

            i_Fmt++;
            if (*i_Fmt == 0)
                return ((SINTN)(i_Fmt - (const UCHAR8 *)Format) + 1) * -1;

            if (*i_Fmt == 0x25) // Is '%' again
            {
                if (i_OLen + 1 < Count)
                {
                    *i_Out = *i_Fmt;
                    i_Out++;
                }
                i_OLen++;
                i_Fmt++;
                continue;
            }

            const UCHAR8 *i_Start = i_Fmt;
            for (; *i_Fmt != 0; i_Fmt++)
            {
                i_Type = (*i_Fmt < 0x80) ? _I_FMT_TypeMap[*i_Fmt] : 0;
                if (i_Type > 0)
                    break;
            }

            if (*i_Fmt == 0)
                return ((SINTN)(i_Fmt - (const UCHAR8 *)Format) + 1) * -1;

            _S_FMT_Str i_VFmt = {0, 0, 0, 0, 0};
            if (i_Start != i_Fmt)
            {
                SINTN i_Ret = _F_FMT_OptA(i_Start, (UINTN)(i_Fmt - i_Start), &i_VFmt);
                if (i_Ret < 0)
                    return (((SINTN)(i_Start - (const UCHAR8 *)Format) + 1) * -1) + i_Ret;
            }

            if (i_VFmt.s_Flags != 0)
            {
                if (_M_IsBitSet(i_VFmt.s_Flags, _D_FMT_StrFlag_WidthInArg))
                    i_VFmt.s_Width = VA_ARG(VA, UINTN);
                if (_M_IsBitSet(i_VFmt.s_Flags, _D_FMT_StrFlag_PrecisionInArg))
                    i_VFmt.s_Precision = VA_ARG(VA, UINTN);
            }

            UINTN i_TLen = 0;
            switch (i_Type)
            {
                case _D_FMT_TypeChar:
                    i_TLen = _F_FMT_ChrAtoA(i_Out, Count - i_OLen, VA_ARG(VA, CHAR8), &i_VFmt);
                    break;
                case _D_FMT_TypeStrA:
                    i_TLen = _F_FMT_StrUtoU(i_Out, Count - i_OLen, VA_ARG(VA, CHAR8 *), &i_VFmt);
                    break;
                case _D_FMT_TypeStr:
                    if (*i_Fmt == 'S')
                        i_VFmt.s_Type = 3;

                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                        case 2:
				            i_TLen = _F_FMT_StrUtoU(i_Out, Count - i_OLen, VA_ARG(VA, CHAR8 *), &i_VFmt);
                            break;
                        case 3:
	                        i_TLen = _F_FMT_StrWtoU(i_Out, Count - i_OLen, VA_ARG(VA, CHAR16 *), &i_VFmt);
                            break;
                        default:
                            return ((SINTN)(i_Fmt - (const UCHAR8 *)Format) + 1) * -1;
                    }
                    break;
                case _D_FMT_TypeSDec:
                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                            i_TLen = _M_FMT_SNtoDecA(i_Out, Count - i_OLen, VA_ARG(VA, SINTN), &i_VFmt);
                            break;
                        case 1:
                        case 2:
                        case 3:
                            i_TLen = _M_FMT_SNtoDecA(i_Out, Count - i_OLen, VA_ARG(VA, SINT32), &i_VFmt);
                            break;
                        case 4:
                            i_TLen = _F_FMT_S64toDecA(i_Out, Count - i_OLen, VA_ARG(VA, SINT64), &i_VFmt);
                            break;
                    }
                    break;
                case _D_FMT_TypeUDec:
                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                            i_TLen = _M_FMT_UNtoDecA(i_Out, Count - i_OLen, VA_ARG(VA, UINTN), &i_VFmt);
                            break;
                        case 1:
                        case 2:
                        case 3:
                            i_TLen = _M_FMT_UNtoDecA(i_Out, Count - i_OLen, VA_ARG(VA, UINT32), &i_VFmt);
                            break;
                        case 4:
                            i_TLen = _F_FMT_U64toDecA(i_Out, Count - i_OLen, VA_ARG(VA, UINT64), &i_VFmt);
                            break;
                    }
                    break;
                case _D_FMT_TypePtr:
                    i_TLen = _M_FMT_UNtoHexA(i_Out, Count - i_OLen, (UINTN)(VA_ARG(VA, VOID *)), (*i_Fmt == 'P'), &i_VFmt);
                    break;
                case _D_FMT_TypeHex:
                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                            i_TLen = _M_FMT_UNtoHexA(i_Out, Count - i_OLen, VA_ARG(VA, UINTN), (*i_Fmt == 'X'), &i_VFmt);
                            break;
                        case 1:
                        case 2:
                        case 3:
                            i_TLen = _M_FMT_UNtoHexA(i_Out, Count - i_OLen, VA_ARG(VA, UINT32), (*i_Fmt == 'X'), &i_VFmt);
                            break;
                        case 4:
                            i_TLen = _F_FMT_U64toHexA(i_Out, Count - i_OLen, VA_ARG(VA, UINT64), (*i_Fmt == 'X'), &i_VFmt);
                            break;
                    }
                    break;
                case _D_FMT_TypeGUID:
                    i_TLen = _F_FMT_EFI_GuidA(i_Out, Count - i_OLen, VA_ARG(VA, EFI_GUID *), (*i_Fmt == 'G'));
                    break;
                case _D_FMT_TypeTime:
                    i_TLen = _F_FMT_EFI_TimeA(i_Out, Count - i_OLen, VA_ARG(VA, EFI_TIME *));
                    break;
                case _D_FMT_TypeStatus:
                    if (*i_Fmt == 'R')
                        i_TLen = _F_FMT_EFI_StatusTA(i_Out, Count - i_OLen, VA_ARG(VA, EFI_STATUS), &i_VFmt);
                    else
                        i_TLen = _F_FMT_EFI_StatusHA(i_Out, Count - i_OLen, VA_ARG(VA, EFI_STATUS), &i_VFmt);
                    break;
                case _D_FMT_TypeDevicePath:
                    i_TLen = _F_FMT_EFI_DevicePathU(i_Out, Count - i_OLen, VA_ARG(VA, EFI_DEVICE_PATH_PROTOCOL *));
                    break;
                default:
                    return ((SINTN)(i_Fmt - (const UCHAR8 *)Format) + 1) * -1;
            }

			if (i_OLen + i_TLen + 1 < Count)
			{
				i_Out += i_TLen;
				i_OLen += i_TLen;
			}
			else
            {
                i_Out = Out + ((Count > 0) ? (Count - 1) : 0);
				i_OLen += i_TLen;
            }
            i_Fmt++;
        }
        else
            break;
    }

    if (i_OLen < Count)
        *i_Out = 0;
    else if ((Out) && (Count > 0))
        Out[Count - 1] = 0;
    return i_OLen;
}

SINTN EFIAPI _F_StrFormatVW(CHAR16 *Out, UINTN Count, const CHAR16 *Format, VA_LIST VA)
{
	const CHAR16     *i_Fmt  = (const CHAR16 *)Format;
	CHAR16           *i_Out  = Out;
	UINTN             i_OLen = 0;

    while (*i_Fmt != 0)
    {
        while (*i_Fmt != 0)
        {
            if ((*i_Fmt != 0x25) && (*i_Fmt != 0x5C)) // Is not '%' or '\'
            {
                if (i_OLen + 1 < Count)
                {
                    *i_Out = *i_Fmt;
                    i_Out++;
                }
                i_OLen++;
                i_Fmt++;
            }
            else
                break;
        }

        if (*i_Fmt == 0x5C) // Is '\'
        {
            i_Fmt++;
            if (*i_Fmt == 0)
                return ((SINTN)(i_Fmt - Format) + 1) * -1;

            if (i_OLen + 1 < Count)
            {
                *i_Out = *i_Fmt;
                i_Out++;
            }
            i_OLen++;
            i_Fmt++;
        }
        else if (*i_Fmt == 0x25) // Is '%'
        {
            UINTN i_Type = 0;

            i_Fmt++;
            if (*i_Fmt == 0)
                return ((SINTN)(i_Fmt - Format) + 1) * -1;

            if (*i_Fmt == 0x25) // Is '%' again
            {
                if (i_OLen + 1 < Count)
                {
                    *i_Out = *i_Fmt;
                    i_Out++;
                }
                i_OLen++;
                i_Fmt++;
                continue;
            }

            const CHAR16 *i_Start = i_Fmt;
            for (; *i_Fmt != 0; i_Fmt++)
            {
                i_Type = (*i_Fmt < 0x80) ? _I_FMT_TypeMap[*i_Fmt] : 0;
                if (i_Type > 0)
                    break;
            }

            if (*i_Fmt == 0)
                return ((SINTN)(i_Fmt - Format) + 1) * -1;

            _S_FMT_Str i_VFmt = {0, 0, 0, 0, 0};
            if (i_Start != i_Fmt)
            {
                SINTN i_Ret = _F_FMT_OptW(i_Start, (UINTN)(i_Fmt - i_Start), &i_VFmt);
                if (i_Ret < 0)
                    return (((SINTN)(i_Start - Format) + 1) * -1) + i_Ret;
            }

            if (i_VFmt.s_Flags != 0)
            {
                if (_M_IsBitSet(i_VFmt.s_Flags, _D_FMT_StrFlag_WidthInArg))
                    i_VFmt.s_Width = VA_ARG(VA, UINTN);
                if (_M_IsBitSet(i_VFmt.s_Flags, _D_FMT_StrFlag_PrecisionInArg))
                    i_VFmt.s_Precision = VA_ARG(VA, UINTN);
            }

            UINTN i_TLen = 0;
            switch (i_Type)
            {
                case _D_FMT_TypeChar:
                    i_TLen = _F_FMT_ChrWtoW(i_Out, Count - i_OLen, VA_ARG(VA, CHAR16), &i_VFmt);
                    break;
                case _D_FMT_TypeStrA:
                    i_TLen = _F_FMT_StrUtoW(i_Out, Count - i_OLen, VA_ARG(VA, CHAR8 *), &i_VFmt);
                    break;
                case _D_FMT_TypeStr:
                    switch (i_VFmt.s_Type)
                    {
                        case 2:
			                i_TLen = _F_FMT_StrUtoW(i_Out, Count - i_OLen, VA_ARG(VA, CHAR8 *), &i_VFmt);
                            break;
                        case 0:
                        case 3:
				            i_TLen = _F_FMT_StrWtoW(i_Out, Count - i_OLen, VA_ARG(VA, CHAR16 *), &i_VFmt);
                            break;
                        default:
                            return ((SINTN)(i_Fmt - Format) + 1) * -1;
                    }
                    break;
                case _D_FMT_TypeSDec:
                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                            i_TLen = _M_FMT_SNtoDecW(i_Out, Count - i_OLen, VA_ARG(VA, SINTN), &i_VFmt);
                            break;
                        case 1:
                        case 2:
                        case 3:
                            i_TLen = _M_FMT_SNtoDecW(i_Out, Count - i_OLen, VA_ARG(VA, SINT32), &i_VFmt);
                            break;
                        case 4:
                            i_TLen = _F_FMT_S64toDecW(i_Out, Count - i_OLen, VA_ARG(VA, SINT64), &i_VFmt);
                            break;
                    }
                    break;
                case _D_FMT_TypeUDec:
                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                            i_TLen = _M_FMT_UNtoDecW(i_Out, Count - i_OLen, VA_ARG(VA, UINTN), &i_VFmt);
                            break;
                        case 1:
                        case 2:
                        case 3:
                            i_TLen = _M_FMT_UNtoDecW(i_Out, Count - i_OLen, VA_ARG(VA, UINT32), &i_VFmt);
                            break;
                        case 4:
                            i_TLen = _F_FMT_U64toDecW(i_Out, Count - i_OLen, VA_ARG(VA, UINT64), &i_VFmt);
                            break;
                    }
                    break;
                case _D_FMT_TypePtr:
                    i_TLen = _M_FMT_UNtoHexW(i_Out, Count - i_OLen, (UINTN)(VA_ARG(VA, VOID *)), (*i_Fmt == 'P'), &i_VFmt);
                    break;
                case _D_FMT_TypeHex:
                    switch (i_VFmt.s_Type)
                    {
                        case 0:
                            i_TLen = _M_FMT_UNtoHexW(i_Out, Count - i_OLen, VA_ARG(VA, UINTN), (*i_Fmt == 'X'), &i_VFmt);
                            break;
                        case 1:
                        case 2:
                        case 3:
                            i_TLen = _M_FMT_UNtoHexW(i_Out, Count - i_OLen, VA_ARG(VA, UINT32), (*i_Fmt == 'X'), &i_VFmt);
                            break;
                        case 4:
                            i_TLen = _F_FMT_U64toHexW(i_Out, Count - i_OLen, VA_ARG(VA, UINT64), (*i_Fmt == 'X'), &i_VFmt);
                            break;
                    }
                    break;
                case _D_FMT_TypeGUID:
                    i_TLen = _F_FMT_EFI_GuidW(i_Out, Count - i_OLen, VA_ARG(VA, EFI_GUID *), (*i_Fmt == 'G'));
                    break;
                case _D_FMT_TypeTime:
                    i_TLen = _F_FMT_EFI_TimeW(i_Out, Count - i_OLen, VA_ARG(VA, EFI_TIME *));
                    break;
                case _D_FMT_TypeStatus:
                    if (*i_Fmt == 'R')
                        i_TLen = _F_FMT_EFI_StatusTW(i_Out, Count - i_OLen, VA_ARG(VA, EFI_STATUS), &i_VFmt);
                    else
                        i_TLen = _F_FMT_EFI_StatusHW(i_Out, Count - i_OLen, VA_ARG(VA, EFI_STATUS), &i_VFmt);
                    break;
                case _D_FMT_TypeDevicePath:
                    i_TLen = _F_FMT_EFI_DevicePathW(i_Out, Count - i_OLen, VA_ARG(VA, EFI_DEVICE_PATH_PROTOCOL *));
                    break;
                default:
                    return ((SINTN)(i_Fmt - Format) + 1) * -1;
            }

			if (i_OLen + i_TLen + 1 < Count)
			{
				i_Out += i_TLen;
				i_OLen += i_TLen;
			}
			else
            {
                i_Out = Out + ((Count > 0) ? (Count - 1) : 0);
				i_OLen += i_TLen;
            }
            i_Fmt++;
        }
        else
            break;
    }

    if (i_OLen < Count)
        *i_Out = 0;
    else if ((Out) && (Count > 0))
        Out[Count - 1] = 0;
    return i_OLen;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_StrFormatVDA(const CHAR8 *Format, VA_LIST VA)
{
    VA_LIST i_VAC;

    VA_COPY(i_VAC, VA);
    SINTN i_Ret = _F_StrFormatVA(NULL, 0, Format, i_VAC);
    VA_END(i_VAC);

    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Size);
        if (i_Out)
        {
            i_Ret = _F_StrFormatVA(i_Out, i_Size, Format, VA);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_StrFormatVDW(const CHAR16 *Format, VA_LIST VA)
{
    VA_LIST i_VAC;

    VA_COPY(i_VAC, VA);
    SINTN i_Ret = _F_StrFormatVW(NULL, 0, Format, i_VAC);
    VA_END(i_VAC);

    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool(i_Size * sizeof(CHAR16));
        if (i_Out)
        {
            i_Ret = _F_StrFormatVW(i_Out, i_Size, Format, VA);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_StrCatFormatVDA(const CHAR8 * In, const CHAR8 *Format, VA_LIST VA)
{
    UINTN i_Len = _F_StrLenA(In);
    VA_LIST i_VAC;

    VA_COPY(i_VAC, VA);
    SINTN i_Ret = _F_StrFormatVA(NULL, 0, Format, i_VAC);
    VA_END(i_VAC);

    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Len + i_Size);
        if (i_Out)
        {
            memcpy(i_Out, In, i_Len);
            i_Ret = _F_StrFormatVA(i_Out + i_Len, i_Size, Format, VA);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_StrCatFormatVDW(const CHAR16 * In, const CHAR16 *Format, VA_LIST VA)
{
    UINTN i_Len = _F_StrLenW(In);
    VA_LIST i_VAC;

    VA_COPY(i_VAC, VA);
    SINTN i_Ret = _F_StrFormatVW(NULL, 0, Format, i_VAC);
    VA_END(i_VAC);

    if (i_Ret >= 0)
    {
        const UINTN i_Size = i_Ret + 1;
        CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool((i_Len + i_Size) * sizeof(CHAR16));
        if (i_Out)
        {
            memcpy(i_Out, In, i_Len * sizeof(CHAR16));
            i_Ret = _F_StrFormatVW(i_Out + i_Len, i_Size, Format, VA);
            if (i_Ret + 1 == i_Size)
                return i_Out;

            _F_FreePool(i_Out);
        }
    }

    return NULL;
}

//------------------------------------------------------------------------------

SINTN EFIAPI _F_StrFormatA(CHAR8 *Out, UINTN Count, const CHAR8 *Format, ...)
{
	VA_LIST           i_VA;

	VA_START(i_VA, Format);
    SINTN i_Ret = _F_StrFormatVA(Out, Count, Format, i_VA);
	VA_END(i_VA);

    return i_Ret;
}

SINTN EFIAPI _F_StrFormatW(CHAR16 *Out, UINTN Count, const CHAR16 *Format, ...)
{
	VA_LIST i_VA;

	VA_START(i_VA, Format);
    SINTN i_Ret = _F_StrFormatVW(Out, Count, Format, i_VA);
	VA_END(i_VA);

    return i_Ret;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_StrFormatDA(const CHAR8 *Format, ...)
{
	VA_LIST           i_VA;

	VA_START(i_VA, Format);
    CHAR8 * i_Out = _F_StrFormatVDA(Format, i_VA);
	VA_END(i_VA);

    return i_Out;
}

CHAR16 * EFIAPI _F_StrFormatDW(const CHAR16 *Format, ...)
{
	VA_LIST i_VA;

	VA_START(i_VA, Format);
    CHAR16 * i_Out = _F_StrFormatVDW(Format, i_VA);
	VA_END(i_VA);

    return i_Out;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_StrCatFormatDA(const CHAR8 * In, const CHAR8 *Format, ...)
{
	VA_LIST           i_VA;

	VA_START(i_VA, Format);
    CHAR8 * i_Out = _F_StrCatFormatVDA(In, Format, i_VA);
	VA_END(i_VA);

    return i_Out;
}

CHAR16 * EFIAPI _F_StrCatFormatDW(const CHAR16 * In, const CHAR16 *Format, ...)
{
	VA_LIST i_VA;

	VA_START(i_VA, Format);
    CHAR16 * i_Out = _F_StrCatFormatVDW(In, Format, i_VA);
	VA_END(i_VA);

    return i_Out;
}

//------------------------------------------------------------------------------
