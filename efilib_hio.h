//------------------------------------------------------------------------------
// @file
// EFILIB - Human Input/Output functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_HIO
#define _H_EFILIB_HIO
//------------------------------------------------------------------------------
#include "efilib_global.h"
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI EFI_HIO_GetKey(EFI_INPUT_KEY *Key);
EFI_STATUS EFIAPI EFI_HIO_GetKeyWait(EFI_INPUT_KEY *Key);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_HIO
//------------------------------------------------------------------------------
