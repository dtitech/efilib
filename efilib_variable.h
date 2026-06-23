//------------------------------------------------------------------------------
// @file
// EFILIB - Variables functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_VARIABLES
#define _H_EFI_VARIABLES
//------------------------------------------------------------------------------
#include <efilib_global.h>
//------------------------------------------------------------------------------

typedef struct _S_VAR_FindHnd {
    const EFI_GUID    * i_FilterGUID;
    const CHAR16      * i_Prefix;
    UINTN               i_PrefixLen;
    EFI_GUID            i_GUID;
    CHAR16            * i_Name;
    UINTN               i_NameSize;
    UINTN               i_NameCap;
} _T_VAR_FindHnd;

//------------------------------------------------------------------------------

// Get variable as UINT8
static EFI_STATUS _F_VAR_GetU8(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINT8 * Output)
{
    UINTN  i_DataSize = sizeof(UINT8);
    return gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, &i_DataSize, Output);
}

// Get variable as UINT16
static EFI_STATUS _F_VAR_GetU16(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINT16 * Output)
{
    UINTN  i_DataSize = sizeof(UINT16);
    return gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, &i_DataSize, Output);
}

// Get variable as UINT32
static EFI_STATUS _F_VAR_GetU32(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINT32 * Output)
{
    UINTN  i_DataSize = sizeof(UINT32);
    return gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, &i_DataSize, Output);
}

// Get variable as UINT64
static EFI_STATUS _F_VAR_GetU64(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINT64 * Output)
{
    UINTN  i_DataSize = sizeof(UINT64);
    return gRT->GetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, &i_DataSize, Output);
}

// Get variable as string, string will be returned in newly allocated buffer
// If Attributes is not NULL, it will be set to variable attributes
// If Length is not NULL, it will be set to length of variable in elements
// If Status is not NULL, it will be set to return value
// If Terminate is set, NUL character will be added to end of buffer, does count to Length
CHAR8 * _F_VAR_GetCHAR8(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINTN * Length, EFI_STATUS * Status, BOOLEAN Terminate);
CHAR16 * _F_VAR_GetCHAR16(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINTN * Length, EFI_STATUS * Status, BOOLEAN Terminate);

// Get variable data, if variable exists its data will be copied to newly allocated buffer in Data,
// DataSize will be set to size of data, variable Attributes will be put to Attributes variable if not NULL
// Attributes and Data can be NULL
EFI_STATUS _F_VAR_GetData(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, VOID ** Data, UINTN * DataSize);

// Get variable data, if variable exists its data will be returned in newly allocated buffer
// If Attributes is not NULL, it will be set to variable attributes
// If DataSize is not NULL, it will be set to size of returned buffer
// If Status is not NULL, it will be set to return value
VOID * _F_VAR_GetDataD(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 * Attributes, UINTN * DataSize, EFI_STATUS * Status);

// Set variable as UINT8
static EFI_STATUS _F_VAR_SetU8(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, UINT8 In)
{
    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, sizeof(UINT8), &In);
}

// Set variable as UINT16
static EFI_STATUS _F_VAR_SetU16(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, UINT16 In)
{
    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, sizeof(UINT16), &In);
}

// Set variable as UINT32
static EFI_STATUS _F_VAR_SetU32(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, UINT32 In)
{
    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, sizeof(UINT32), &In);
}

// Set variable as UINT64
static EFI_STATUS _F_VAR_SetU64(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, UINT64 In)
{
    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, sizeof(UINT64), &In);
}

// Set variable as string, if IncNUL is set, variable will be saved including NUL character
// If String is NULL, variable will be deleted if present
EFI_STATUS _F_VAR_SetCHAR8(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, CHAR8 * String, BOOLEAN IncNUL);
EFI_STATUS _F_VAR_SetCHAR16(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, CHAR16 * String, BOOLEAN IncNUL);

// Set variable data, if Data is NULL, variable will be deleted if present
static EFI_STATUS _F_VAR_SetData(const EFI_GUID * VendorGUID, const CHAR16 * VariableName, UINT32 Attributes, VOID * Data, UINTN Size)
{
    return gRT->SetVariable((CHAR16 *)VariableName, (EFI_GUID *)VendorGUID, Attributes, Size, Data);
}

//------------------------------------------------------------------------------

// Initialize find handle
// Hnd will be memset before usage
// If VendorGUID is not NULL, search will be limited to variables with VendorGUID
// If VariablePrefix is not NULL, search will be limited to variables begining with VariablePrefix
EFI_STATUS _F_VAR_FindInit(_T_VAR_FindHnd * Hnd, const EFI_GUID * VendorGUID, const CHAR16 * VariablePrefix);

// Find next variable, Hnd must be initialized
// If VendorGUID is not NULL, it will be set with pointer to VendorGUID of found variable
// If Status is not NULL, it will be filled with return value
// Return is pointer to found VariableName or NULL if not found or error occured, DO NOT FREE
const CHAR16 * _F_VAR_FindNext(_T_VAR_FindHnd * Hnd, EFI_GUID ** VendorGUID, EFI_STATUS * Status);

// Cleanup find handle
// Do not call with uninitialized Hnd
void _F_VAR_FindCleanup(_T_VAR_FindHnd * Hnd);

//------------------------------------------------------------------------------
#endif // _H_EFI_VARIABLES
//------------------------------------------------------------------------------
