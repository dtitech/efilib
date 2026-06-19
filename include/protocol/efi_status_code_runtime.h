//------------------------------------------------------------------------------
// @file
// EFI Status Code Runtime Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_STATUS_CODE_RUNTIME_PROTOCOL
#define _H_EFI_STATUS_CODE_RUNTIME_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <guid/efi_status_code_data.h>
//------------------------------------------------------------------------------

#define EFI_STATUS_CODE_RUNTIME_PROTOCOL_GUID { 0xD2B2B828, 0x0826, 0x48A7, { 0xB3, 0xDF, 0x98, 0x3C, 0x00, 0x60, 0x24, 0xF0 } }

//------------------------------------------------------------------------------

struct _EFI_STATUS_CODE_PROTOCOL;
typedef struct _EFI_STATUS_CODE_PROTOCOL EFI_STATUS_CODE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_REPORT_STATUS_CODE)(IN EFI_STATUS_CODE_TYPE Type, IN EFI_STATUS_CODE_VALUE Value, IN UINT32 Instance, IN CONST EFI_GUID *CallerId OPTIONAL, IN CONST EFI_STATUS_CODE_DATA *Data OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_STATUS_CODE_PROTOCOL {
    EFI_REPORT_STATUS_CODE             ReportStatusCode;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_STATUS_CODE_RUNTIME_PROTOCOL
//------------------------------------------------------------------------------
