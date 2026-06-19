//------------------------------------------------------------------------------
// @file
// EFI Shell Interface Protocol
//
// Copyright (c) 2006 - 2010, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//
//------------------------------------------------------------------------------
// This is based on ShellPkg/Include/Protocol/EfiShellInterface.h from EDK II.
//------------------------------------------------------------------------------
#ifndef _H_EFI_SHELL_INTERFACE_PROTOCOL
#define _H_EFI_SHELL_INTERFACE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_system_table.h>
#include <protocol/efi_loaded_image.h>
#include <protocol/efi_file.h>
//------------------------------------------------------------------------------

#define SHELL_INTERFACE_PROTOCOL_GUID  { 0x47C7B223, 0xC42A, 0x11D2, { 0x8E, 0x57, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B} }

//------------------------------------------------------------------------------

// Bit definitions for EFI_SHELL_ARG_INFO
typedef enum {
    ARG_NO_ATTRIB            = (0),
    ARG_IS_QUOTED            = (1 << 0),
    ARG_PARTIALLY_QUOTED     = (1 << 1),
    ARG_FIRST_HALF_QUOTED    = (1 << 2),
    ARG_FIRST_CHAR_IS_ESC    = (1 << 3)
} EFI_SHELL_ARG_INFO_TYPES;

// Attributes for an argument.
typedef struct _EFI_SHELL_ARG_INFO {
    UINT32  Attributes;
} EFI_SHELL_ARG_INFO;

// This protocol provides access to additional information about a shell application.
typedef struct _EFI_SHELL_INTERFACE {
    // Handle back to original image handle & image information.
    EFI_HANDLE                    ImageHandle;
    EFI_LOADED_IMAGE_PROTOCOL    *Info;
    // Parsed arg list converted more C-like format.
    CHAR16                      **Argv;
    UINTN                         Argc;
    // Storage for file redirection args after parsing.
    CHAR16                      **RedirArgv;
    UINTN                         RedirArgc;
    // A file style handle for console io.
    EFI_FILE_HANDLE              *StdIn;
    EFI_FILE_HANDLE              *StdOut;
    EFI_FILE_HANDLE              *StdErr;
    // List of attributes for each argument.
    EFI_SHELL_ARG_INFO           *ArgInfo;
    // Whether we are echoing.
    BOOLEAN                       EchoOn;
} EFI_SHELL_INTERFACE;

//------------------------------------------------------------------------------
#endif // _H_EFI_SHELL_INTERFACE_PROTOCOL
//------------------------------------------------------------------------------
