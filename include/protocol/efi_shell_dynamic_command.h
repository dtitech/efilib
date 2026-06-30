//------------------------------------------------------------------------------
// @file
// EFI Shell Dynamic Command Protocol
// ADDED: UEFI Shell 2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL
#define _H_EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_shell_parameters.h>
//------------------------------------------------------------------------------

#define EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL_GUID  { 0x3C7200E9, 0x005F, 0x4EA4, { 0x87, 0xDE, 0xA3, 0xDF, 0xAC, 0x8A, 0x27, 0xC3 } }

//------------------------------------------------------------------------------

struct _EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL;
typedef struct _EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI * SHELL_COMMAND_HANDLER)(IN EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL *This, IN EFI_SYSTEM_TABLE *SystemTable, IN EFI_SHELL_PARAMETERS_PROTOCOL *ShellParameters, IN EFI_SHELL_PROTOCOL *Shell);
typedef CHAR16* (EFIAPI * SHELL_COMMAND_GETHELP)(IN EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL *This, IN CONST CHAR8 *Language);

//------------------------------------------------------------------------------

struct _EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL {
    CONST CHAR16            *CommandName;
    SHELL_COMMAND_HANDLER    Handler;
    SHELL_COMMAND_GETHELP    GetHelp;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SHELL_DYNAMIC_COMMAND_PROTOCOL
//------------------------------------------------------------------------------
