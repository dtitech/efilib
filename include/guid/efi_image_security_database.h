//------------------------------------------------------------------------------
// @file
// EFI Image Security Database
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IMAGE_SECURITY_DATABASE
#define _H_EFI_IMAGE_SECURITY_DATABASE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_IMAGE_SECURITY_DATABASE_GUID    { 0xD719B2CB, 0x3D3A, 0x4596, { 0xA3, 0xBC, 0xDA, 0xD0, 0x0E, 0x67, 0x65, 0x6F } }

#define EFI_IMAGE_SECURITY_DATABASE         L"db"
#define EFI_IMAGE_SECURITY_DATABASE1        L"dbx"
#define EFI_IMAGE_SECURITY_DATABASE2        L"dbt"
#define EFI_IMAGE_SECURITY_DATABASE3        L"dbr"

//------------------------------------------------------------------------------
#endif // _H_EFI_IMAGE_SECURITY_DATABASE
//------------------------------------------------------------------------------
