//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Device Path Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_DEVICE_PATH_PACKAGE
#define _H_EFI_HII_DEVICE_PATH_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_DEVICE_PATH_PACKAGE {
    EFI_HII_PACKAGE_HEADER                  Header;
    UINT8                                   DevicePath[];
} EFI_HII_DEVICE_PATH_PACKAGE;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_DEVICE_PATH_PACKAGE
//------------------------------------------------------------------------------
