//------------------------------------------------------------------------------
// @file
// EFI Shell Parameters Protocol
// ADDED: UEFI Shell 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SHELL_PARAMETERS_PROTOCOL
#define _H_EFI_SHELL_PARAMETERS_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_shell.h>
//------------------------------------------------------------------------------

#define EFI_SHELL_PARAMETERS_PROTOCOL_GUID  { 0x752F3136, 0x4E16, 0x4FDC, { 0xA2, 0x2A, 0xE5, 0xF4, 0x68, 0x12, 0xF4, 0xCA } }

//------------------------------------------------------------------------------

typedef struct _EFI_SHELL_PARAMETERS_PROTOCOL {
   CHAR16                  **Argv;
   UINTN                     Argc;
   SHELL_FILE_HANDLE         StdIn;
   SHELL_FILE_HANDLE         StdOut;
   SHELL_FILE_HANDLE         StdErr;
} EFI_SHELL_PARAMETERS_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_SHELL_PARAMETERS_PROTOCOL
//------------------------------------------------------------------------------
