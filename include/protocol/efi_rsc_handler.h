//------------------------------------------------------------------------------
// @file
// EFI Report Status Code Handler Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_RSC_HANDLER_PROTOCOL
#define _H_EFI_RSC_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_status_code_data.h>
//------------------------------------------------------------------------------

#define EFI_RSC_HANDLER_PROTOCOL_GUID  { 0x86212936, 0x0E76, 0x41C8, { 0xA0, 0x3A, 0x2A, 0xF2, 0xFC, 0x1C, 0x39, 0xE2 } }

//------------------------------------------------------------------------------

struct _EFI_RSC_HANDLER_PROTOCOL;
typedef struct _EFI_RSC_HANDLER_PROTOCOL EFI_RSC_HANDLER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_RSC_HANDLER_CALLBACK)(IN EFI_STATUS_CODE_TYPE CodeType, IN EFI_STATUS_CODE_VALUE Value, IN UINT32 Instance, IN EFI_GUID *CallerId, IN EFI_STATUS_CODE_DATA *Data);

typedef EFI_STATUS (EFIAPI *EFI_RSC_HANDLER_REGISTER)(IN EFI_RSC_HANDLER_CALLBACK Callback, IN EFI_TPL Tpl);
typedef EFI_STATUS (EFIAPI *EFI_RSC_HANDLER_UNREGISTER)(IN EFI_RSC_HANDLER_CALLBACK Callback);

//------------------------------------------------------------------------------

struct _EFI_RSC_HANDLER_PROTOCOL {
    EFI_RSC_HANDLER_REGISTER      Register;
    EFI_RSC_HANDLER_UNREGISTER    Unregister;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_RSC_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
