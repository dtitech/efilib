//------------------------------------------------------------------------------
// @file
// EFILIB - Console control functions and definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_CONSOLE
#define _H_EFILIB_CONSOLE
//------------------------------------------------------------------------------
#include <efilib_global.h>
//------------------------------------------------------------------------------

#ifdef _CONSOLE
extern EFI_SIMPLE_TEXT_INPUT_PROTOCOL	*gCI;
extern EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*gCO;
extern EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*gCE;

EFI_STATUS EFIAPI _F_ConsoleInit();
EFI_STATUS EFIAPI _F_ConsoleFinalize();

EFI_STATUS EFIAPI _F_PrintA(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Text);
EFI_STATUS EFIAPI _F_PrintW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Text);
EFI_STATUS EFIAPI _F_PrintFVA(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Format, VA_LIST VA);
EFI_STATUS EFIAPI _F_PrintFVW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Format, VA_LIST VA);
EFI_STATUS EFIAPI _F_PrintFA(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR8 *Format, ...);
EFI_STATUS EFIAPI _F_PrintFW(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *OP, const CHAR16 *Format, ...);
#endif

//------------------------------------------------------------------------------
#endif // _H_EFILIB_GLOBAL
//------------------------------------------------------------------------------
