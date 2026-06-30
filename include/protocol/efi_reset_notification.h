//------------------------------------------------------------------------------
// @file
// EFI Reset Notification Protocol
// ADDED: UEFI 2.7
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_RESET_NOTIFICATION_PROTOCOL
#define _H_EFI_RESET_NOTIFICATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_runtime_services.h>
//------------------------------------------------------------------------------

#define EFI_RESET_NOTIFICATION_PROTOCOL_GUID     { 0x9DA34AE0, 0xEAF9, 0x4BBF, { 0x8E, 0xC3, 0xFD, 0x60, 0x22, 0x6C, 0x44, 0xBE } }

//------------------------------------------------------------------------------

struct _EFI_RESET_NOTIFICATION_PROTOCOL;
typedef struct _EFI_RESET_NOTIFICATION_PROTOCOL EFI_RESET_NOTIFICATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_REGISTER_RESET_NOTIFY)(IN EFI_RESET_NOTIFICATION_PROTOCOL *This, IN EFI_RESET_SYSTEM *ResetFunction);
typedef EFI_STATUS (EFIAPI *EFI_UNREGISTER_RESET_NOTIFY)(IN EFI_RESET_NOTIFICATION_PROTOCOL *This, IN EFI_RESET_SYSTEM *ResetFunction);

//------------------------------------------------------------------------------

typedef struct _EFI_RESET_NOTIFICATION_PROTOCOL {
    EFI_REGISTER_RESET_NOTIFY          RegisterResetNotify;
    EFI_UNREGISTER_RESET_NOTIFY        UnRegisterResetNotify;
} EFI_RESET_NOTIFICATION_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_RESET_NOTIFICATION_PROTOCOL
//------------------------------------------------------------------------------
