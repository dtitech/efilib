//------------------------------------------------------------------------------
// @file
// EFILIB - DXE functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_dxe.h"
//------------------------------------------------------------------------------
#include <guid/dxe_services.h>
#include <efilib_global.h>
//------------------------------------------------------------------------------

const EFI_GUID gEfiDxeServicesTableGuid = DXE_SERVICES_TABLE_GUID;

DXE_SERVICES               * gDS  = NULL;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_DXE_Init()
{
    DXE_SERVICES * i_DS = _F_ST_FindConfigTable((EFI_GUID *)&gEfiDxeServicesTableGuid);

    gDS = i_DS;

    if (!i_DS)
        return EFI_NOT_FOUND;

    if (i_DS->Hdr.Signature != DXE_SERVICES_SIGNATURE)
        return EFI_COMPROMISED_DATA;

    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------
