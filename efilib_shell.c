//------------------------------------------------------------------------------
// @file
// Shell Main support
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifdef _CONSOLE
//------------------------------------------------------------------------------
#include "efilib_shell.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_lip.h>
//------------------------------------------------------------------------------

const EFI_GUID gEFI_SHELL_PROTOCOL_GUID			   = EFI_SHELL_PROTOCOL_GUID;
const EFI_GUID gEFI_SHELL_PARAMETERS_PROTOCOL_GUID = EFI_SHELL_PARAMETERS_PROTOCOL_GUID;

//------------------------------------------------------------------------------

EFI_SHELL_PROTOCOL              *gS         = NULL;
EFI_SHELL_PARAMETERS_PROTOCOL   *gS_Params  = NULL;
SHELL_FILE_HANDLE               *gSI        = NULL;
SHELL_FILE_HANDLE               *gSO        = NULL;
SHELL_FILE_HANDLE               *gSE        = NULL;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI EfiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS i_Ret;

    _F_GlobalInit(ImageHandle, SystemTable);

    gCI = gST->ConIn;
    gCO = gST->ConOut;
    gCE = gST->StdErr;

    i_Ret = _F_LIP_Init();
    if (i_Ret != EFI_SUCCESS)
    {
        _F_PrintFW(gCE, L"Unable to get own Image information, error '%r'" NEWLINE, i_Ret);
        return i_Ret;
    }

    EFI_HANDLE i_CurHnd = gLIP->ParentHandle;

    while (i_CurHnd != NULL)
    {
        i_Ret = gBS->HandleProtocol(i_CurHnd, (EFI_GUID *)&gEFI_SHELL_PROTOCOL_GUID, (VOID **)&gS);
        if (i_Ret != EFI_SUCCESS)
        {
            EFI_LOADED_IMAGE_PROTOCOL *i_LIP;

            i_Ret = gBS->HandleProtocol(i_CurHnd, (EFI_GUID *)&gEFI_LOADED_IMAGE_PROTOCOL_GUID, (VOID **)&i_LIP);
            if (i_Ret == EFI_SUCCESS)
            {
                i_CurHnd = i_LIP->ParentHandle;
            }
            else
                break;
        }
        else
            break;
    }

    if (gS == NULL)
    {
        _F_PrintFW(gCE, L"Unable to locate Shell protocol" NEWLINE);
        return EFI_NOT_FOUND;
    }

    i_Ret = gBS->HandleProtocol(gIH, (EFI_GUID *)&gEFI_SHELL_PARAMETERS_PROTOCOL_GUID, (VOID **)&gS_Params);
    if (i_Ret != EFI_SUCCESS)
    {
        _F_PrintFW(gCE, L"Unable to get Shell parameters, error '%r'" NEWLINE, i_Ret);
        return i_Ret;
    }

    gSI = gS_Params->StdIn;
    gSO = gS_Params->StdOut;
    gSE = gS_Params->StdErr;

    return ShellMain(gS_Params->Argc, gS_Params->Argv);
}

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
