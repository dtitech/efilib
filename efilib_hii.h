//------------------------------------------------------------------------------
// @file
// Human Interface Infrastructure functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_HII_FUNCTIONS
#define _H_EFILIB_HII_FUNCTIONS
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_hii_database.h>
//------------------------------------------------------------------------------

typedef struct _S_HII_PackageListIter {
    EFI_HII_PACKAGE_LIST_HEADER * s_List;
    UINTN                         s_Offset;
} _T_HII_PackageListIter;

//------------------------------------------------------------------------------

extern const EFI_GUID gEFI_HII_DATABASE_PROTOCOL_GUID;
extern const EFI_GUID gEFI_HII_PACKAGE_LIST_PROTOCOL_GUID;

//------------------------------------------------------------------------------

EFI_STATUS _F_HII_GetPackageLists(const EFI_HII_DATABASE_PROTOCOL * Proto, UINT8 PackageType, const EFI_GUID * PackageGuid, EFI_HII_HANDLE ** List, UINTN * Count);
EFI_STATUS _F_HII_ExportPackageList(const EFI_HII_DATABASE_PROTOCOL * Proto, EFI_HII_HANDLE Handle, EFI_HII_PACKAGE_LIST_HEADER ** Buffer, UINTN * BufferSize);

EFI_HII_PACKAGE_HEADER * _F_HII_GetPackageListHeaderFirst(EFI_HII_PACKAGE_LIST_HEADER * List, _T_HII_PackageListIter * Iter);
EFI_HII_PACKAGE_HEADER * _F_HII_GetPackageListHeaderNext(_T_HII_PackageListIter * Iter);
EFI_STATUS _F_HII_GetPackageListHeaders(EFI_HII_PACKAGE_LIST_HEADER * List, EFI_HII_PACKAGE_HEADER *** Headers, UINTN * Count);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_HII_FUNCTIONS
//------------------------------------------------------------------------------
