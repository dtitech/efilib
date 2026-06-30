//------------------------------------------------------------------------------
// @file
// EFILIB - ANSI/UTF-8/UCS-2 String functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_str.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_mem.h>
//------------------------------------------------------------------------------

CHAR8 _I_StrToUpper[128]   = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
                               0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
                               0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
                               0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
                               0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
                               0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
                               0x60, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
                               0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F };

CHAR8 _I_StrToLower[128]   = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
                               0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
                               0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
                               0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
                               0x40, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
                               0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
                               0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
                               0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F };

//------------------------------------------------------------------------------

UINTN EFIAPI _F_CharULen(const CHAR8 * In)
{
    const BYTE * i_In = (const BYTE *)In;
    UINTN i_ExpLen;

    if ((*i_In & 0xE0) == 0xC0)
        i_ExpLen = 2;
    else if ((*i_In & 0xF0) == 0xE0)
        i_ExpLen = 3;
    else if ((*i_In & 0xF8) == 0xF0)
        i_ExpLen = 4;
    else if ((*i_In & 0xFC) == 0xF8)
        i_ExpLen = 5;
    else if ((*i_In & 0xFE) == 0xFC)
        i_ExpLen = 6;
    else
        i_ExpLen = 0;

    if (i_ExpLen)
    {
        UINTN i_RemLen = i_ExpLen;

        while ((*In != 0) && (i_RemLen))
        {
            In++;
            i_RemLen--;
        }

        if (i_RemLen == 0)
            return i_ExpLen;
    }

    return 1;
}

UINTN EFIAPI _F_CharUNLen(const CHAR8 * In, UINTN Count)
{
    const BYTE * i_In = (const BYTE *)In;
    UINTN i_ExpLen;

    if ((*i_In & 0xE0) == 0xC0)
        i_ExpLen = 2;
    else if ((*i_In & 0xF0) == 0xE0)
        i_ExpLen = 3;
    else if ((*i_In & 0xF8) == 0xF0)
        i_ExpLen = 4;
    else if ((*i_In & 0xFC) == 0xF8)
        i_ExpLen = 5;
    else if ((*i_In & 0xFE) == 0xFC)
        i_ExpLen = 6;
    else
        i_ExpLen = 0;

    if ((i_ExpLen) && (i_ExpLen < Count))
    {
        UINTN i_RemLen = i_ExpLen;

        while ((*In != 0) && (i_RemLen))
        {
            In++;
            i_RemLen--;
        }

        if (i_RemLen == 0)
            return i_ExpLen;
    }

    return 1;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_CharU2W(CHAR16 * Out, const CHAR8 * In)
{
    const BYTE * i_In = (const BYTE *)In;
    UINTN i_ExpLen;

    if ((*i_In & 0xE0) == 0xC0)
        i_ExpLen = 2;
    else if ((*i_In & 0xF0) == 0xE0)
        i_ExpLen = 3;
    else if ((*i_In & 0xF8) == 0xF0)
        i_ExpLen = 4;
    else if ((*i_In & 0xFC) == 0xF8)
        i_ExpLen = 5;
    else if ((*i_In & 0xFE) == 0xFC)
        i_ExpLen = 6;
    else
        i_ExpLen = 0;

    if (i_ExpLen)
    {
        UINTN i_RemLen = i_ExpLen;

        while ((*In != 0) && (i_RemLen))
        {
            In++;
            i_RemLen--;
        }

        if (i_RemLen == 0)
        {
            switch (i_ExpLen)
            {
                case 2:
                    *Out = (((i_In[0] & 0x1F) <<  6) |
                             (i_In[1] & 0x3F));
                    return 2;
                case 3:
                    *Out = (((i_In[0] & 0x0F) << 12) |
                            ((i_In[1] & 0x3F) <<  6) |
                             (i_In[2] & 0x3F));
                    return 3;
            }

            *Out = 0x3F;
            return i_ExpLen;
        }
    }

    *Out = 0x3F; // '?'
    return 1;
}

UINTN EFIAPI _F_CharUN2W(CHAR16 * Out, const CHAR8 * In, UINTN Count)
{
    const BYTE * i_In = (const BYTE *)In;
    UINTN i_ExpLen;

    if ((*i_In & 0xE0) == 0xC0)
        i_ExpLen = 2;
    else if ((*i_In & 0xF0) == 0xE0)
        i_ExpLen = 3;
    else if ((*i_In & 0xF8) == 0xF0)
        i_ExpLen = 4;
    else if ((*i_In & 0xFC) == 0xF8)
        i_ExpLen = 5;
    else if ((*i_In & 0xFE) == 0xFC)
        i_ExpLen = 6;
    else
        i_ExpLen = 0;

    if ((i_ExpLen) && (i_ExpLen < Count))
    {
        UINTN i_RemLen = i_ExpLen;

        while ((*In != 0) && (i_RemLen))
        {
            In++;
            i_RemLen--;
        }

        if (i_RemLen == 0)
        {
            switch (i_ExpLen)
            {
                case 2:
                    *Out = (((i_In[0] & 0x1F) <<  6) |
                             (i_In[1] & 0x3F));
                    return 2;
                case 3:
                    *Out = (((i_In[0] & 0x0F) << 12) |
                            ((i_In[1] & 0x3F) <<  6) |
                             (i_In[2] & 0x3F));
                    return 3;
            }

            *Out = 0x3F;
            return i_ExpLen;
        }
    }

    *Out = 0x3F; // '?'
    return 1;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_CharW2U(CHAR8 * Out, CHAR16 In, UINTN Count)
{
    if (In < 0x800)
    {
        if (Count >= 1)
        {
            Out[0] = 0xC0 | (BYTE)((In >> 6) & 0x1F);
            if (Count >= 2)
                Out[1] = 0x80 | (BYTE)(In & 0x3F);
        }
        return 2;
    }
    else
    {
        if (Count >= 1)
        {
            Out[0] = 0xE0 | (BYTE)((In >> 12) & 0x0F);
            if (Count >= 2)
            {
                Out[1] = 0x80 | (BYTE)((In >> 6) & 0x3F);
                if (Count >= 3)
                    Out[2] = 0x80 | (BYTE)(In & 0x3F);
            }
        }
        return 3;
    }
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrLenA(const CHAR8 *In)
{
    const CHAR8 *i_In = In;

    while (*i_In != 0)
    {
        i_In++;
    }

    return i_In - In;
}

UINTN EFIAPI _F_StrLenU(const CHAR8 *In)
{
    UINTN i_Len = 0;

    while (*In != 0)
    {
        i_Len++;
        if (*((BYTE *)In) < 0x80)
            In++;
        else
        {
            const UINTN i_CLen = _F_CharULen(In);
            In += i_CLen;
        }
    }

    return i_Len;
}

UINTN EFIAPI _F_StrLenW(const CHAR16 *In)
{
    const CHAR16 *i_In = In;

    while (*i_In != 0)
    {
        i_In++;
    }

    return i_In - In;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrLenW2U(const CHAR16 *In)
{
    UINTN i_Len = 0;

    while (*In != 0)
    {
        if (*In < 0x80)
            i_Len++;
        else
            i_Len += _F_CharW2ULen(*In);
        In++;
    }

    return i_Len;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrNLenA(const CHAR8 *In, UINTN Count)
{
    const CHAR8 *i_In = In;

    while ((*i_In != 0) && (Count > 0))
    {
        i_In++;
        Count--;
    }

    return i_In - In;
}

UINTN EFIAPI _F_StrNLenU(const CHAR8 *In, UINTN Count)
{
    UINTN i_Len = 0;

    while ((*In != 0) && (Count > 0))
    {
        i_Len++;
        if (*((BYTE *)In) < 0x80)
        {
            In++;
            Count--;
        }
        else
        {
            const UINTN i_Len = _F_CharUNLen(In, Count);
            In += i_Len;
            Count -= i_Len;
        }
    }

    return i_Len;
}

UINTN EFIAPI _F_StrNLenW(const CHAR16 *In, UINTN Count)
{
    const CHAR16 *i_In = In;

    while ((*i_In != 0) && (Count > 0))
    {
        i_In++;
        Count--;
    }

    return i_In - In;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrNLenW2U(const CHAR16 *In, UINTN Count)
{
    UINTN i_Len = 0;

    while ((*In != 0) && (Count > 0))
    {
        if (*In < 0x80)
            i_Len++;
        else
            i_Len += _F_CharW2ULen(*In);
        In++;
        Count--;
    }

    return i_Len;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_StrChrA(const CHAR8 *In, CHAR8 Chr)
{
    for (;;)
    {
        if (*In == Chr)
            return (CHAR8 *)In;
        else if (*In == 0)
            break;

        In++;
    }

    return NULL;
}

CHAR8 * EFIAPI _F_StrChrU(const CHAR8 *In, CHAR16 Chr)
{
    while (*In)
    {
        if (*((BYTE *)In) < 0x80)
        {
            if (*In == Chr)
                return (CHAR8 *)In;
            In++;
        }
        else
        {
            CHAR16 i_Chr;
            const UINTN i_Len = _F_CharU2W(&i_Chr, In);

            if (i_Chr == Chr)
                return (CHAR8 *)In;
            In += i_Len;
        }
    }

    return NULL;
}

CHAR16 * EFIAPI _F_StrChrW(const CHAR16 *In, CHAR16 Chr)
{
    for (;;)
    {
        if (*In == Chr)
            return (CHAR16 *)In;
        else if (*In == 0)
            break;

        In++;
    }

    return NULL;
}

CHAR8 * EFIAPI _F_StrRChrA(const CHAR8 *In, CHAR8 Chr)
{
    const CHAR8 *Last = NULL;

    for (;;)
    {
        if (*In == Chr)
            Last = In;
        else if (*In == 0)
            break;

        In++;
    }

    return (CHAR8 *)Last;
}

CHAR8 * EFIAPI _F_StrRChrU(const CHAR8 *In, CHAR16 Chr)
{
    const CHAR8 *Last = NULL;

    while (*In)
    {
        if (*((BYTE *)In) < 0x80)
        {
            if (*In == Chr)
                Last = In;
            In++;
        }
        else
        {
            CHAR16 i_Chr;
            const UINTN i_Len = _F_CharU2W(&i_Chr, In);

            if (i_Chr == Chr)
                Last = In;
            In += i_Len;
        }
    }

    return (CHAR8 *)Last;
}

CHAR16 * EFIAPI _F_StrRChrW(const CHAR16 *In, CHAR16 Chr)
{
    const CHAR16 *Last = NULL;

    for (;;)
    {
        if (*In == Chr)
            Last = In;
        else if (*In == 0)
            break;

        In++;
    }

    return (CHAR16 *)Last;
}

//------------------------------------------------------------------------------

int EFIAPI _F_StrCmpA(const CHAR8 *In1, const CHAR8 *In2)
{
    while ((*In1 != 0) && (*In2 != 0))
    {
        if (*In1 == *In2)
        {
            In1++;
            In2++;
            continue;
        }

        break;
    }

    return ((int)*In1) - ((int)*In2);
}

int EFIAPI _F_StrCmpW(const CHAR16 *In1, const CHAR16 *In2)
{
    while ((*In1 != 0) && (*In2 != 0))
    {
        if (*In1 == *In2)
        {
            In1++;
            In2++;
            continue;
        }

        break;
    }

    return ((int)*In1) - ((int)*In2);
}

int EFIAPI _F_StrNCmpA(const CHAR8 *In1, const CHAR8 *In2, UINTN Len)
{
    while ((*In1 != 0) && (*In2 != 0) && (Len > 0))
    {
        if (*In1 == *In2)
        {
            In1++;
            In2++;
            Len--;
            continue;
        }

        break;
    }

    return (Len == 0) ? 0 : ((int)*In1) - ((int)*In2);
}

int EFIAPI _F_StrNCmpW(const CHAR16 *In1, const CHAR16 *In2, UINTN Len)
{
    while ((*In1 != 0) && (*In2 != 0) && (Len > 0))
    {
        if (*In1 == *In2)
        {
            In1++;
            In2++;
            Len--;
            continue;
        }

        break;
    }

    return (Len == 0) ? 0 : ((int)*In1) - ((int)*In2);
}

int EFIAPI _F_StrICmpA(const CHAR8 *In1, const CHAR8 *In2)
{
    const UCHAR8 * i_In1 = (const UCHAR8 *)In1;
    const UCHAR8 * i_In2 = (const UCHAR8 *)In2;

    while ((*i_In1 != 0) && (*i_In2 != 0))
    {
        const CHAR8 i_Chr1 = (*i_In1 < 0x80) ? _I_StrToUpper[*i_In1] : *i_In1;
        const CHAR8 i_Chr2 = (*i_In2 < 0x80) ? _I_StrToUpper[*i_In2] : *i_In2;

        if (i_Chr1 == i_Chr2)
        {
            i_In1++;
            i_In2++;
            continue;
        }

        return ((int)i_Chr1) - ((int)i_Chr2);
    }

    return ((int)*i_In1) - ((int)*i_In2);
}

int EFIAPI _F_StrICmpW(const CHAR16 *In1, const CHAR16 *In2)
{
    while ((*In1 != 0) && (*In2 != 0))
    {
        const CHAR16 i_Chr1 = (*In1 < 0x80) ? _I_StrToUpper[*In1] : *In1;
        const CHAR16 i_Chr2 = (*In2 < 0x80) ? _I_StrToUpper[*In2] : *In2;

        if (i_Chr1 == i_Chr2)
        {
            In1++;
            In2++;
            continue;
        }

        return ((int)i_Chr1) - ((int)i_Chr2);
    }

    return ((int)*In1) - ((int)*In2);
}

int EFIAPI _F_StrNICmpA(const CHAR8 *In1, const CHAR8 *In2, UINTN Len)
{
    const UCHAR8 * i_In1 = (const UCHAR8 *)In1;
    const UCHAR8 * i_In2 = (const UCHAR8 *)In2;

    while ((*i_In1 != 0) && (*i_In2 != 0) && (Len > 0))
    {
        const CHAR8 i_Chr1 = (*i_In1 < 0x80) ? _I_StrToUpper[*i_In1] : *i_In1;
        const CHAR8 i_Chr2 = (*i_In2 < 0x80) ? _I_StrToUpper[*i_In2] : *i_In2;

        if (i_Chr1 == i_Chr2)
        {
            i_In1++;
            i_In2++;
            Len--;
            continue;
        }

        return ((int)i_Chr1) - ((int)i_Chr2);
    }

    return (Len == 0) ? 0 : ((int)*i_In1) - ((int)*i_In2);
}

int EFIAPI _F_StrNICmpW(const CHAR16 *In1, const CHAR16 *In2, UINTN Len)
{
    while ((*In1 != 0) && (*In2 != 0) && (Len > 0))
    {
        const CHAR16 i_Chr1 = (*In1 < 0x80) ? _I_StrToUpper[*In1] : *In1;
        const CHAR16 i_Chr2 = (*In2 < 0x80) ? _I_StrToUpper[*In2] : *In2;

        if (i_Chr1 == i_Chr2)
        {
            In1++;
            In2++;
            Len--;
            continue;
        }

        return ((int)i_Chr1) - ((int)i_Chr2);
    }

    return (Len == 0) ? 0 : ((int)*In1) - ((int)*In2);
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_StrDupA(const CHAR8 *In)
{
    const UINTN i_Size = _F_StrLenA(In) + 1;
    CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Size);

    if (i_Out == NULL)
        return NULL;

    memcpy(i_Out, In, i_Size);
    return i_Out;
}

CHAR16 * EFIAPI _F_StrDupW(const CHAR16 *In)
{
    const UINTN i_Size = (_F_StrLenW(In) + 1) * sizeof(CHAR16);
    CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool(i_Size);;

    if (i_Out == NULL)
        return NULL;

    memcpy(i_Out, In, i_Size);
    return i_Out;
}

//------------------------------------------------------------------------------

VOID EFIAPI _F_StrLowerA(CHAR8 *In)
{
    UCHAR8 * i_In = (UCHAR8 *)In;

    for (;*i_In != 0; i_In++)
    {
        if (*i_In < 0x80)
            *i_In = _I_StrToLower[*i_In];
    }
}

VOID EFIAPI _F_StrLowerW(CHAR16 *In)
{
    for (;*In != 0; In++)
    {
        if (*In < 0x80)
            *In = _I_StrToLower[*In];
    }
}

VOID EFIAPI _F_StrUpperA(CHAR8 *In)
{
    UCHAR8 * i_In = (UCHAR8 *)In;

    for (;*i_In != 0; i_In++)
    {
        if (*i_In < 0x80)
            *i_In = _I_StrToUpper[*i_In];
    }
}

VOID EFIAPI _F_StrUpperW(CHAR16 *In)
{
    for (;*In != 0; In++)
    {
        if (*In < 0x80)
            *In = _I_StrToUpper[*In];
    }
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrCpyA(CHAR8 *Out, UINTN Count, const CHAR8 *In)
{
    UINTN i_Len = 0;
    CHAR8 * i_End = Out + Count;

    while (*In != 0)
    {
        if (Out + 1 < i_End)
        {
            *Out = *In;
            Out++;
        }
        i_Len++;
        In++;
    }

    if (Out)
      *Out = 0;

    return i_Len;
}

UINTN EFIAPI _F_StrCpyW(CHAR16 *Out, UINTN Count, const CHAR16 *In)
{
    UINTN i_Len = 0;
    CHAR16 * i_End = Out + Count;

    while (*In != 0)
    {
        if (Out + 1 < i_End)
        {
            *Out = *In;
            Out++;
        }
        i_Len++;
        In++;
    }

    if (Out)
      *Out = 0;

    return i_Len;
}

UINTN EFIAPI _F_StrNCpyA(CHAR8 *Out, UINTN Count, const CHAR8 *In, UINTN Len)
{
    UINTN i_Len = 0;
    CHAR8 * i_End = Out + Count;

    while ((*In != 0) && (i_Len < Len))
    {
        if (Out + 1 < i_End)
        {
            *Out = *In;
            Out++;
        }
        i_Len++;
        In++;
    }

    if (Out)
      *Out = 0;

    return i_Len;
}

UINTN EFIAPI _F_StrNCpyW(CHAR16 *Out, UINTN Count, const CHAR16 *In, UINTN Len)
{
    UINTN i_Len = 0;
    CHAR16 * i_End = Out + Count;

    while ((*In != 0) && (i_Len < Len))
    {
        if (Out + 1 < i_End)
        {
            *Out = *In;
            Out++;
        }
        i_Len++;
        In++;
    }

    if (Out)
      *Out = 0;

    return i_Len;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrWToU(CHAR8 *Out, UINTN Count, const CHAR16 *In)
{
    UINTN i_Len = 0;
    CHAR8 * i_End = Out + Count;

    while (*In != 0)
    {
        if (*In < 0x80)
        {
            if (Out + 1 < i_End)
            {
                *Out = (CHAR8)*In;
                Out++;
            }
            i_Len++;
        }
        else if (Out + 1 < i_End)
        {
            const UINTN i_Count = i_End - (Out + 1);
            const UINTN i_CLen = _F_CharW2U(Out, *In, i_Count);
            i_Len += i_CLen;
            Out += (i_CLen < i_Count) ? i_CLen : i_Count;
        }
        else
            i_Len += _F_CharW2ULen(*In);
        In++;
    }

    if (Out)
      *Out = 0;

    return i_Len;
}

UINTN EFIAPI _F_StrUToW(CHAR16 *Out, UINTN Count, const CHAR8 *In)
{
    UINTN i_Len = 0;
    CHAR16 * i_End = Out + Count;

    while (*In != 0)
    {
        if (*((BYTE *)In) < 0x80)
        {
            if (Out + 1 < i_End)
            {
                *Out = *In;
                Out++;
            }
            In++;
        }
        else
        {
            CHAR16 i_Chr;
            In += _F_CharU2W(&i_Chr, In);
            if (Out + 1 < i_End)
            {
                *Out = i_Chr;
                Out++;
            }
        }
        i_Len++;
    }

    if (Out)
      *Out = 0;

    return i_Len;
}

CHAR16 * EFIAPI _F_StrUToWD(const CHAR8 *In)
{
    const UINTN i_Len = _F_StrUToW(NULL, 0, In);
    CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool((i_Len + 1) * sizeof(CHAR16));

    if (i_Out == NULL)
        return NULL;

    _F_StrUToW(i_Out, i_Len + 1, In);
    return i_Out;
}

CHAR8 * EFIAPI _F_StrWToUD(const CHAR16 *In)
{
    const UINTN i_Len = _F_StrWToU(NULL, 0, In);
    CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Len + 1);

    if (i_Out == NULL)
        return NULL;

    _F_StrWToU(i_Out, i_Len + 1, In);
    return i_Out;
}

//------------------------------------------------------------------------------

UINTN EFIAPI _F_StrCatA(CHAR8 *Str1, UINTN Count, const CHAR8 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenA(Str1);
    const UINTN i_Str2Len = _F_StrLenA(Str2);
    const UINTN i_Len = i_Str1Len + i_Str2Len;

    if (i_Len + 1 < Count)
        memcpy(Str1 + i_Str1Len, Str2, i_Str2Len + 1);

    return i_Len;
}

UINTN EFIAPI _F_StrCatW(CHAR16 *Str1, UINTN Count, const CHAR16 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenW(Str1);
    const UINTN i_Str2Len = _F_StrLenW(Str2);
    const UINTN i_Len = i_Str1Len + i_Str2Len;

    if (i_Len + 1 < Count)
        memcpy(Str1 + i_Str1Len, Str2, (i_Str2Len + 1) * sizeof(CHAR16));

    return i_Len;
}

UINTN EFIAPI _F_StrCatSA(CHAR8 *Str1, UINTN Count, CHAR8 Sep, const CHAR8 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenA(Str1);
    const UINTN i_SepLen  = (i_Str1Len > 0) ? 1 : 0;
    const UINTN i_Str2Len = _F_StrLenA(Str2);
    const UINTN i_Len = i_Str1Len + i_SepLen + i_Str2Len;

    if (i_Len + 1 < Count)
    {
        if (i_SepLen)
            *(Str1 + i_Str1Len) = Sep;
        memcpy(Str1 + i_Str1Len + i_SepLen, Str2, i_Str2Len + 1);
    }

    return i_Len;
}

UINTN EFIAPI _F_StrCatSW(CHAR16 *Str1, UINTN Count, CHAR16 Sep, const CHAR16 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenW(Str1);
    const UINTN i_SepLen  = (i_Str1Len > 0) ? 1 : 0;
    const UINTN i_Str2Len = _F_StrLenW(Str2);
    const UINTN i_Len = i_Str1Len + i_SepLen + i_Str2Len;

    if (i_Len + 1 < Count)
    {
        if (i_SepLen)
            *(Str1 + i_Str1Len) = Sep;
        memcpy(Str1 + i_Str1Len + i_SepLen, Str2, (i_Str2Len + 1) * sizeof(CHAR16));
    }

    return i_Len;
}

CHAR8 * EFIAPI _F_StrCatAD(const CHAR8 *Str1, const CHAR8 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenA(Str1);
    const UINTN i_Str2Len = _F_StrLenA(Str2);
    const UINTN i_Len = i_Str1Len + i_Str2Len;
    CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Len + 1);

    if (i_Out == NULL)
        return NULL;

    memcpy(i_Out, Str1, i_Str1Len);
    memcpy(i_Out + i_Str1Len, Str2, i_Str2Len + 1);
    return i_Out;
}

CHAR16 * EFIAPI _F_StrCatWD(const CHAR16 *Str1, const CHAR16 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenW(Str1);
    const UINTN i_Str2Len = _F_StrLenW(Str2);
    const UINTN i_Len = i_Str1Len + i_Str2Len;
    CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool((i_Len + 1) * sizeof(CHAR16));

    if (i_Out == NULL)
        return NULL;

    memcpy(i_Out, Str1, i_Str1Len * sizeof(CHAR16));
    memcpy(i_Out + i_Str1Len, Str2, (i_Str2Len + 1) * sizeof(CHAR16));
    return i_Out;
}

CHAR8 * EFIAPI _F_StrCatSAD(const CHAR8 *Str1, CHAR8 Sep, const CHAR8 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenA(Str1);
    const UINTN i_SepLen  = (i_Str1Len > 0) ? 1 : 0;
    const UINTN i_Str2Len = _F_StrLenA(Str2);
    const UINTN i_Len = i_Str1Len + i_SepLen + i_Str2Len;
    CHAR8 * i_Out = (CHAR8 *)_F_AllocatePool(i_Len + 1);

    if (i_Out == NULL)
        return NULL;

    memcpy(i_Out, Str1, i_Str1Len);
    if (i_SepLen)
        *(i_Out + i_Str1Len) = Sep;
    memcpy(i_Out + i_Str1Len + i_SepLen, Str2, i_Str2Len + 1);
    return i_Out;
}

CHAR16 * EFIAPI _F_StrCatSWD(const CHAR16 *Str1, CHAR16 Sep, const CHAR16 *Str2)
{
    const UINTN i_Str1Len = _F_StrLenW(Str1);
    const UINTN i_SepLen  = (i_Str1Len > 0) ? 1 : 0;
    const UINTN i_Str2Len = _F_StrLenW(Str2);
    const UINTN i_Len = i_Str1Len + i_SepLen + i_Str2Len;
    CHAR16 * i_Out = (CHAR16 *)_F_AllocatePool((i_Len + 1) * sizeof(CHAR16));

    if (i_Out == NULL)
        return NULL;

    memcpy(i_Out, Str1, i_Str1Len * sizeof(CHAR16));
    if (i_SepLen)
        *(i_Out + i_Str1Len) = Sep;
    memcpy(i_Out + i_Str1Len + i_SepLen, Str2, (i_Str2Len + 1) * sizeof(CHAR16));
    return i_Out;
}

//------------------------------------------------------------------------------
