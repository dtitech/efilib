//------------------------------------------------------------------------------
// @file
// EFILIB - Console control functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_global.h"
//------------------------------------------------------------------------------
#ifdef _CONSOLE
//------------------------------------------------------------------------------
#include <efilib_mem.h>
#include <efilib_str.h>
#include <efilib_fmt.h>
//------------------------------------------------------------------------------

EFI_SIMPLE_TEXT_INPUT_PROTOCOL	*gCI;
EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*gCO;
EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*gCE;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_ConsoleInit()
{
    if (gST == NULL)
        return EFI_NOT_READY;

    gCI = gST->ConIn;
    gCO = gST->ConOut;
    gCE = gST->StdErr;

    return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_ConsoleFinalize()
{
    gCI = NULL;
    gCO = NULL;
    gCE = NULL;

    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI CON_CHAR8to16(CHAR16 **Out, const CHAR8 *In)
{
    CHAR16       * i_Out;
    CHAR8        * i_In      = (CHAR8 *)In;
    const UINTN    i_Len     = _F_StrLenU(i_In);

    i_Out = (CHAR16 *)_F_AllocatePool((i_Len + 1) * sizeof(CHAR16));
    if (!i_Out)
        return EFI_OUT_OF_RESOURCES;

    *Out = i_Out;

    while (*i_In != 0)
    {
        if (*((BYTE *)i_In) < 0x80)
        {
            *i_Out = *i_In;
            i_In++;
        }
        else
            i_In += _F_CharU2W(i_Out, i_In);
        i_Out++;
    }

    *i_Out = 0;

    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI CON_Print(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Text)
{
    CHAR16  * i_Text;

    EFI_STATUS i_Ret = CON_CHAR8to16(&i_Text, Text);
    if (i_Ret == EFI_SUCCESS)
    {
        i_Ret = OP->OutputString(OP, (CHAR16 *)i_Text);
        gBS->FreePool(i_Text);
    }

    return i_Ret;
}

static EFI_STATUS EFIAPI CON_PrintW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Text)
{
    return OP->OutputString(OP, (CHAR16 *)Text);
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_PrintA(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Text)
{
    if (OP != NULL)
        return CON_Print(OP, Text);

    return EFI_DEVICE_ERROR;
}

EFI_STATUS EFIAPI _F_PrintW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Text)
{
    if (OP != NULL)
        return CON_PrintW(OP, Text);

    return EFI_DEVICE_ERROR;
}

EFI_STATUS EFIAPI _F_PrintFVA(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Format, VA_LIST VA)
{
    if (OP != NULL)
    {
        CHAR8      i_IBuf[128];
        CHAR8    * i_Buf          = (CHAR8 *)&i_IBuf;
        VA_LIST    i_VA;

        VA_COPY(i_VA, VA);
        SINTN i_FRet = _F_StrFormatVA(i_Buf, 128, Format, i_VA);
        VA_END(i_VA);

        if (i_FRet + 1 > 128)
        {
            UINTN i_Size = (UINTN)i_FRet + 1;

            i_Buf = (CHAR8 *)_F_AllocatePool(i_Size * sizeof(CHAR8));
            if (!i_Buf)
                return EFI_OUT_OF_RESOURCES;

            VA_COPY(i_VA, VA);
            i_FRet = _F_StrFormatVA(i_Buf, i_Size, Format, i_VA);
            VA_END(i_VA);

            if (i_FRet + 1 > (SINTN)i_Size)
                return EFI_BAD_BUFFER_SIZE;
        }

        if (i_FRet < 0)
            return EFI_INVALID_PARAMETER;

        EFI_STATUS i_Ret = _F_PrintA(OP, i_Buf);
        if (i_Buf != (CHAR8 *)&i_IBuf)
            gBS->FreePool(i_Buf);
        return i_Ret;
    }

    return EFI_DEVICE_ERROR;
}

EFI_STATUS EFIAPI _F_PrintFVW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Format, VA_LIST VA)
{
    if (OP != NULL)
    {
        CHAR16     i_IBuf[128];
        CHAR16   * i_Buf          = (CHAR16 *)&i_IBuf;
        VA_LIST    i_VA;

        VA_COPY(i_VA, VA);
        SINTN i_FRet = _F_StrFormatVW(i_Buf, 128, Format, i_VA);
        VA_END(i_VA);

        if (i_FRet + 1 > 128)
        {
            UINTN i_Size = (UINTN)i_FRet + 1;

            i_Buf = (CHAR16 *)_F_AllocatePool(i_Size * sizeof(CHAR16));
            if (!i_Buf)
                return EFI_OUT_OF_RESOURCES;

            VA_COPY(i_VA, VA);
            i_FRet = _F_StrFormatVW(i_Buf, i_Size, Format, i_VA);
            VA_END(i_VA);

            if (i_FRet + 1 > (SINTN)i_Size)
                return EFI_BAD_BUFFER_SIZE;
        }

        if (i_FRet < 0)
            return EFI_INVALID_PARAMETER;

        EFI_STATUS i_Ret = _F_PrintW(OP, i_Buf);
        if (i_Buf != (CHAR16 *)&i_IBuf)
            gBS->FreePool(i_Buf);
        return i_Ret;
    }

    return EFI_DEVICE_ERROR;
}

EFI_STATUS EFIAPI _F_PrintFA(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Format, ...)
{
    VA_LIST i_VA;

    VA_START(i_VA, Format);
    EFI_STATUS i_Ret = _F_PrintFVA(OP, Format, i_VA);
    VA_END(i_VA);

    return i_Ret;
}

EFI_STATUS EFIAPI _F_PrintFW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Format, ...)
{
    VA_LIST i_VA;

    VA_START(i_VA, Format);
    EFI_STATUS i_Ret = _F_PrintFVW(OP, Format, i_VA);
    VA_END(i_VA);

    return i_Ret;
}

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
