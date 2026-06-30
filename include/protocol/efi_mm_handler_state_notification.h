//------------------------------------------------------------------------------
// @file
// EFI Management Mode Handler State Notification Protocol
// ADDED: PI 1.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_HANDLER_STATE_NOTIFICATION_PROTOCOL
#define _H_EFI_MM_HANDLER_STATE_NOTIFICATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_mm_system_table.h>
//------------------------------------------------------------------------------

#define EFI_MM_HANDLER_STATE_NOTIFICATION_PROTOCOL_GUID    { 0x30C8340F, 0x4C30, 0x41D9, { 0xBF, 0xAE, 0x44, 0x4A, 0xCB, 0x2C, 0x1F, 0x76 } }

//------------------------------------------------------------------------------

typedef enum _EFI_MM_HANDLER_STATE {
    HandlerRegistered,
    HandlerUnregistered,
} EFI_MM_HANDLER_STATE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_HANDLER_STATE_NOTIFY_FN)(IN EFI_MM_HANDLER_ENTRY_POINT Handler, IN CONST EFI_GUID *HandlerType OPTIONAL, IN EFI_MM_HANDLER_STATE HandlerState);

typedef EFI_STATUS (EFIAPI *EFI_MM_HANDLER_STATE_NOTIFIER_REGISTER)(IN EFI_MM_HANDLER_STATE_NOTIFY_FN Notifier, OUT VOID **Registration);
typedef EFI_STATUS (EFIAPI *EFI_MM_HANDLER_STATE_NOTIFIER_UNREGISTER)(IN VOID *Registration);

//------------------------------------------------------------------------------

typedef struct _EFI_MM_HANDLER_STATE_NOTIFICATION_PROTOCOL {
  EFI_MM_HANDLER_STATE_NOTIFIER_REGISTER    HandlerStateNotifierRegister;
  EFI_MM_HANDLER_STATE_NOTIFIER_UNREGISTER  HandlerStateNotifierUnregister;
} EFI_MM_HANDLER_STATE_NOTIFICATION_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_HANDLER_STATE_NOTIFICATION_PROTOCOL
//------------------------------------------------------------------------------
