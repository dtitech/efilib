//------------------------------------------------------------------------------
// @file
// ANSI/UCS-2 Dynamic String functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_strd.h"
//------------------------------------------------------------------------------
#include <efilib_str.h>
#include <efilib_fmt.h>
#include <efilib_global.h>
#include <efilib_mem.h>
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DStrAppendA(_T_STRDA * Str, const CHAR8 * In)
{
    const UINTN i_Len = _F_StrLenA(In);

    if (i_Len == 0)
        return EFI_SUCCESS;

    if (Str->s_End + i_Len + 1 > Str->s_Cap)
    {
        EFI_STATUS i_Ret = _F_DStrReserveA(Str, i_Len);
        if (i_Ret != EFI_SUCCESS)
            return i_Ret;
    }

    memcpy(Str->s_Str + Str->s_End, In, i_Len + 1);
    Str->s_End += i_Len;
    return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_DStrAppendW(_T_STRDW * Str, const CHAR16 * In)
{
    const UINTN i_Len = _F_StrLenW(In);

    if (i_Len == 0)
        return EFI_SUCCESS;

    if (Str->s_End + i_Len + 1 > Str->s_Cap)
    {
        EFI_STATUS i_Ret = _F_DStrReserveW(Str, i_Len);
        if (i_Ret != EFI_SUCCESS)
            return i_Ret;
    }

    memcpy(Str->s_Str + Str->s_End, In, (i_Len + 1) * sizeof(CHAR16));
    Str->s_End += i_Len;
    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DStrFormatVA(_T_STRDA * Str, const CHAR8 * Format, VA_LIST VA)
{
	VA_LIST        i_VA;
    UINTN          i_Rem = Str->s_Cap - Str->s_End;
    SINTN          i_Twt;

    VA_COPY(i_VA, VA);
    i_Twt = _F_StrFormatVA(Str->s_Str + Str->s_End, i_Rem, Format, i_VA);
    VA_END(i_VA);

    if (i_Twt < 0)
        return EFI_INVALID_PARAMETER;

    if ((UINTN)i_Twt + 1 > i_Rem)
    {
        EFI_STATUS i_Ret = _F_DStrReserveA(Str, i_Twt);
        if (i_Ret != EFI_SUCCESS)
            return i_Ret;

        i_Twt = _F_StrFormatVA(Str->s_Str + Str->s_End, Str->s_Cap - Str->s_End, Format, VA);
    }

    Str->s_End += i_Twt;
    return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_DStrFormatVW(_T_STRDW * Str, const CHAR16 * Format, VA_LIST VA)
{
	VA_LIST        i_VA;
    UINTN          i_Rem = Str->s_Cap - Str->s_End;
    SINTN          i_Twt;

    VA_COPY(i_VA, VA);
    i_Twt = _F_StrFormatVW(Str->s_Str + Str->s_End, i_Rem, Format, i_VA);
    VA_END(i_VA);

    if (i_Twt < 0)
        return EFI_INVALID_PARAMETER;

    if ((UINTN)i_Twt + 1 > i_Rem)
    {
        EFI_STATUS i_Ret = _F_DStrReserveW(Str, i_Twt);
        if (i_Ret != EFI_SUCCESS)
            return i_Ret;

        i_Twt = _F_StrFormatVW(Str->s_Str + Str->s_End, Str->s_Cap - Str->s_End, Format, VA);
    }

    Str->s_End += i_Twt;
    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DStrFormatA(_T_STRDA * Str, const CHAR8 * Format, ...)
{
    VA_LIST        i_VA;

    VA_START(i_VA, Format);
    EFI_STATUS i_Ret = _F_DStrFormatVA(Str, Format, i_VA);
    VA_END(i_VA);

    return i_Ret;
}

EFI_STATUS EFIAPI _F_DStrFormatW(_T_STRDW * Str, const CHAR16 * Format, ...)
{
    VA_LIST        i_VA;

    VA_START(i_VA, Format);
    EFI_STATUS i_Ret = _F_DStrFormatVW(Str, Format, i_VA);
    VA_END(i_VA);

    return i_Ret;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_DStrCopyA(_T_STRDA * Str)
{
    if (Str->s_End == 0)
        return NULL;

    const UINTN i_Sz = Str->s_End + 1;

    CHAR8 * i_Str = _F_AllocatePool(i_Sz);
    if (i_Str == NULL)
        return NULL;

    memcpy(i_Str, Str->s_Str, i_Sz);
    return i_Str;
}

CHAR16 * EFIAPI _F_DStrCopyW(_T_STRDW * Str)
{
    if (Str->s_End == 0)
        return NULL;

    const UINTN i_Sz = (Str->s_End + 1) * sizeof(CHAR16);

    CHAR16 * i_Str = _F_AllocatePool(i_Sz);
    if (i_Str == NULL)
        return NULL;

    memcpy(i_Str, Str->s_Str, i_Sz);
    return i_Str;
}

//------------------------------------------------------------------------------

CHAR8 * EFIAPI _F_DStrExtractA(_T_STRDA * Str)
{
    if (Str->s_End == 0)
    {
        if (Str->s_Str)
            _F_FreePool(Str->s_Str);
        memset(Str, 0, sizeof(_T_STRDA));
        return NULL;
    }

    CHAR8 * i_Str = Str->s_Str;

    if (Str->s_End + 1 != Str->s_Cap)
    {
        const UINTN i_Sz = Str->s_End + 1;
        CHAR8 * i_NewStr = _F_AllocatePool(i_Sz);

        if (i_NewStr)
        {
            memcpy(i_NewStr, i_Str, i_Sz);
            _F_FreePool(i_Str);
            i_Str = i_NewStr;
        }
    }

    memset(Str, 0, sizeof(_T_STRDA));
    return i_Str;
}

CHAR16 * EFIAPI _F_DStrExtractW(_T_STRDW * Str)
{
    if (Str->s_End == 0)
    {
        if (Str->s_Str)
            _F_FreePool(Str->s_Str);
        memset(Str, 0, sizeof(_T_STRDW));
        return NULL;
    }

    CHAR16 * i_Str = Str->s_Str;

    if (Str->s_End + 1 != Str->s_Cap)
    {
        const UINTN i_Sz = (Str->s_End + 1) * sizeof(CHAR16);
        CHAR16 * i_NewStr = _F_AllocatePool(i_Sz);

        if (i_NewStr)
        {
            memcpy(i_NewStr, i_Str, i_Sz);
            _F_FreePool(i_Str);
            i_Str = i_NewStr;
        }
    }

    memset(Str, 0, sizeof(_T_STRDW));
    return i_Str;
}

//------------------------------------------------------------------------------

VOID EFIAPI _F_DStrCleanupA(_T_STRDA * Str)
{
    if (Str->s_Str)
        _F_FreePool(Str->s_Str);

    memset(Str, 0, sizeof(_T_STRDA));
}

VOID EFIAPI _F_DStrCleanupW(_T_STRDW * Str)
{
    if (Str->s_Str)
        _F_FreePool(Str->s_Str);

    memset(Str, 0, sizeof(_T_STRDW));
}

//------------------------------------------------------------------------------
