//------------------------------------------------------------------------------
// @file
// EFILIB - Helpers for Formating Integer to ANSI/UCS-2 Hexadecimal String
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FMT_HEX
#define _H_EFILIB_FMT_HEX
//------------------------------------------------------------------------------
#include <efi_platform.h>
#include <efilib_fmt_def.h>
//------------------------------------------------------------------------------

#ifdef MACHINE_32
#define _M_FMT_UNtoHexA(Out, Count, In, Upper, Fmt) _F_FMT_U32toHexA(Out, Count, In, Upper, Fmt);
#define _M_FMT_UNtoHexW(Out, Count, In, Upper, Fmt) _F_FMT_U32toHexW(Out, Count, In, Upper, Fmt);
#else
#define _M_FMT_UNtoHexA(Out, Count, In, Upper, Fmt) _F_FMT_U64toHexA(Out, Count, In, Upper, Fmt);
#define _M_FMT_UNtoHexW(Out, Count, In, Upper, Fmt) _F_FMT_U64toHexW(Out, Count, In, Upper, Fmt);
#endif

UINTN EFIAPI _F_FMT_U32toHexA(CHAR8 *Out, UINTN Count, UINT32 In, BOOLEAN Upper, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U32toHexW(CHAR16 *Out, UINTN Count, UINT32 In, BOOLEAN Upper, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U64toHexA(CHAR8 *Out, UINTN Count, UINT64 In, BOOLEAN Upper, _S_FMT_Str *Fmt);
UINTN EFIAPI _F_FMT_U64toHexW(CHAR16 *Out, UINTN Count, UINT64 In, BOOLEAN Upper, _S_FMT_Str *Fmt);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FMT_HEX
//------------------------------------------------------------------------------
