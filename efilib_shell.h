//------------------------------------------------------------------------------
// @file
// Shell Main support
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_SHELL
#define _H_EFILIB_SHELL
//------------------------------------------------------------------------------
#include <efilib_console.h>
#include <efilib_status.h>
#include <protocol/efi_loaded_image.h>
#include <protocol/efi_shell.h>
//------------------------------------------------------------------------------

#ifdef _CONSOLE
extern EFI_SHELL_PROTOCOL              *gS;
extern EFI_SHELL_PARAMETERS_PROTOCOL   *gS_Params;

EFI_STATUS EFIAPI EfiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable);

extern EFI_STATUS EFIAPI ShellMain(UINTN ArgC, CHAR16 ** ArgV);
#endif

//------------------------------------------------------------------------------
#endif // _H_EFILIB_GLOBAL
//------------------------------------------------------------------------------
