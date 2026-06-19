//------------------------------------------------------------------------------
// @file
// EFILIB - EDID fuctions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_EDID
#define _H_EFILIB_EDID
//------------------------------------------------------------------------------
#include "efilib_global.h"
//------------------------------------------------------------------------------

extern EFI_GUID    gEDID_Discovered_GUID;
extern EFI_GUID    gEDID_Active_GUID;

//------------------------------------------------------------------------------

typedef struct _S_EDID
{
    UINT8     s_VerMajor;
    UINT8     s_VerMinor;
    UINT32    s_ResWidth;         // pixels (0 if unknown)
    UINT32    s_ResHeight;        // pixels (0 if unknown)
    UINT32    s_PhysWidth;        // mm (0 if unknown)
    UINT32    s_PhysHeight;       // mm (0 if unknown)
} _T_EDID;

typedef struct _S_EDID_Ex
{
    _T_EDID   s_Basic;
    CHAR8     s_Manufacturer[4];  // Manufacturer (3 chars)
    UINT16    s_ProductCode;      // Product Code (hex)
    CHAR8     s_ProductName[16];  // Product Name (max 13 chars)
    CHAR8     s_UnspecText[16];   // Unspecified Text (max 13 chars)
    CHAR8     s_SerialText[16];   // Serial Number (max 13 chars)
    UINT32    s_SerialNo;         // Serial Number (hex)
    UINT8     s_ManufWeek;        // Week of manufacture (0xFF = model year flag)
    UINT16    s_ManufYear;        // Year of manufacture
} _T_EDID_Ex;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_EDID_GetDiscoveredFromHandle(_T_EDID * EDID, EFI_HANDLE Handle);
EFI_STATUS EFIAPI _F_EDID_GetActiveFromHandle(_T_EDID * EDID, EFI_HANDLE Handle);

EFI_STATUS EFIAPI _F_EDID_GetDiscovered(_T_EDID * EDID);
EFI_STATUS EFIAPI _F_EDID_GetActive(_T_EDID * EDID);

EFI_STATUS EFIAPI _F_EDID_GetDiscoveredRaw(UINT8 ** Buffer, UINTN * Size);
EFI_STATUS EFIAPI _F_EDID_GetActiveRaw(UINT8 ** Buffer, UINTN * Size);

EFI_STATUS EFIAPI _F_EDID_Decode(_T_EDID * EDID, const void * Buffer, UINTN Size);
EFI_STATUS EFIAPI _F_EDID_DecodeEx(_T_EDID_Ex * EDID, const void * Buffer, UINTN Size);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_EDID
//------------------------------------------------------------------------------
