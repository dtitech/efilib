//------------------------------------------------------------------------------
// @file
// EFI System Resource Table
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SYSTEM_RESOURCE_TABLE
#define _H_EFI_SYSTEM_RESOURCE_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SYSTEM_RESOURCE_TABLE_GUID { 0xB122A263, 0x3661, 0x4F68, { 0x99, 0x29, 0x78, 0xF8, 0xB0, 0xD6, 0x21, 0x80 } }

// Current Entry Version
#define EFI_SYSTEM_RESOURCE_TABLE_FIRMWARE_RESOURCE_VERSION     1

// Firmware Type Definitions
#define ESRT_FW_TYPE_UNKNOWN                                    0x00000000
#define ESRT_FW_TYPE_SYSTEMFIRMWARE                             0x00000001
#define ESRT_FW_TYPE_DEVICEFIRMWARE                             0x00000002
#define ESRT_FW_TYPE_UEFIDRIVER                                 0x00000003

// Last Attempt Status Values
#define LAST_ATTEMPT_STATUS_SUCCESS                             0x00000000
#define LAST_ATTEMPT_STATUS_ERROR_UNSUCCESSFUL                  0x00000001
#define LAST_ATTEMPT_STATUS_ERROR_INSUFFICIENT_RESOURCES        0x00000002
#define LAST_ATTEMPT_STATUS_ERROR_INCORRECT_VERSION             0x00000003
#define LAST_ATTEMPT_STATUS_ERROR_INVALID_FORMAT                0x00000004
#define LAST_ATTEMPT_STATUS_ERROR_AUTH_ERROR                    0x00000005
#define LAST_ATTEMPT_STATUS_ERROR_PWR_EVT_AC                    0x00000006
#define LAST_ATTEMPT_STATUS_ERROR_PWR_EVT_BATT                  0x00000007
#define LAST_ATTEMPT_STATUS_ERROR_UNSATISFIED_DEPENDENCIES      0x00000008

// The LastAttemptStatus values of 0x1000 - 0x4000 are reserved for vendor usage.
#define LAST_ATTEMPT_STATUS_ERROR_UNSUCCESSFUL_VENDOR_RANGE_MIN 0x00001000
#define LAST_ATTEMPT_STATUS_ERROR_UNSUCCESSFUL_VENDOR_RANGE_MAX 0x00004000

//------------------------------------------------------------------------------

typedef struct _EFI_SYSTEM_RESOURCE_TABLE {
    UINT32                        FwResourceCount;
    UINT32                        FwResourceCountMax;
    UINT64                        FwResourceVersion;
    // EFI_SYSTEM_RESOURCE_ENTRY     Entries[];
} EFI_SYSTEM_RESOURCE_TABLE;

typedef struct _EFI_SYSTEM_RESOURCE_ENTRY {
    EFI_GUID                      FwClass;
    UINT32                        FwType;
    UINT32                        FwVersion;
    UINT32                        LowestSupportedFwVersion;
    UINT32                        CapsuleFlags;
    UINT32                        LastAttemptVersion;
    UINT32                        LastAttemptStatus;
} EFI_SYSTEM_RESOURCE_ENTRY;

//------------------------------------------------------------------------------
#endif // _H_EFI_SYSTEM_RESOURCE_TABLE
//------------------------------------------------------------------------------
