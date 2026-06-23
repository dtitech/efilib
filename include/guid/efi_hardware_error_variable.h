//------------------------------------------------------------------------------
// @file
// EFI Hardware Error Variable GUID
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HARDWARE_ERROR_VARIABLE
#define _H_EFI_HARDWARE_ERROR_VARIABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_HARDWARE_ERROR_VARIABLE    { 0x414E6BDD, 0xE47B, 0x47CC, { 0xB2, 0x44, 0xBB, 0x61, 0x02, 0x0C, 0xF5, 0x16 } }

//------------------------------------------------------------------------------

// "HwErrRec" (NV,BS,RT,HR) EFI_CPER
// A hardware error record. #### is a printed hex value. No 0x or h is included in the hex value
#define EFI_HW_ERR_REC_VARIABLE_PREFIX                "HwErrRec"

//------------------------------------------------------------------------------
#endif // _H_EFI_HARDWARE_ERROR_VARIABLE
//------------------------------------------------------------------------------
