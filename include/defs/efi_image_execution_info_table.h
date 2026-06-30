//------------------------------------------------------------------------------
// @file
// EFI Image Execution Info Table
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IMAGE_EXECUTION_INFO_TABLE
#define _H_EFI_IMAGE_EXECUTION_INFO_TABLE
//------------------------------------------------------------------------------
#include <guid/efi_image_security_database.h>
//------------------------------------------------------------------------------

#define EFI_IMAGE_EXECUTION_AUTH_UNTESTED        0x00000000
#define EFI_IMAGE_EXECUTION_AUTH_SIG_FAILED      0x00000001
#define EFI_IMAGE_EXECUTION_AUTH_SIG_PASSED      0x00000002
#define EFI_IMAGE_EXECUTION_AUTH_SIG_NOT_FOUND   0x00000003
#define EFI_IMAGE_EXECUTION_AUTH_SIG_FOUND       0x00000004
#define EFI_IMAGE_EXECUTION_POLICY_FAILED        0x00000005
#define EFI_IMAGE_EXECUTION_AUTHENTICATION       0x00000007
#define EFI_IMAGE_EXECUTION_INITIALIZED          0x00000008

//------------------------------------------------------------------------------

typedef UINT32 EFI_IMAGE_EXECUTION_ACTION;

typedef struct _EFI_IMAGE_EXECUTION_INFO {
    EFI_IMAGE_EXECUTION_ACTION    Action;
    UINT32                        InfoSize;
    // CHAR16                     Name[];
    // EFI_DEVICE_PATH_PROTOCOL   DevicePath;
    // EFI_SIGNATURE_LIST         Signature;
} EFI_IMAGE_EXECUTION_INFO;

typedef struct _EFI_IMAGE_EXECUTION_INFO_TABLE {
    UINTN                         NumberOfImages;
    EFI_IMAGE_EXECUTION_INFO      InformationInfo[]
} EFI_IMAGE_EXECUTION_INFO_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_IMAGE_EXECUTION_INFO_TABLE
//------------------------------------------------------------------------------
