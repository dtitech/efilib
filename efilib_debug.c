//------------------------------------------------------------------------------
// @file
// Functions and definitions for Debuging
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_debug.h"
//------------------------------------------------------------------------------
#ifndef _DEBUG_OVERRIDE
//------------------------------------------------------------------------------
#include "efilib_console.h"
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DEBUG_Init(UINTN Capacity)
{
    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DEBUG_Print(const CHAR8 *Text)
{
    #ifdef _CONSOLE
    return _F_PrintA(gCE, Text);
    #else
    return EFI_UNSUPPORTED;
    #endif
}

EFI_STATUS EFIAPI _F_DEBUG_PrintFV(const CHAR8 *Format, VA_LIST VA)
{
    #ifdef _CONSOLE
    return _F_PrintFVA(gCE, Format, VA);
    #else
    return EFI_UNSUPPORTED;
    #endif
}

EFI_STATUS EFIAPI _F_DEBUG_PrintF(const CHAR8 *Format, ...)
{
    #ifdef _CONSOLE
    VA_LIST i_VA;

    VA_START(i_VA, Format);
    EFI_STATUS i_Ret = _F_PrintFVA(gCE, Format, i_VA);
    VA_END(i_VA);

    return i_Ret;
    #else
    return EFI_UNSUPPORTED;
    #endif
}

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
