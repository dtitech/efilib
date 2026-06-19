//------------------------------------------------------------------------------
// @file
// EFILIB - Graphic manipulation functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_gfx.h"
//------------------------------------------------------------------------------
#include <efilib_mem.h>
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_GFX_ImageCreate(_T_GFX_Image * Image, UINTN Width, UINTN Height, const _T_GFX_RGBA8 * Fill)
{
	if (Image->s_Buffer != NULL)
		return EFI_INVALID_PARAMETER;

	memset(Image, 0, sizeof(_T_GFX_Image));

	UINTN i_BSize = Width * Height * sizeof(_T_GFX_RGBA8);

    Image->s_Buffer = (_T_GFX_RGBA8 *)_F_AllocatePool(i_BSize);
    if (Image->s_Buffer)
	{
		if (Fill != NULL)
		{
			const UINTN  i_Count = Width * Height;
			const UINT32 i_Fill  = *(UINT32 *)Fill;
			UINT32 *i_Buffer = (UINT32 *)Image->s_Buffer;

			for (UINTN i_Pos = 0; i_Pos < i_Count; i_Pos++)
				i_Buffer[i_Pos] = i_Fill;
		}
		else
			memset(Image->s_Buffer, 0, i_BSize);
		Image->s_Width = Width;
		Image->s_Height = Height;
		Image->s_Size = i_BSize;

        return EFI_SUCCESS;
	}

	return EFI_OUT_OF_RESOURCES;
}

EFI_STATUS EFIAPI _F_GFX_ImageDestroy(_T_GFX_Image * Image)
{
	void *i_Buffer = Image->s_Buffer;
	memset(Image, 0, sizeof(_T_GFX_Image));
	if (i_Buffer != NULL)
		gBS->FreePool(i_Buffer);

	return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_GFX_BlendToBlack(_T_GFX_Image * Image)
{
	if (_M_IsBitSet(Image->s_Flags, _D_GFX_Flags_Alpha))
	{
		UINTN i_Count = Image->s_Width * Image->s_Height;
		_T_GFX_RGBA8 *i_Pixels = Image->s_Buffer;

		while (i_Count > 0)
		{
            const UINT32 i_Alpha = (UINT32)i_Pixels->s_A | ((UINT32)i_Pixels->s_A << 8);
            i_Pixels->s_B = (((UINT32)i_Pixels->s_B * i_Alpha) + 0x8080) >> 16;
            i_Pixels->s_G = (((UINT32)i_Pixels->s_G * i_Alpha) + 0x8080) >> 16;
            i_Pixels->s_R = (((UINT32)i_Pixels->s_R * i_Alpha) + 0x8080) >> 16;
			i_Pixels++;
			i_Count--;
		}

		Image->s_Flags = Image->s_Flags ^ _D_GFX_Flags_Alpha;
	}

	return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_GFX_DrawRectFill(_T_GFX_Image * Image, SINTN PosX, SINTN PosY, UINTN Width, UINTN Height, const _T_GFX_RGBA8 * Fill)
{
	if (Fill == NULL)
		return EFI_INVALID_PARAMETER;

	if ((PosX < (SINTN)Image->s_Width) && (PosY < (SINTN)Image->s_Height) && ((PosX + Width) > 0) && ((PosY + Height) > 0))
	{
		const UINTN  i_PosX   = (PosX >= 0) ? PosX : 0;
		const UINTN  i_PosY   = (PosY >= 0) ? PosY : 0;
		const UINTN  i_Width  = (PosX >= 0) ? Width : Width + PosX;
		const UINTN  i_Height = (PosY >= 0) ? Height : Height + PosY;
		const UINTN  i_BW     = Image->s_Width;
		const UINTN  i_FW     = (i_PosX + i_Width) <= Image->s_Width ? i_Width : Image->s_Width - i_PosX;
		UINTN        i_FH     = (i_PosY + i_Height) <= Image->s_Height ? i_Height : Image->s_Height - i_PosY;
		const UINT32 i_Fill   = *(UINT32 *)Fill;
		UINT32      *i_Line   = ((UINT32 *)Image->s_Buffer) + (i_PosY * i_BW);

		do
		{
			UINT32 *i_Pix = i_Line + i_PosX;

			for (UINTN i_CW = i_FW; i_CW > 0; i_CW--)
			{
				*i_Pix = i_Fill;
				i_Pix++;
			}

			i_Line += i_BW;
			i_FH--;
		}
		while (i_FH > 0);
	}

	return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_GFX_DrawRectEmpty(_T_GFX_Image * Image, SINTN PosX, SINTN PosY, UINTN Width, UINTN Height, const _T_GFX_RGBA8 *Color, UINTN Thickness)
{
	if (Color == NULL)
		return EFI_INVALID_PARAMETER;

	const SINTN  i_BW    = Image->s_Width;
	const SINTN  i_BH    = Image->s_Height;
	const UINT32 i_Color = *(UINT32 *)Color;
	UINT32      *i_Line  = (UINT32 *)Image->s_Buffer;

	const UINTN  i_HSP   = Height - (Thickness * 2);

	i_Line += (PosY * i_BW);

	const SINTN i_CXTI = PosX;
	const SINTN i_CXTE = PosX + Width;
	const SINTN i_CXLI = PosX;
	const SINTN i_CXLE = PosX + Thickness;
	const SINTN i_CXRI = PosX + Width - Thickness;
	const SINTN i_CXRE = PosX + Width;

	SINTN       i_PosY = PosY;

	for (UINTN i_CL = 0; i_CL < Thickness; i_CL++)
	{
		UINT32 *i_Row = i_Line;

		if ((i_PosY >= 0) && (i_PosY < i_BH))
		{
			for (SINTN i_CX = i_CXTI; i_CX < i_CXTE; i_CX++)
			{
				if ((i_CX >= 0) && (i_CX < i_BW))
					i_Row[i_CX] = i_Color;
			}
		}

		i_Line += i_BW;
		i_PosY++;
	}

	for (UINTN i_CL = 0; i_CL < i_HSP; i_CL++)
	{
		UINT32 * i_Row = i_Line;

		if ((i_PosY >= 0) && (i_PosY < i_BH))
		{
			for (SINTN i_CX = i_CXLI; i_CX < i_CXLE; i_CX++)
			{
				if ((i_CX >= 0) && (i_CX < i_BW))
					i_Row[i_CX] = i_Color;
			}

			for (SINTN i_CX = i_CXRI; i_CX < i_CXRE; i_CX++)
			{
				if ((i_CX >= 0) && (i_CX < i_BW))
					i_Row[i_CX] = i_Color;
			}
		}

		i_Line += i_BW;
		i_PosY++;
	}

	for (UINTN i_CL = 0; i_CL < Thickness; i_CL++)
	{
		UINT32 *i_Row = i_Line;

		if ((i_PosY >= 0) && (i_PosY < i_BH))
		{
			for (SINTN i_CX = i_CXTI; i_CX < i_CXTE; i_CX++)
			{
				if ((i_CX >= 0) && (i_CX < i_BW))
					i_Row[i_CX] = i_Color;
			}
		}

		i_Line += i_BW;
		i_PosY++;
	}

	return EFI_UNSUPPORTED;
}

//------------------------------------------------------------------------------
