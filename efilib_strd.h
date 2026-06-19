//------------------------------------------------------------------------------
// @file
// ANSI/UCS-2 Dynamic String functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_STRD
#define _H_EFILIB_STRD
//------------------------------------------------------------------------------
#include <efilib_mem.h>
//------------------------------------------------------------------------------

#define _D_STRD_Page  128
#define _D_STRD_Empty { 0, 0, NULL }

//------------------------------------------------------------------------------

typedef struct _S_STRDA {
    UINTN     s_End;
    UINTN     s_Cap;
    CHAR8   * s_Str;
} _T_STRDA;

typedef struct _S_STRDW {
    UINTN     s_End;
    UINTN     s_Cap;
    CHAR16  * s_Str;
} _T_STRDW;

//------------------------------------------------------------------------------

// Create empty space of ReserveLen + 1 elements in STRD struct, or fail
static EFI_STATUS EFIAPI _F_DStrReserveA(_T_STRDA * Str, UINTN ReserveLen)
{
    const UINTN i_NewSz = ((Str->s_End + ReserveLen + _D_STRD_Page) / _D_STRD_Page) * _D_STRD_Page;
    CHAR8 * i_NewStr = _F_ReallocatePool(Str->s_Str, Str->s_End, i_NewSz);

    if (i_NewStr == NULL)
        return EFI_OUT_OF_RESOURCES;

    Str->s_Cap = i_NewSz;
    Str->s_Str = i_NewStr;
    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI _F_DStrReserveW(_T_STRDW * Str, UINTN ReserveLen)
{
    const UINTN i_NewSz = ((Str->s_End + ReserveLen + _D_STRD_Page) / _D_STRD_Page) * _D_STRD_Page;
    CHAR16 * i_NewStr = _F_ReallocatePool(Str->s_Str, Str->s_End, i_NewSz * sizeof(CHAR16));

    if (i_NewStr == NULL)
        return EFI_OUT_OF_RESOURCES;

    Str->s_Cap = i_NewSz;
    Str->s_Str = i_NewStr;
    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------

// Append string contained in In to STRD struct
EFI_STATUS EFIAPI _F_DStrAppendA(_T_STRDA * Str, const CHAR8 * In);
EFI_STATUS EFIAPI _F_DStrAppendW(_T_STRDW * Str, const CHAR16 * In);

// Format string and append result to STRD struct
EFI_STATUS EFIAPI _F_DStrFormatVA(_T_STRDA * Str, const CHAR8 * Format, VA_LIST VA);
EFI_STATUS EFIAPI _F_DStrFormatVW(_T_STRDW * Str, const CHAR16 * Format, VA_LIST VA);

// Format string and append result to STRD struct
EFI_STATUS EFIAPI _F_DStrFormatA(_T_STRDA * Str, const CHAR8 * Format, ...);
EFI_STATUS EFIAPI _F_DStrFormatW(_T_STRDW * Str, const CHAR16 * Format, ...);

// Create copy of string contained in STRD struct and pass it as result
CHAR8 * EFIAPI _F_DStrCopyA(_T_STRDA * Str);
CHAR16 * EFIAPI _F_DStrCopyW(_T_STRDW * Str);

// Extract string in STRD struct, removing it from STRD struct and pass it as result
CHAR8 * EFIAPI _F_DStrExtractA(_T_STRDA * Str);
CHAR16 * EFIAPI _F_DStrExtractW(_T_STRDW * Str);

// Free and zero contents of STRD struct
VOID EFIAPI _F_DStrCleanupA(_T_STRDA * Str);
VOID EFIAPI _F_DStrCleanupW(_T_STRDW * Str);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_DSTR
//------------------------------------------------------------------------------
