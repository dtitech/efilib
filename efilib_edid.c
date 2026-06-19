//------------------------------------------------------------------------------
// @file
// EFILIB - EDID fuctions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_edid.h"
//------------------------------------------------------------------------------
#include <protocol/efi_edid.h>
#include <standards/std_edid.h>
//------------------------------------------------------------------------------

EFI_GUID           gEDID_Discovered_GUID  = EFI_EDID_DISCOVERED_PROTOCOL_GUID;
EFI_GUID           gEDID_Active_GUID      = EFI_EDID_ACTIVE_PROTOCOL_GUID;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_EDID_GetDiscoveredFromHandle(_T_EDID * EDID, EFI_HANDLE Handle)
{
	EFI_STATUS i_Ret;
    EFI_EDID_DISCOVERED_PROTOCOL *i_EDID;

	i_Ret = gBS->HandleProtocol(Handle, &gEDID_Discovered_GUID, (void **)&i_EDID);
	if (i_Ret == EFI_SUCCESS)
	{
		if ((i_EDID->Edid != NULL) && (i_EDID->SizeOfEdid > 0))
			return _F_EDID_Decode(EDID, i_EDID->Edid, i_EDID->SizeOfEdid);

		i_Ret = EFI_NOT_READY;
	}
	else
		i_Ret = EFI_UNSUPPORTED;

	memset(EDID, 0, sizeof(_T_EDID));
	return i_Ret;
}

EFI_STATUS EFIAPI _F_EDID_GetActiveFromHandle(_T_EDID * EDID, EFI_HANDLE Handle)
{
	EFI_STATUS i_Ret;
    EFI_EDID_ACTIVE_PROTOCOL *i_EDID;

	i_Ret = gBS->HandleProtocol(Handle, &gEDID_Active_GUID, (void **)&i_EDID);
	if (i_Ret == EFI_SUCCESS)
	{
		if ((i_EDID->Edid != NULL) && (i_EDID->SizeOfEdid > 0))
			return _F_EDID_Decode(EDID, i_EDID->Edid, i_EDID->SizeOfEdid);

		i_Ret = EFI_NOT_READY;
	}
	else
		i_Ret = EFI_UNSUPPORTED;

	memset(EDID, 0, sizeof(_T_EDID));
	return i_Ret;
}

EFI_STATUS EFIAPI _F_EDID_GetDiscovered(_T_EDID * EDID)
{
	EFI_STATUS i_Ret;
    EFI_EDID_DISCOVERED_PROTOCOL *i_EDID;

    i_Ret = gBS->LocateProtocol(&gEDID_Discovered_GUID, 0, (void **)&i_EDID);
	if (i_Ret == EFI_SUCCESS)
	{
		if ((i_EDID->Edid != NULL) && (i_EDID->SizeOfEdid > 0))
			return _F_EDID_Decode(EDID, i_EDID->Edid, i_EDID->SizeOfEdid);

		i_Ret = EFI_NOT_READY;
	}
	else
		i_Ret = EFI_UNSUPPORTED;

	memset(EDID, 0, sizeof(_T_EDID));
	return i_Ret;
}

EFI_STATUS EFIAPI _F_EDID_GetActive(_T_EDID * EDID)
{
	EFI_STATUS i_Ret;
    EFI_EDID_ACTIVE_PROTOCOL *i_EDID;

    i_Ret = gBS->LocateProtocol(&gEDID_Active_GUID, 0, (void **)&i_EDID);
	if (i_Ret == EFI_SUCCESS)
	{
		if ((i_EDID->Edid != NULL) && (i_EDID->SizeOfEdid > 0))
			return _F_EDID_Decode(EDID, i_EDID->Edid, i_EDID->SizeOfEdid);

		i_Ret = EFI_NOT_READY;
	}
	else
		i_Ret = EFI_UNSUPPORTED;

	memset(EDID, 0, sizeof(_T_EDID));
	return i_Ret;
}

EFI_STATUS EFIAPI _F_EDID_GetDiscoveredRaw(UINT8 ** Buffer, UINTN * Size)
{
	EFI_STATUS i_Ret;
    EFI_EDID_DISCOVERED_PROTOCOL *i_EDID;

    i_Ret = gBS->LocateProtocol(&gEDID_Discovered_GUID, 0, (void **)&i_EDID);
	if (i_Ret == EFI_SUCCESS)
	{
		*Buffer = i_EDID->Edid;
		*Size = i_EDID->SizeOfEdid;

		if ((i_EDID->Edid != NULL) && (i_EDID->SizeOfEdid > 0))
			return EFI_SUCCESS;

		return EFI_NOT_READY;
	}

	return EFI_UNSUPPORTED;
}

EFI_STATUS EFIAPI _F_EDID_GetActiveRaw(UINT8 ** Buffer, UINTN * Size)
{
	EFI_STATUS i_Ret;
    EFI_EDID_ACTIVE_PROTOCOL *i_EDID;

    i_Ret = gBS->LocateProtocol(&gEDID_Active_GUID, 0, (void **)&i_EDID);
	if (i_Ret == EFI_SUCCESS)
	{
		*Buffer = i_EDID->Edid;
		*Size = i_EDID->SizeOfEdid;

		if ((i_EDID->Edid != NULL) && (i_EDID->SizeOfEdid > 0))
			return EFI_SUCCESS;

		return EFI_NOT_READY;
	}

	return EFI_UNSUPPORTED;
}

//------------------------------------------------------------------------------

static void EDID_CopyText(CHAR8 * Dst, UINTN DstSize, const BYTE * Src, UINTN SrcSize)
{
    UINTN i_MaxSz = (SrcSize < (DstSize - 1)) ? SrcSize : DstSize - 1;

    while (i_MaxSz > 0)
    {
        const CHAR8 i_Chr = Src[i_MaxSz - 1];
        if ((i_Chr == 0x20) || (i_Chr == 0x0A))
            i_MaxSz--;
        else
            break;
    }

    if (i_MaxSz > 0)
        memcpy(Dst, Src, i_MaxSz);
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_EDID_Decode(_T_EDID * EDID, const void * Buffer, UINTN Size)
{
	if (Size < sizeof(EDID_Header))
		return EFI_BAD_BUFFER_SIZE;

	const UINT8 * i_Buffer = (const UINT8 *)Buffer;
	const EDID_Header * i_EDID   = (const EDID_Header *)i_Buffer;

	memset(EDID, 0, sizeof(_T_EDID));
	EDID->s_VerMajor = i_EDID->Version[0];
	EDID->s_VerMinor = i_EDID->Version[1];

	if ((i_EDID->BasicDisplay.HScreenSize > 0) && (i_EDID->BasicDisplay.VScreenSize > 0))
	{
		EDID->s_PhysWidth = i_EDID->BasicDisplay.HScreenSize * 10;
		EDID->s_PhysHeight = i_EDID->BasicDisplay.VScreenSize * 10;
	}

    for (UINTN i_Pos = 0; i_Pos < 4; i_Pos++)
    {
        if (i_EDID->Desc[i_Pos].Data.Prefix != 0)
        {
            const EDID_DescDetTiming * i_DetTiming = &(i_EDID->Desc[i_Pos].DetTiming);

            EDID->s_ResWidth = ((UINTN)i_DetTiming->HActPixLs) | ((UINTN)(i_DetTiming->HActPixMs) << 8);
            EDID->s_ResHeight = ((UINTN)i_DetTiming->VActLnLs) | ((UINTN)(i_DetTiming->VActPixMs) << 8);
            EDID->s_PhysWidth = ((UINTN)i_DetTiming->HImageSizeLs) | ((UINTN)(i_DetTiming->HImageSizeMs) << 8);
            EDID->s_PhysHeight = ((UINTN)i_DetTiming->VImageSizeLs) | ((UINTN)(i_DetTiming->VImageSizeMs) << 8);
        }
    }

	return EFI_SUCCESS;
}

EFI_STATUS EFIAPI _F_EDID_DecodeEx(_T_EDID_Ex * EDID, const void * Buffer, UINTN Size)
{
	if (Size < sizeof(EDID_Header))
		return EFI_BAD_BUFFER_SIZE;

	const UINT8 * i_Buffer = (const UINT8 *)Buffer;
	const EDID_Header * i_EDID   = (const EDID_Header *)i_Buffer;

	memset(EDID, 0, sizeof(_T_EDID_Ex));
	EDID->s_Basic.s_VerMajor = i_EDID->Version[0];
	EDID->s_Basic.s_VerMinor = i_EDID->Version[1];

    UINT16 i_ManufID = _M_FromBE16(i_EDID->ManufID);
    EDID->s_Manufacturer[0] = ((i_ManufID >> 10) & 0x1F) + 0x40;
    EDID->s_Manufacturer[1] = ((i_ManufID >>  5) & 0x1F) + 0x40;
    EDID->s_Manufacturer[2] = ((i_ManufID >>  0) & 0x1F) + 0x40;
    EDID->s_ProductCode = i_EDID->ProductCode;
    EDID->s_SerialNo = i_EDID->SerialNo;
    EDID->s_ManufWeek = i_EDID->ManufWeek;
    EDID->s_ManufYear = i_EDID->ManufYear + 1990;

	if ((i_EDID->BasicDisplay.HScreenSize > 0) && (i_EDID->BasicDisplay.VScreenSize > 0))
	{
		EDID->s_Basic.s_PhysWidth = i_EDID->BasicDisplay.HScreenSize * 10;
		EDID->s_Basic.s_PhysHeight = i_EDID->BasicDisplay.VScreenSize * 10;
	}

    for (UINTN i_Pos = 0; i_Pos < 4; i_Pos++)
    {
        if (i_EDID->Desc[i_Pos].Data.Prefix != 0)
        {
            const EDID_DescDetTiming * i_DetTiming = &(i_EDID->Desc[i_Pos].DetTiming);

            EDID->s_Basic.s_ResWidth = ((UINTN)i_DetTiming->HActPixLs) | ((UINTN)(i_DetTiming->HActPixMs) << 8);
            EDID->s_Basic.s_ResHeight = ((UINTN)i_DetTiming->VActLnLs) | ((UINTN)(i_DetTiming->VActPixMs) << 8);
            EDID->s_Basic.s_PhysWidth = ((UINTN)i_DetTiming->HImageSizeLs) | ((UINTN)(i_DetTiming->HImageSizeMs) << 8);
            EDID->s_Basic.s_PhysHeight = ((UINTN)i_DetTiming->VImageSizeLs) | ((UINTN)(i_DetTiming->VImageSizeMs) << 8);
        }
        else if (i_EDID->Desc[i_Pos].Data.Type == EDID_DescType_Name)
            EDID_CopyText(EDID->s_ProductName, 14, i_EDID->Desc[i_Pos].Data.Data, 13);
        else if (i_EDID->Desc[i_Pos].Data.Type == EDID_DescType_UnspecText)
            EDID_CopyText(EDID->s_UnspecText, 14, i_EDID->Desc[i_Pos].Data.Data, 13);
        else if (i_EDID->Desc[i_Pos].Data.Type == EDID_DescType_SerialNum)
            EDID_CopyText(EDID->s_SerialText, 14, i_EDID->Desc[i_Pos].Data.Data, 13);
    }

	return EFI_SUCCESS;
}

//------------------------------------------------------------------------------
