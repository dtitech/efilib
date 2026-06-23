//------------------------------------------------------------------------------
// @file
// EFILIB - Variables functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_variable.h"
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <efilib_str.h>
#include <efilib_mem.h>
//------------------------------------------------------------------------------

// Block size for VariableName allocations, we do not want to reallocate by character
// Could fit 63 CHAR16 characters with NUL, should be generally enough
#define VAR_Name_BlockSize             128

//------------------------------------------------------------------------------

CHAR8 * _F_VAR_GetCHAR8(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINTN * Length, EFI_STATUS * Status, BOOLEAN Terminate)
{
    EFI_STATUS i_Ret;
    UINT32 i_Attributes;
    UINTN i_DataSize = 0;

    if ((VendorGUID == NULL) || (VariableName == NULL))
    {
        if (Status)
            *Status = EFI_INVALID_PARAMETER;
        return NULL;
    }

    i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        const UINTN i_DataLen = i_DataSize;
        const UINTN i_Length = (Terminate) ? i_DataLen + 1 : i_DataLen;
        i_DataSize = i_Length;

        CHAR8 * i_Data = _F_AllocatePool(i_DataSize);
        if (i_Data == NULL)
        {
            if (Status)
                *Status = EFI_OUT_OF_RESOURCES;
            return NULL;
        }

        i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, i_Data);
        if (i_Ret == EFI_SUCCESS)
        {
            if (Attributes)
                *Attributes = i_Attributes;
            if (Length)
                *Length = i_Length;
            if (Status)
                *Status = i_Ret;
            if (Terminate)
                i_Data[i_DataLen] = 0;
            return i_Data;
        }

        _F_FreePool(i_Data);
    }

    if (Status)
        *Status = i_Ret;
    return NULL;
}

CHAR16 * _F_VAR_GetCHAR16(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINTN * Length, EFI_STATUS * Status, BOOLEAN Terminate)
{
    EFI_STATUS i_Ret;
    UINT32 i_Attributes;
    UINTN i_DataSize = 0;

    if ((VendorGUID == NULL) || (VariableName == NULL))
    {
        if (Status)
            *Status = EFI_INVALID_PARAMETER;
        return NULL;
    }

    i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        const UINTN i_DataLen = (i_DataSize + 1) / sizeof(CHAR16);
        const UINTN i_Length = (Terminate) ? i_DataLen + 1 : i_DataLen;
        i_DataSize = i_Length * sizeof(CHAR16);

        CHAR16 * i_Data = _F_AllocatePool(i_DataSize);
        if (i_Data == NULL)
        {
            if (Status)
                *Status = EFI_OUT_OF_RESOURCES;
            return NULL;
        }

        i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, i_Data);
        if (i_Ret == EFI_SUCCESS)
        {
            if (Attributes)
                *Attributes = i_Attributes;
            if (Length)
                *Length = i_Length;
            if (Status)
                *Status = i_Ret;
            if (Terminate)
                i_Data[i_DataLen] = 0;
            return i_Data;
        }

        _F_FreePool(i_Data);
    }

    if (Status)
        *Status = i_Ret;
    return NULL;
}

EFI_STATUS _F_VAR_GetData(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, VOID ** Data, UINTN * DataSize)
{
    EFI_STATUS i_Ret;
    UINT32 i_Attributes;
    UINTN i_DataSize = 0;

    if ((VendorGUID == NULL) || (VariableName == NULL) || (DataSize == NULL))
        return EFI_INVALID_PARAMETER;

    i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        if (Data == NULL)
        {
            if (Attributes)
                *Attributes = i_Attributes;
            *DataSize = i_DataSize;
            return EFI_SUCCESS;
        }

        VOID * i_Data = _F_AllocatePool(i_DataSize);
        if (i_Data == NULL)
            return EFI_OUT_OF_RESOURCES;

        i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, i_Data);
        if (i_Ret == EFI_SUCCESS)
        {
            if (Attributes)
                *Attributes = i_Attributes;
            *DataSize = i_DataSize;
            *Data = i_Data;
            return i_Ret;
        }

        _F_FreePool(i_Data);
    }
    else if (i_Ret == EFI_SUCCESS) // Should not ever happen, buuuuuuut ...
        return EFI_PROTOCOL_ERROR;

    return i_Ret;
}

VOID * _F_VAR_GetDataD(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINTN * DataSize, EFI_STATUS * Status)
{
    EFI_STATUS i_Ret;
    UINT32 i_Attributes;
    UINTN i_DataSize = 0;

    if ((VendorGUID == NULL) || (VariableName == NULL))
    {
        if (Status)
            *Status = EFI_INVALID_PARAMETER;
        return NULL;
    }

    i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, NULL);
    if (i_Ret == EFI_BUFFER_TOO_SMALL)
    {
        VOID * i_Data = _F_AllocatePool(i_DataSize);
        if (i_Data == NULL)
        {
            if (Status)
                *Status = EFI_OUT_OF_RESOURCES;
            return NULL;
        }

        i_Ret = gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, &i_Attributes, &i_DataSize, i_Data);
        if (i_Ret == EFI_SUCCESS)
        {
            if (Attributes)
                *Attributes = i_Attributes;
            if (DataSize)
                *DataSize = i_DataSize;
            if (Status)
                *Status = i_Ret;
            return i_Data;
        }

        _F_FreePool(i_Data);
    }
    else if (i_Ret == EFI_SUCCESS) // Should not ever happen, buuuuuuut ...
        i_Ret = EFI_PROTOCOL_ERROR;

    if (Status)
        *Status = i_Ret;
    return NULL;
}

//------------------------------------------------------------------------------

EFI_STATUS _F_VAR_SetCHAR8(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, CHAR8 * String, BOOLEAN IncNUL)
{
    if ((VendorGUID == NULL) || (VariableName == NULL))
        return EFI_INVALID_PARAMETER;

    if (String)
    {
        const UINTN i_Length = _F_StrLenA(String);
        const UINTN i_DataLen = (IncNUL) ? i_Length + 1 : i_Length;
        const UINTN i_DataSize = i_DataLen;

        return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, i_DataSize, String);
    }

    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, 0, NULL);
}

EFI_STATUS _F_VAR_SetCHAR16(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, CHAR16 * String, BOOLEAN IncNUL)
{
    if ((VendorGUID == NULL) || (VariableName == NULL))
        return EFI_INVALID_PARAMETER;

    if (String)
    {
        const UINTN i_Length = _F_StrLenW(String);
        const UINTN i_DataLen = (IncNUL) ? i_Length + 1 : i_Length;
        const UINTN i_DataSize = i_DataLen * sizeof(CHAR16);

        return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, i_DataSize, String);
    }

    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, 0, NULL);
}

//------------------------------------------------------------------------------

EFI_STATUS _F_VAR_FindInit(_T_VAR_FindHnd * Hnd, const EFI_GUID * VendorGUID, const CHAR16 * VariablePrefix)
{
    if (!Hnd)
        return EFI_INVALID_PARAMETER;

    memset(Hnd, 0, sizeof(_T_VAR_FindHnd));

    Hnd->i_Name = _F_AllocatePool(VAR_Name_BlockSize);
    if (!Hnd->i_Name)
        return EFI_OUT_OF_RESOURCES;

    Hnd->i_NameCap = VAR_Name_BlockSize;
    Hnd->i_Name[0] = 0;

    if (VendorGUID)
        Hnd->i_FilterGUID = VendorGUID;
    if (VariablePrefix)
    {
        const UINTN i_Len = _F_StrLenW(VariablePrefix);
        if (i_Len)
        {
            Hnd->i_PrefixLen = i_Len;
            Hnd->i_Prefix = VariablePrefix;
        }
    }

    return EFI_SUCCESS;
}

const CHAR16 * _F_VAR_FindNext(_T_VAR_FindHnd * Hnd, EFI_GUID ** VendorGUID, EFI_STATUS * Status)
{
    EFI_STATUS i_Ret;

    for (;;)
    {
        UINTN i_NameSize = Hnd->i_NameCap;

        i_Ret = gRT->GetNextVariableName(&i_NameSize, Hnd->i_Name, &(Hnd->i_GUID));
        if (i_Ret == EFI_SUCCESS)
        {
            if (Hnd->i_FilterGUID)
            {
                if (!_F_IsEqualGUID(&(Hnd->i_GUID), Hnd->i_FilterGUID))
                    continue;
            }

            if (Hnd->i_Prefix)
            {
                const UINTN i_Len = i_NameSize - 1;

                if (i_Len < Hnd->i_PrefixLen)
                    continue;

                if (_F_StrNICmpW(Hnd->i_Name, Hnd->i_Prefix, Hnd->i_PrefixLen) != 0)
                    continue;
            }

            if (VendorGUID)
                *VendorGUID = &(Hnd->i_GUID);
            if (Status)
                *Status = i_Ret;
            return Hnd->i_Name;
        }
        else if (i_Ret == EFI_BUFFER_TOO_SMALL)
        {
            const UINTN i_NewCap = ((i_NameSize + (VAR_Name_BlockSize - 1)) / VAR_Name_BlockSize) * VAR_Name_BlockSize;
            CHAR16 * i_NewPtr = _F_ReallocatePool(Hnd->i_Name, Hnd->i_NameCap, i_NewCap);
            if (i_NewPtr == NULL)
            {
                if (Status)
                    *Status = EFI_OUT_OF_RESOURCES;
                return NULL;
            }

            Hnd->i_NameCap = i_NewCap;
            Hnd->i_Name = i_NewPtr;
        }
        else
            break;
    }

    if (VendorGUID)
        *VendorGUID = NULL;
    if (Status)
        *Status = i_Ret;
    return NULL;
}


void _F_VAR_FindCleanup(_T_VAR_FindHnd * Hnd)
{
    if (!Hnd)
        return;

    if (Hnd->i_Name)
        _F_FreePool(Hnd->i_Name);
    Hnd->i_Name = NULL;
    Hnd->i_NameCap = 0;
    Hnd->i_NameSize = 0;
}

//------------------------------------------------------------------------------
