//------------------------------------------------------------------------------
// @file
// Loaded Image Protocol functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_lip.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
//------------------------------------------------------------------------------

const EFI_GUID gEFI_LOADED_IMAGE_PROTOCOL_GUID     = EFI_LOADED_IMAGE_PROTOCOL_GUID;

EFI_LOADED_IMAGE_PROTOCOL * gLIP;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_LIP_Init()
{
    return gBS->HandleProtocol(gIH, (EFI_GUID *)(&gEFI_LOADED_IMAGE_PROTOCOL_GUID), (VOID **)&gLIP);
}

//------------------------------------------------------------------------------
