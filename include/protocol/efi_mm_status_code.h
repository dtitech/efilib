//------------------------------------------------------------------------------
// @file
// EFI Management Mode Status Code Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_STATUS_CODE_PROTOCOL
#define _H_EFI_MM_STATUS_CODE_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_status_code_data.h>
//------------------------------------------------------------------------------

#define EFI_MM_STATUS_CODE_PROTOCOL_GUID    { 0x6AFD2B77, 0x98C1, 0x4ACD, { 0xA6, 0xF9, 0x8A, 0x94, 0x39, 0xDE, 0xF, 0xB1 } }

#define EFI_SMM_STATUS_CODE_PROTOCOL_GUID EFI_MM_STATUS_CODE_PROTOCOL_GUID

//------------------------------------------------------------------------------

struct _EFI_MM_STATUS_CODE_PROTOCOL;
typedef struct _EFI_MM_STATUS_CODE_PROTOCOL EFI_MM_STATUS_CODE_PROTOCOL;
typedef struct _EFI_MM_STATUS_CODE_PROTOCOL EFI_SMM_STATUS_CODE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_REPORT_STATUS_CODE)(IN CONST EFI_MM_STATUS_CODE_PROTOCOL *This, IN EFI_STATUS_CODE_TYPE CodeType, IN EFI_STATUS_CODE_VALUE Value, IN UINT32 Instance, IN CONST EFI_GUID *CallerId, IN EFI_STATUS_CODE_DATA *Data OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_MM_STATUS_CODE_PROTOCOL {
    EFI_MM_REPORT_STATUS_CODE     ReportStatusCode;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_STATUS_CODE_PROTOCOL
//------------------------------------------------------------------------------
