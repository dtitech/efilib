//------------------------------------------------------------------------------
// @file
// EFI AMI Keycode Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_AMI_KEYCODE_PROTOCOL
#define _H_EFI_AMI_KEYCODE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------
#include <protocol/efi_simple_text_input_ex.h>
#include <protocol/efi_hii_database.h>
//------------------------------------------------------------------------------

// 0ADFB62D-FF74-484C-8944-F85C4BEA87A8
#define AMI_EFIKEYCODE_PROTOCOL_GUID { 0x0ADFB62D, 0xFF74, 0x484C, { 0x89, 0x44, 0xF8, 0x5C, 0x4B, 0xEA, 0x87, 0xA8 } }
 
#ifndef AMI_KEY_STATE_EXPOSED
#define AMI_KEY_STATE_EXPOSED  0x40
#endif

//------------------------------------------------------------------------------

typedef struct _AMI_EFI_KEY_DATA {
    EFI_INPUT_KEY                           Key;
    EFI_KEY_STATE                           KeyState;
    EFI_KEY                                 EfiKey;
    UINT8                                   EfiKeyIsValid;
    UINT8                                   PS2ScanCode;
    UINT8                                   PS2ScanCodeIsValid;
} AMI_EFI_KEY_DATA;

struct _AMI_EFIKEYCODE_PROTOCOL;
typedef struct _AMI_EFIKEYCODE_PROTOCOL AMI_EFIKEYCODE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *AMI_READ_EFI_KEY)(IN AMI_EFIKEYCODE_PROTOCOL *This, OUT AMI_EFI_KEY_DATA *KeyData);
typedef EFI_STATUS (EFIAPI *AMI_RESET_EX)(IN AMI_EFIKEYCODE_PROTOCOL *This, IN BOOLEAN ExtendedVerification);

//------------------------------------------------------------------------------
 
struct _AMI_EFIKEYCODE_PROTOCOL {
    AMI_RESET_EX                            Reset;
    AMI_READ_EFI_KEY                        ReadEfikey;
    EFI_EVENT                               WaitForKeyEx;
    EFI_SET_STATE                           SetState;
    EFI_REGISTER_KEYSTROKE_NOTIFY           RegisterKeyNotify;
    EFI_UNREGISTER_KEYSTROKE_NOTIFY         UnregisterKeyNotify;
};
 
//------------------------------------------------------------------------------
#endif // _H_EFI_AMI_KEYCODE_PROTOCOL
//------------------------------------------------------------------------------
