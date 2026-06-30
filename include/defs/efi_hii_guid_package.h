//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure GUID Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_GUID_PACKAGE
#define _H_EFI_HII_GUID_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_GUID_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
    EFI_GUID                                Guid;
    UINT8                                   Data[]; // Data per GUID definition may follow
} EFI_HII_GUID_PACKAGE_HDR;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_GUID_PACKAGE
//------------------------------------------------------------------------------
