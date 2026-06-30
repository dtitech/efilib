//------------------------------------------------------------------------------
// @file
// EFI System Management Mode RSC Handler Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_RSC_HANDLER_PROTOCOL
#define _H_EFI_SMM_RSC_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_status_code_data.h>
//------------------------------------------------------------------------------

#define EFI_SMM_RSC_HANDLER_PROTOCOL_GUID   { 0x2FF29FA7, 0x5E80, 0x4ED9, { 0xB3, 0x80, 0x01, 0x7D, 0x3C, 0x55, 0x4F, 0xF4 } }

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMM_RSC_HANDLER_CALLBACK)(IN EFI_STATUS_CODE_TYPE CodeType, IN EFI_STATUS_CODE_VALUE Value, IN UINT32 Instance, IN EFI_GUID *CallerId, IN EFI_STATUS_CODE_DATA *Data);

typedef EFI_STATUS (EFIAPI *EFI_SMM_RSC_HANDLER_REGISTER)(IN EFI_SMM_RSC_HANDLER_CALLBACK Callback);
typedef EFI_STATUS (EFIAPI *EFI_SMM_RSC_HANDLER_UNREGISTER)(IN EFI_SMM_RSC_HANDLER_CALLBACK Callback);

//------------------------------------------------------------------------------

typedef struct _EFI_SMM_RSC_HANDLER_PROTOCOL {
    EFI_SMM_RSC_HANDLER_REGISTER       Register;
    EFI_SMM_RSC_HANDLER_UNREGISTER     Unregister;
} EFI_SMM_RSC_HANDLER_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_RSC_HANDLER_PROTOCOL
//------------------------------------------------------------------------------
