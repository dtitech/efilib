//------------------------------------------------------------------------------
// @file
// EFILIB - Global functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_global.h"
//------------------------------------------------------------------------------
#include <efilib_debug.h>
//------------------------------------------------------------------------------

EFI_HANDLE                   gIH;
EFI_SYSTEM_TABLE           * gST;
EFI_BOOT_SERVICES          * gBS;
EFI_RUNTIME_SERVICES       * gRT;

//------------------------------------------------------------------------------

// Exit function
EFI_EXIT                     gExit     = NULL;

//------------------------------------------------------------------------------

int EFIAPI _F_CmpGUID(const EFI_GUID *GUID1, const EFI_GUID *GUID2)
{
    if (GUID1->Data1 != GUID2->Data1)
        return (int)(GUID1->Data1) - (int)(GUID2->Data1);

    if (GUID1->Data2 != GUID2->Data2)
        return (int)(GUID1->Data2) - (int)(GUID2->Data2);

    return memcmp(&(GUID1->Data3), &(GUID2->Data3), 10);
}

//------------------------------------------------------------------------------

void EFIAPI _F_GlobalInit(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    gIH = ImageHandle;
    gST = SystemTable;
    gBS = SystemTable->BootServices;
    gRT = SystemTable->RuntimeServices;

    // Store abort function pointer
    gExit = gBS->Exit;
}

EFI_STATUS EFIAPI _F_Exit(EFI_STATUS ExitStatus)
{
    return gExit(gIH, ExitStatus, 0, NULL);
}

//------------------------------------------------------------------------------
