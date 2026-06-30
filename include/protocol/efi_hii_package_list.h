//------------------------------------------------------------------------------
// @file
// EFI HII Package List Protocol
// ADDED: UEFI 2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_PACKAGE_LIST_PROTOCOL
#define _H_EFI_HII_PACKAGE_LIST_PROTOCOL
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_PACKAGE_LIST_PROTOCOL_GUID  { 0x6A1EE763, 0xD47A, 0x43B4, { 0xAA, 0xBE, 0xEF, 0x1D, 0xE2, 0xAB, 0x56, 0xFC } }

//------------------------------------------------------------------------------

typedef EFI_HII_PACKAGE_LIST_HEADER EFI_HII_PACKAGE_LIST_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_PACKAGE_LIST_PROTOCOL
//------------------------------------------------------------------------------
