//------------------------------------------------------------------------------
// @file
// Loaded Image Protocol functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_LOADED_IMAGE_PROTOCOL
#define _H_EFILIB_LOADED_IMAGE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_loaded_image.h>
//------------------------------------------------------------------------------

extern const EFI_GUID gEFI_LOADED_IMAGE_PROTOCOL_GUID;

extern EFI_LOADED_IMAGE_PROTOCOL * gLIP;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_LIP_Init();

//------------------------------------------------------------------------------
#endif // _H_EFILIB_LOADED_IMAGE_PROTOCOL
//------------------------------------------------------------------------------
