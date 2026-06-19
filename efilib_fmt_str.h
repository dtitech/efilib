//------------------------------------------------------------------------------
// @file
// EFILIB - Format ANSI/UCS-2 String to ANSI/UCS-2 String
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FMT_STR
#define _H_EFILIB_FMT_STR
//------------------------------------------------------------------------------
#include <efi_platform.h>
#include <efilib_fmt_def.h>
//------------------------------------------------------------------------------

UINTN EFIAPI _F_FMT_ChrAtoA(CHAR8 *Out, UINTN Count, const CHAR8 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_ChrWtoW(CHAR16 *Out, UINTN Count, const CHAR16 In, _S_FMT_Str *Fmt);

UINTN EFIAPI _F_FMT_StrUtoU(CHAR8 *Out, UINTN Count, const CHAR8 *In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_StrUtoW(CHAR16 *Out, UINTN Count, const CHAR8 *In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_StrWtoU(CHAR8 *Out, UINTN Count, const CHAR16 *In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_StrWtoW(CHAR16 *Out, UINTN Count, const CHAR16 *In, _S_FMT_Str *Fmt);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FMT_STR
//------------------------------------------------------------------------------
