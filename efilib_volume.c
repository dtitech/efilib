//------------------------------------------------------------------------------
// @file
// EFILIB - Volume functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_volume.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <protocol/efi_firmware_volume2.h>
//------------------------------------------------------------------------------

const EFI_GUID gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID    = EFI_FIRMWARE_VOLUME2_PROTOCOL_GUID;

//------------------------------------------------------------------------------

//#define EFI_AMI_ROM_HOLE_GUID { 0x05CA020B, 0x0FC1, 0x11DC, { 0x90, 0x11, 0x00, 0x17, 0x31, 0x53, 0xEB, 0xA8 } }

EFI_STATUS EFIAPI _F_EFI_Volumes_FindVolumeByFile(const EFI_GUID *NameGuid, EFI_FIRMWARE_VOLUME2_PROTOCOL ** Volume)
{
    EFI_HANDLE *i_Handles;
    UINTN i_HandlesCount;

    *Volume = NULL;

    EFI_STATUS i_Ret = gBS->LocateHandleBuffer(ByProtocol, (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), 0, &i_HandlesCount, &i_Handles);
    if (i_Ret != EFI_SUCCESS)
		return EFI_NOT_FOUND;

    if (i_HandlesCount > 0)
    {
		EFI_FIRMWARE_VOLUME2_PROTOCOL *i_FV2P;
        UINTN i_FileSize;
        EFI_FV_FILETYPE i_FileType;
        EFI_FV_FILE_ATTRIBUTES i_FileAttr;
		UINT32 i_AuthStatus;

		i_Ret = EFI_NOT_FOUND;
		for (UINTN i_HandlesPos = 0; i_HandlesPos < i_HandlesCount; i_HandlesPos++)
		{
            EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), (VOID **)&i_FV2P);
			if (i_HRet == EFI_SUCCESS)
			{
                i_FileSize = 0;

                EFI_STATUS i_RRet = i_FV2P->ReadFile(i_FV2P, NameGuid, NULL, &i_FileSize, &i_FileType, &i_FileAttr, &i_AuthStatus);
				if ((i_RRet == EFI_SUCCESS) || (i_RRet == EFI_BUFFER_TOO_SMALL))
				{
                    *Volume = i_FV2P;
					i_Ret = i_RRet;
					break;
				}
			}
        }

		gBS->FreePool(i_Handles);
		return i_Ret;
    }

    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_EFI_Volumes_ReadSection(const EFI_GUID *NameGuid, EFI_SECTION_TYPE SectionType, void **Buffer, UINTN *BufferSize)
{
    EFI_HANDLE *i_Handles;
    UINTN i_HandlesCount;

	*Buffer = NULL;
	*BufferSize = 0;

    EFI_STATUS i_Ret = gBS->LocateHandleBuffer(ByProtocol, (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), 0, &i_HandlesCount, &i_Handles);
    if (i_Ret != EFI_SUCCESS)
		return EFI_NOT_FOUND;

    if (i_HandlesCount > 0)
    {
		EFI_FIRMWARE_VOLUME2_PROTOCOL *i_FV2P;
		UINT32 i_AuthStatus;

		i_Ret = EFI_NOT_FOUND;
		for (UINTN i_HandlesPos = 0; i_HandlesPos < i_HandlesCount; i_HandlesPos++)
		{
			EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), (VOID **)&i_FV2P);
			if (i_HRet == EFI_SUCCESS)
			{
				EFI_STATUS i_RRet = i_FV2P->ReadSection(i_FV2P, NameGuid, SectionType, 0, Buffer, BufferSize, &i_AuthStatus);
				if ((i_RRet == EFI_SUCCESS) || (i_RRet == EFI_BUFFER_TOO_SMALL))
				{
					i_Ret = i_RRet;
					break;
				}
			}
		}

		gBS->FreePool(i_Handles);
		return i_Ret;
    }

    return EFI_NOT_FOUND;
}

//------------------------------------------------------------------------------
