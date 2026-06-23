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
#include <efilib_mem.h>
#include <efilib_devpath.h>
#include <protocol/efi_firmware_volume2.h>
//------------------------------------------------------------------------------

const EFI_GUID gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID    = EFI_FIRMWARE_VOLUME2_PROTOCOL_GUID;

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_VOL_GetHandle(EFI_FIRMWARE_VOLUME2_PROTOCOL * Volume, EFI_HANDLE * Handle)
{
    EFI_HANDLE *i_Handles;
    UINTN i_HandlesCount;

    if ((!Volume) || (!Handle))
        return EFI_INVALID_PARAMETER;

    EFI_STATUS i_Ret = gBS->LocateHandleBuffer(ByProtocol, (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), 0, &i_HandlesCount, &i_Handles);
    if (i_Ret != EFI_SUCCESS)
		return EFI_NOT_FOUND;

    if (i_HandlesCount > 0)
    {
        EFI_FIRMWARE_VOLUME2_PROTOCOL *i_FV2P;

		i_Ret = EFI_NOT_FOUND;
		for (UINTN i_HandlesPos = 0; i_HandlesPos < i_HandlesCount; i_HandlesPos++)
		{
            EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), (VOID **)&i_FV2P);
            if ((i_HRet == EFI_SUCCESS) && (i_FV2P == Volume))
            {
                *Handle = i_Handles[i_HandlesPos];
                i_Ret = EFI_SUCCESS;
                break;
            }
        }

		gBS->FreePool(i_Handles);
		return i_Ret;
    }

    return EFI_UNSUPPORTED;
}

EFI_STATUS EFIAPI _F_VOL_GetName(EFI_FIRMWARE_VOLUME2_PROTOCOL * Volume, EFI_GUID * GUID)
{
    if ((!Volume) || (!GUID))
        return EFI_INVALID_PARAMETER;

    EFI_HANDLE i_Handle;
    EFI_STATUS i_Ret = _F_VOL_GetHandle(Volume, &i_Handle);
    if (i_Ret == EFI_SUCCESS)
    {
        EFI_PIWG_FW_VOLUME_DEVICE_PATH * i_Path;
        EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handle, (EFI_GUID *)(&gEFI_DEVICE_PATH_PROTOCOL_GUID), (VOID **)&i_Path);
        if (i_HRet == EFI_SUCCESS)
        {
            if ((i_Path->Type == EFI_MEDIA_DEVICE_PATH_TYPE) &&
                (i_Path->SubType == EFI_DEVICE_PATH_SUBTYPE_PIWG_FW_VOLUME))
            {
                *GUID = i_Path->Name;
                return EFI_SUCCESS;
            }
        }

        return EFI_NO_MAPPING;
    }

    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_VOL_FindVolume(const EFI_GUID * GUID, EFI_FIRMWARE_VOLUME2_PROTOCOL ** Volume)
{
    EFI_HANDLE *i_Handles;
    UINTN i_HandlesCount;

    if ((!GUID) || (!Volume))
        return EFI_INVALID_PARAMETER;

    EFI_STATUS i_Ret = gBS->LocateHandleBuffer(ByProtocol, (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), 0, &i_HandlesCount, &i_Handles);
    if (i_Ret != EFI_SUCCESS)
		return EFI_NOT_FOUND;

    if (i_HandlesCount > 0)
    {
        EFI_PIWG_FW_VOLUME_DEVICE_PATH * i_Path;

		i_Ret = EFI_NOT_FOUND;
		for (UINTN i_HandlesPos = 0; i_HandlesPos < i_HandlesCount; i_HandlesPos++)
		{
            EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_DEVICE_PATH_PROTOCOL_GUID), (VOID **)&i_Path);
            if (i_HRet == EFI_SUCCESS)
            {
                EFI_FIRMWARE_VOLUME2_PROTOCOL *i_FV2P;
                if ((i_Path->Type == EFI_MEDIA_DEVICE_PATH_TYPE) &&
                    (i_Path->SubType == EFI_DEVICE_PATH_SUBTYPE_PIWG_FW_VOLUME) &&
                    _F_IsEqualGUID(&(i_Path->Name), GUID))
                {
                    i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), (VOID **)&i_FV2P);
                    if (i_HRet == EFI_SUCCESS)
                    {
                        *Volume = i_FV2P;
                        i_Ret = EFI_SUCCESS;
                        break;
                    }
                }
            }
        }

		gBS->FreePool(i_Handles);
		return i_Ret;
    }

    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_VOL_FindVolumeByFile(const EFI_GUID *NameGuid, EFI_FIRMWARE_VOLUME2_PROTOCOL ** Volume)
{
    EFI_HANDLE *i_Handles;
    UINTN i_HandlesCount;

    if ((!NameGuid) || (!Volume))
        return EFI_INVALID_PARAMETER;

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
					i_Ret = EFI_SUCCESS;
					break;
				}
			}
        }

		gBS->FreePool(i_Handles);
		return i_Ret;
    }

    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_VOL_FindVolumesByFile(const EFI_GUID *NameGuid, EFI_FIRMWARE_VOLUME2_PROTOCOL *** Volumes, UINTN *Count)
{
    EFI_HANDLE *i_Handles;
    UINTN i_HandlesCount;

    if ((!NameGuid) || (!Volumes) || (!Count))
        return EFI_INVALID_PARAMETER;

    EFI_STATUS i_Ret = gBS->LocateHandleBuffer(ByProtocol, (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), 0, &i_HandlesCount, &i_Handles);
    if (i_Ret != EFI_SUCCESS)
		return EFI_NOT_FOUND;

    if (i_HandlesCount > 0)
    {
        EFI_STATUS i_ORet = EFI_NOT_FOUND;

        if (*Volumes)
        {
            EFI_FIRMWARE_VOLUME2_PROTOCOL **i_OVols = *Volumes;
            UINTN i_OVolsCnt = 0;
            UINTN i_OVolsCap = *Count;

		    i_ORet = EFI_NOT_FOUND;
    		for (UINTN i_HandlesPos = 0; i_HandlesPos < i_HandlesCount; i_HandlesPos++)
	    	{
                EFI_FIRMWARE_VOLUME2_PROTOCOL *i_FV2P;

                EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), (VOID **)&i_FV2P);
                if (i_HRet == EFI_SUCCESS)
                {
                    UINTN i_FileSize = 0;
                    EFI_FV_FILETYPE i_FileType;
                    EFI_FV_FILE_ATTRIBUTES i_FileAttr;
                    UINT32 i_AuthStatus;

                    EFI_STATUS i_RRet = i_FV2P->ReadFile(i_FV2P, NameGuid, NULL, &i_FileSize, &i_FileType, &i_FileAttr, &i_AuthStatus);
		    		if ((i_RRet == EFI_SUCCESS) || (i_RRet == EFI_BUFFER_TOO_SMALL))
			    	{
                        if (i_OVolsCnt < i_OVolsCap)
                        {
                            i_OVols[i_OVolsCnt] = i_FV2P;
                            i_OVolsCnt++;
                            i_ORet = EFI_SUCCESS;
                        }
                        else
                        {
                            i_OVolsCnt++;
                            i_ORet = EFI_BUFFER_TOO_SMALL;
                        }
    				}
	    		}
            }

            *Count = i_OVolsCnt;
        }
        else
        {
            EFI_FIRMWARE_VOLUME2_PROTOCOL **i_OVols = NULL;
            UINTN i_OVolsCnt = 0;
            UINTN i_OVolsCap = 0;

		    i_ORet = EFI_NOT_FOUND;
    		for (UINTN i_HandlesPos = 0; i_HandlesPos < i_HandlesCount; i_HandlesPos++)
	    	{
                EFI_FIRMWARE_VOLUME2_PROTOCOL *i_FV2P;

                EFI_STATUS i_HRet = gBS->HandleProtocol(i_Handles[i_HandlesPos], (EFI_GUID *)(&gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID), (VOID **)&i_FV2P);
                if (i_HRet == EFI_SUCCESS)
                {
                    UINTN i_FileSize = 0;
                    EFI_FV_FILETYPE i_FileType;
                    EFI_FV_FILE_ATTRIBUTES i_FileAttr;
                    UINT32 i_AuthStatus;

                    EFI_STATUS i_RRet = i_FV2P->ReadFile(i_FV2P, NameGuid, NULL, &i_FileSize, &i_FileType, &i_FileAttr, &i_AuthStatus);
		    		if ((i_RRet == EFI_SUCCESS) || (i_RRet == EFI_BUFFER_TOO_SMALL))
			    	{
                        if (i_OVolsCap < i_OVolsCnt + 1)
                        {
                            EFI_FIRMWARE_VOLUME2_PROTOCOL **i_NewPtr;
                            const UINTN i_NewCap = i_OVolsCap + 16;
                            const UINTN i_NewSize = i_NewCap * sizeof(EFI_FIRMWARE_VOLUME2_PROTOCOL *);

                            if (i_OVols)
                            {
                                const UINTN i_OldSize = i_OVolsCap * sizeof(EFI_FIRMWARE_VOLUME2_PROTOCOL *);
                                i_NewPtr = _F_ReallocatePool(i_OVols, i_OldSize, i_NewSize);
                            }
                            else
                                i_NewPtr = _F_AllocatePool(i_NewSize);

                            if (!i_NewPtr)
                            {
                                i_ORet = EFI_OUT_OF_RESOURCES;
                                break;
                            }

                            i_OVols = i_NewPtr;
                            i_OVolsCap = i_NewCap;
                        }

                        i_OVols[i_OVolsCnt] = i_FV2P;
                        i_OVolsCnt++;
					    i_ORet = EFI_SUCCESS;
    				}
	    		}
            }

            if (i_ORet == EFI_SUCCESS)
            {
                if (i_OVolsCnt != i_OVolsCap)
                {
                    const UINTN i_NewSize = i_OVolsCnt * sizeof(EFI_FIRMWARE_VOLUME2_PROTOCOL *);
                    EFI_FIRMWARE_VOLUME2_PROTOCOL **i_NewPtr = _F_AllocatePool(i_NewSize);
                    if (i_NewPtr)
                    {
                        memcpy(i_NewPtr, i_OVols, i_NewSize);
                        _F_FreePool(i_OVols);
                        i_OVols = i_NewPtr;
                    }
                }

                *Volumes = i_OVols;
                *Count = i_OVolsCnt;
            }
            else
            {
                if (i_OVols)
                    _F_FreePool(i_OVols);
            }
        }

		gBS->FreePool(i_Handles);
		return i_ORet;
    }

    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_VOL_ReadSection(const EFI_GUID *NameGuid, EFI_SECTION_TYPE SectionType, void **Buffer, UINTN *BufferSize)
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
