//------------------------------------------------------------------------------
// @file
// EFILIB - Graphic manipulation functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_GFX
#define _H_EFILIB_GFX
//------------------------------------------------------------------------------
#include "efilib_global.h"
#include <protocol/efi_graphics_output.h>
//------------------------------------------------------------------------------

#define _D_GFX_Flags_Alpha   0x01

//------------------------------------------------------------------------------

#pragma pack(push,1)
typedef struct _S_GFX_RGBA8
{
	UINT8          s_B;
	UINT8          s_G;
	UINT8          s_R;
	UINT8          s_A;
} _T_GFX_RGBA8;

typedef struct _S_GFX_Image
{
	UINTN          s_Size;
	UINTN		   s_Flags;
	UINTN          s_Width;
	UINTN          s_Height;
	_T_GFX_RGBA8 * s_Buffer;
} _T_GFX_Image;
#pragma pack(pop)

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_GFX_ImageCreate(_T_GFX_Image * Image, UINTN Width, UINTN Height, const _T_GFX_RGBA8 *Fill);
EFI_STATUS EFIAPI _F_GFX_ImageDestroy(_T_GFX_Image * Image);

EFI_STATUS EFIAPI _F_GFX_BlendToBlack(_T_GFX_Image * Image);

EFI_STATUS EFIAPI _F_GFX_DrawRectFill(_T_GFX_Image * Image, SINTN PosX, SINTN PosY, UINTN Width, UINTN Height, const _T_GFX_RGBA8 *Fill);
EFI_STATUS EFIAPI _F_GFX_DrawRectEmpty(_T_GFX_Image * Image, SINTN PosX, SINTN PosY, UINTN Width, UINTN Height, const _T_GFX_RGBA8 *Color, UINTN Thickness);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_GFX
//------------------------------------------------------------------------------
