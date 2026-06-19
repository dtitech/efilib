//------------------------------------------------------------------------------
// @file
// EFILIB - Stack protector
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_stackp.h"
//------------------------------------------------------------------------------
#include <efilib_debug.h>
#include <efilib_global.h>
//------------------------------------------------------------------------------

// Stack cookie
#if defined(__SSP__)
#ifndef STACK_COOKIE_VALUE
#ifdef MACHINE64
#define STACK_COOKIE_VALUE             0xB00BBABEDEADBEEFllu
#else
#define STACK_COOKIE_VALUE             0xBAADBABElu
#endif
#endif
#endif

//------------------------------------------------------------------------------

extern EFI_EXIT              gExit;

//------------------------------------------------------------------------------

// Abort on stack check failure
#if defined(__SSP__)
VOID                       * __stack_chk_guard = (VOID *)(STACK_COOKIE_VALUE);

_M_NORETURN void EFIAPI __stack_chk_fail(void)
{
    #ifdef _DEBUG
    EFI_STATUS i_Ret;
    #endif

    // Report failure (when debugging)
    _M_DEBUG_PrintF("Stack check failed (cookie %p)", __stack_chk_guard);

    // Attempt to exit cleanly with an error status
    if (gExit)
    {
        #ifdef _DEBUG
	    i_Ret = gExit(gIH, EFI_COMPROMISED_DATA, 0, NULL);
        _M_DEBUG_PrintF("Stack check exit failed: %r", i_Ret);
        #else
	    gExit(gIH, EFI_COMPROMISED_DATA, 0, NULL);
        #endif
    }
    else
        _M_DEBUG_Print("Stack check exit not set");

    // If the exit fails for any reason, lock the system
    while ( 1 ) {}
}
#endif

//------------------------------------------------------------------------------
