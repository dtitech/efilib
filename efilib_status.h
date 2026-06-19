//------------------------------------------------------------------------------
// @file
// EFILIB - Status utils
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_STATUS
#define _H_EFILIB_STATUS
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------

const CHAR8 * EFIAPI _F_EFI_StatusToStrTA(const EFI_STATUS Status);
const CHAR8 * EFIAPI _F_EFI_StatusToStrHA(const EFI_STATUS Status);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_STATUS
//------------------------------------------------------------------------------
