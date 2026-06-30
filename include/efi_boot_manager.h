//------------------------------------------------------------------------------
// @file
// EFI Boot Manager definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BOOT_MANAGER
#define _H_EFI_BOOT_MANAGER
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

// Attributes
#define LOAD_OPTION_ACTIVE                  0x00000001
#define LOAD_OPTION_FORCE_RECONNECT         0x00000002
#define LOAD_OPTION_GRAPHICS                0x00000004 // DEPRECATED: UEFI 2.1B
#define LOAD_OPTION_HIDDEN                  0x00000008
#define LOAD_OPTION_CATEGORY                0x00001F00

#define LOAD_OPTION_CATEGORY_BOOT           0x00000000
#define LOAD_OPTION_CATEGORY_APP            0x00000100

// BootOptionSupport variable
#define EFI_BOOT_OPTION_SUPPORT_KEY         0x00000001
#define EFI_BOOT_OPTION_SUPPORT_APP         0x00000002
#define EFI_BOOT_OPTION_SUPPORT_SYSPREP     0x00000010
#define EFI_BOOT_OPTION_SUPPORT_COUNT       0x00000300

//------------------------------------------------------------------------------

typedef struct _EFI_LOAD_OPTION {
    UINT32                        Attributes;
    UINT16                        FilePathListLength;
    CHAR16                        Description[];
    // EFI_DEVICE_PATH_PROTOCOL     FilePathList[];
    // UINT8                        OptionalData[];
} EFI_LOAD_OPTION;

typedef union _EFI_BOOT_KEY_DATA {
    struct {
        UINT32                    Revision:8;
        UINT32                    ShiftPressed:1;
        UINT32                    ControlPressed:1;
        UINT32                    AltPressed:1;
        UINT32                    LogoPressed:1;
        UINT32                    MenuPressed:1;
        UINT32                    SysReqPressed:1;
        UINT32                    Reserved:16;
        UINT32                    InputKeyCount:2;
    } Options;
    UINT32                        PackedValue;
} EFI_BOOT_KEY_DATA;

typedef struct _EFI_KEY_OPTION {
    EFI_BOOT_KEY_DATA             KeyData;
    UINT32                        BootOptionCrc;
    UINT16                        BootOption;
    // EFI_INPUT_KEY                Keys[];
} EFI_KEY_OPTION;

//------------------------------------------------------------------------------
#endif // _H_EFI_BOOT_MANAGER
//------------------------------------------------------------------------------
