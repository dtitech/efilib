//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_Defs
#define _H_EFI_HII_Defs
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_PACKAGE_TYPE_ALL            0x00
#define EFI_HII_PACKAGE_TYPE_GUID           0x01
#define EFI_HII_PACKAGE_FORMS               0x02
#define EFI_HII_PACKAGE_STRINGS             0x04
#define EFI_HII_PACKAGE_FONTS               0x05
#define EFI_HII_PACKAGE_IMAGES              0x06
#define EFI_HII_PACKAGE_SIMPLE_FONTS        0x07
#define EFI_HII_PACKAGE_DEVICE_PATH         0x08
#define EFI_HII_PACKAGE_KEYBOARD_LAYOUT     0x09
#define EFI_HII_PACKAGE_ANIMATIONS          0x0A
#define EFI_HII_PACKAGE_END                 0xDF
#define EFI_HII_PACKAGE_TYPE_SYSTEM_BEGIN   0xE0
#define EFI_HII_PACKAGE_TYPE_SYSTEM_END     0xFF

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_PACKAGE_HEADER {
    UINT32                        Length:24; // Size of package including header
    UINT32                        Type:8;
    // UINT8                      Data[];
} EFI_HII_PACKAGE_HEADER;

typedef struct _EFI_HII_PACKAGE_LIST_HEADER {
    EFI_GUID                      PackageListGuid;
    UINT32                        PackageLength;
} EFI_HII_PACKAGE_LIST_HEADER;

typedef struct _EFI_HII_RGB_PIXEL {
    UINT8                         b;
    UINT8                         g;
    UINT8                         r;
} EFI_HII_RGB_PIXEL;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_Defs
//------------------------------------------------------------------------------
