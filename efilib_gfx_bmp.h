//------------------------------------------------------------------------------
// @file
// EFILIB - BMP file decoder/encoder
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_GFX_BMP
#define _H_EFILIB_GFX_BMP
//------------------------------------------------------------------------------
#include <efilib_gfx.h>
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_GFX_BMP_Decode(_T_GFX_Image * Output, void * Input, UINTN Size);
EFI_STATUS EFIAPI _F_GFX_BMP_Encode(void **Output, UINTN *Size, _T_GFX_Image * Input, _T_MemAlloc FnAlloc);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_GFX_BMP
//------------------------------------------------------------------------------
