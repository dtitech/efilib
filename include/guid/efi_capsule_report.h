//------------------------------------------------------------------------------
// @file
// EFI Capsule Report
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CAPSULE_REPORT
#define _H_EFI_CAPSULE_REPORT
//------------------------------------------------------------------------------
#include <efi_runtime_services.h>
//------------------------------------------------------------------------------

#define EFI_CAPSULE_REPORT_GUID        { 0x39B68C46, 0xF7FB, 0x441B, {0xB6, 0xEC, 0x16, 0xB0, 0xF6, 0x98, 0x21, 0xF3 } }

#define REDFISH_DEFINED_JSON_SCHEMA    0xF000000

//------------------------------------------------------------------------------

typedef struct _EFI_CAPSULE_RESULT_VARIABLE_HEADER {
    UINT32              VariableTotalSize;
    UINT32              Reserved; //for alignment
    EFI_GUID            CapsuleGuid;
    EFI_TIME            CapsuleProcessed;
    EFI_STATUS          CapsuleStatus;
} EFI_CAPSULE_RESULT_VARIABLE_HEADER;

typedef struct _EFI_CAPSULE_RESULT_VARIABLE_FMP {
    UINT16              Version;
    UINT8               PayloadIndex;
    UINT8               UpdateImageIndex;
    EFI_GUID            UpdateImageTypeId;
    // CHAR16           CapsuleFileName[];
    // CHAR16           CapsuleTarget[];
} EFI_CAPSULE_RESULT_VARIABLE_FMP;

typedef struct _EFI_CAPSULE_RESULT_VARIABLE_JSON {
    UINT32              Version;
    UINT32              CapsuleId;
    UINT32              RespLength;
    UINT8               Resp[];
 } EFI_CAPSULE_RESULT_VARIABLE_JSON;

//------------------------------------------------------------------------------
#endif // _H_EFI_CAPSULE_REPORT
//------------------------------------------------------------------------------
