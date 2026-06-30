//------------------------------------------------------------------------------
// @file
// Human Interface Infrastructure functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_hii.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_mem.h>
#include <protocol/efi_hii_database.h>
#include <protocol/efi_hii_package_list.h>
//------------------------------------------------------------------------------

const EFI_GUID gEFI_HII_DATABASE_PROTOCOL_GUID        = EFI_HII_DATABASE_PROTOCOL_GUID;
const EFI_GUID gEFI_HII_PACKAGE_LIST_PROTOCOL_GUID    = EFI_HII_PACKAGE_LIST_PROTOCOL_GUID;

EFI_STATUS _F_HII_GetPackageLists(const EFI_HII_DATABASE_PROTOCOL * Proto, UINT8 PackageType, const EFI_GUID * PackageGuid, EFI_HII_HANDLE ** List, UINTN * Count)
{
    EFI_STATUS i_Ret;
    UINTN i_ListSize = 0;

    i_Ret = Proto->ListPackageLists(Proto, PackageType, PackageGuid, &i_ListSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        EFI_HII_HANDLE * i_List = _F_AllocatePool(i_ListSize);
        if (!i_List)
            return EFI_OUT_OF_RESOURCES;

        i_Ret = Proto->ListPackageLists(Proto, PackageType, PackageGuid, &i_ListSize, i_List);
        if (i_Ret == EFI_SUCCESS)
        {
            *Count = i_ListSize / sizeof(EFI_HII_HANDLE);
            *List = i_List;
            return EFI_SUCCESS;
        }

        _F_FreePool(i_List);
    }

    return i_Ret;
}

EFI_STATUS _F_HII_ExportPackageList(const EFI_HII_DATABASE_PROTOCOL * Proto, EFI_HII_HANDLE Handle, EFI_HII_PACKAGE_LIST_HEADER ** Buffer, UINTN * BufferSize)
{
    EFI_STATUS i_Ret;
    UINTN i_DataSize = 0;

    i_Ret = Proto->ExportPackageLists(Proto, Handle, &i_DataSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        EFI_HII_PACKAGE_LIST_HEADER * i_Data = _F_AllocatePool(i_DataSize);
        if (!i_Data)
            return EFI_OUT_OF_RESOURCES;

        i_Ret = Proto->ExportPackageLists(Proto, Handle, &i_DataSize, i_Data);
        if (i_Ret == EFI_SUCCESS)
        {
            *BufferSize = i_DataSize;
            *Buffer = i_Data;
            return EFI_SUCCESS;
        }

        _F_FreePool(i_Data);
    }

    return i_Ret;
}

//------------------------------------------------------------------------------

EFI_HII_PACKAGE_HEADER * _F_HII_GetPackageListHeaderFirst(EFI_HII_PACKAGE_LIST_HEADER * List, _T_HII_PackageListIter * Iter)
{
    BYTE * i_Data = (BYTE *)List;
    UINTN i_CurOff = sizeof(EFI_HII_PACKAGE_LIST_HEADER);
    UINTN i_ListSize = List->PackageLength;

    Iter->s_List = List;

    if (i_CurOff + sizeof(EFI_HII_PACKAGE_HEADER) > i_ListSize)
    {
        Iter->s_Offset = 0;
        return NULL;
    }

    EFI_HII_PACKAGE_HEADER * i_CurHdr = (EFI_HII_PACKAGE_HEADER *)(i_Data + i_CurOff);
    Iter->s_Offset = i_CurOff + i_CurHdr->Length;
    if (i_CurHdr->Type == EFI_HII_PACKAGE_END)
        return NULL;

    return i_CurHdr;
}

EFI_HII_PACKAGE_HEADER * _F_HII_GetPackageListHeaderNext(_T_HII_PackageListIter * Iter)
{
    BYTE * i_Data = (BYTE *)Iter->s_List;
    UINTN i_CurOff = Iter->s_Offset;

    if (!Iter->s_List)
        return NULL;
    if (!Iter->s_Offset)
        return NULL;

    UINTN i_ListSize = Iter->s_List->PackageLength;
    if (i_CurOff + sizeof(EFI_HII_PACKAGE_HEADER) > i_ListSize)
    {
        Iter->s_Offset = 0;
        return NULL;
    }

    EFI_HII_PACKAGE_HEADER * i_CurHdr = (EFI_HII_PACKAGE_HEADER *)(i_Data + i_CurOff);
    Iter->s_Offset = i_CurOff + i_CurHdr->Length;
    if (i_CurHdr->Type == EFI_HII_PACKAGE_END)
        return NULL;

    return i_CurHdr;
}

EFI_STATUS _F_HII_GetPackageListHeaders(EFI_HII_PACKAGE_LIST_HEADER * List, EFI_HII_PACKAGE_HEADER *** Headers, UINTN * Count)
{
    BYTE * i_Data = (BYTE *)List;
    UINTN i_Count = 0;
    UINTN i_CurOff = sizeof(EFI_HII_PACKAGE_LIST_HEADER);
    UINTN i_ListSize = List->PackageLength;

    for (;;)
    {
        EFI_HII_PACKAGE_HEADER * i_CurHdr = (EFI_HII_PACKAGE_HEADER *)(i_Data + i_CurOff);

        if (i_CurOff + sizeof(EFI_HII_PACKAGE_HEADER) > i_ListSize)
            return EFI_COMPROMISED_DATA;

        if (i_CurHdr->Type == EFI_HII_PACKAGE_END)
            break;

        i_CurOff += i_CurHdr->Length;
        i_Count++;
    }

    if (i_Count == 0)
    {
        *Count = 0;
        *Headers = NULL;
        return EFI_SUCCESS;
    }

    EFI_HII_PACKAGE_HEADER ** i_Headers = _F_AllocatePool(i_Count * sizeof(EFI_HII_PACKAGE_HEADER *));
    if (!i_Headers)
        return EFI_OUT_OF_RESOURCES;

    i_CurOff = sizeof(EFI_HII_PACKAGE_LIST_HEADER);

    for (UINTN i_Pos = 0; i_Pos < i_Count; i_Pos++)
    {
        EFI_HII_PACKAGE_HEADER * i_CurHdr = (EFI_HII_PACKAGE_HEADER *)(i_Data + i_CurOff);

        i_Headers[i_Pos] = i_CurHdr;
        i_CurOff += i_CurHdr->Length;
    }

    *Count = i_Count;
    *Headers = i_Headers;
    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------
