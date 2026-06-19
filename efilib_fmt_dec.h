//------------------------------------------------------------------------------
// @file
// EFILIB - Helpers for Formating Integer to ANSI/UCS-2 Decimal String
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FMT_DEC
#define _H_EFILIB_FMT_DEC
//------------------------------------------------------------------------------
#include <efi_platform.h>
#include <efilib_fmt_def.h>
//------------------------------------------------------------------------------

#ifdef MACHINE_32
#define _M_FMT_SNtoDecA(Out, Count, In, Fmt) _F_FMT_S32toDecA(Out, Count, In, Fmt);
#define _M_FMT_SNtoDecW(Out, Count, In, Fmt) _F_FMT_S32toDecW(Out, Count, In, Fmt);
#define _M_FMT_UNtoDecA(Out, Count, In, Fmt) _F_FMT_U32toDecA(Out, Count, In, Fmt);
#define _M_FMT_UNtoDecW(Out, Count, In, Fmt) _F_FMT_U32toDecW(Out, Count, In, Fmt);
#else
#define _M_FMT_SNtoDecA(Out, Count, In, Fmt) _F_FMT_S64toDecA(Out, Count, In, Fmt);
#define _M_FMT_SNtoDecW(Out, Count, In, Fmt) _F_FMT_S64toDecW(Out, Count, In, Fmt);
#define _M_FMT_UNtoDecA(Out, Count, In, Fmt) _F_FMT_U64toDecA(Out, Count, In, Fmt);
#define _M_FMT_UNtoDecW(Out, Count, In, Fmt) _F_FMT_U64toDecW(Out, Count, In, Fmt);
#endif

UINTN EFIAPI _F_FMT_S32toDecA(CHAR8 *Out, UINTN Count, SINT32 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_S32toDecW(CHAR16 *Out, UINTN Count, SINT32 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_S64toDecA(CHAR8 *Out, UINTN Count, SINT64 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_S64toDecW(CHAR16 *Out, UINTN Count, SINT64 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U32toDecA(CHAR8 *Out, UINTN Count, UINT32 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U32toDecW(CHAR16 *Out, UINTN Count, UINT32 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U64toDecA(CHAR8 *Out, UINTN Count, UINT64 In, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U64toDecW(CHAR16 *Out, UINTN Count, UINT64 In, _S_FMT_Str *Fmt);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FMT_DEC
//------------------------------------------------------------------------------
