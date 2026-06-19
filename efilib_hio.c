//------------------------------------------------------------------------------
// @file
// EFILIB - Human Input/Output functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_hio.h"
//------------------------------------------------------------------------------
#include <stddef.h>
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI EFI_HIO_GetKey(EFI_INPUT_KEY *Key)
{
	EFI_SIMPLE_TEXT_INPUT_PROTOCOL *i_TIn = gST->ConIn;

    if (i_TIn)
		return i_TIn->ReadKeyStroke(i_TIn, Key);

	return EFI_UNSUPPORTED;
}

EFI_STATUS EFIAPI EFI_HIO_GetKeyWait(EFI_INPUT_KEY *Key)
{
	EFI_SIMPLE_TEXT_INPUT_PROTOCOL *i_TIn = gST->ConIn;

    if (i_TIn)
	{
		EFI_STATUS i_Ret = i_TIn->ReadKeyStroke(i_TIn, Key);
		if (i_Ret == EFI_NOT_READY)
		{
			EFI_EVENT i_Ev = i_TIn->WaitForKey;
			UINTN i_Idx;

			i_Ret = gBS->WaitForEvent(1, &i_Ev, &i_Idx);
			if (i_Ret == EFI_SUCCESS)
			{
				i_Ret = i_TIn->ReadKeyStroke(i_TIn, Key);
			}
		}

		return i_Ret;
	}

	return EFI_UNSUPPORTED;
}

//------------------------------------------------------------------------------
