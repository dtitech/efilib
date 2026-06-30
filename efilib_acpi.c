//------------------------------------------------------------------------------
// @file
// EFILIB - ACPI tables manipulation utils
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_acpi.h"
//------------------------------------------------------------------------------
#include <efilib_debug.h>
#include <guid/efi_configuration_table.h>
#include <protocol/efi_acpi_table.h>
//------------------------------------------------------------------------------

const UINT8 dtACPI_RsdPtr[] = { 0x52, 0x53, 0x44, 0x20, 0x50, 0x54, 0x52, 0x20 };

const UINT8 dtACPI_OemId[]  = { 0x44, 0x54, 0x49, 0x54, 0x00, 0x00 }; // DTIT
const UINT8 dtACPI_TblUnk[] = { 0x44, 0x54, 0x49, 0x54, 0x45, 0x43, 0x48, 0x00 }; // DTITECH
const UINT8 dtACPI_AslId[]  = { 0x44, 0x54, 0x49, 0x00 }; // DTI

//------------------------------------------------------------------------------

static int EFIAPI ACPI_CheckRSDP(_T_ACPI_RSDP * RSDP)
{
    if (RSDP->Signature != *(UINT64 *)dtACPI_RsdPtr)
        return -1;

    if (RSDP->Revision < 2)
        return -1;

    const UINT8 *i_Buffer = (UINT8 *)RSDP;
    UINT8 i_ChkSum = 0;
    for (UINTN i_Pos = 0; i_Pos < sizeof(_T_ACPI_RSDP); i_Pos++)
        i_ChkSum += i_Buffer[i_Pos];

    if (i_ChkSum != 0)
        return -1;

    return 0;
}

EFI_STATUS EFIAPI _F_ACPI_GetRSDT(_T_ACPI_RSDT ** RSDT)
{
    const EFI_GUID i_AT_GUID = EFI_ACPI_TABLE_GUID;
    const UINTN i_Count = gST->NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE *i_CT = gST->ConfigurationTable;

    for (UINTN i_Pos = 0; i_Pos < i_Count; i_Pos++)
    {
        if (_F_IsEqualGUID(&(i_CT[i_Pos].VendorGuid), &i_AT_GUID))
        {
            _T_ACPI_RSDP *i_RSDP = (_T_ACPI_RSDP *)(i_CT[i_Pos].VendorTable);

            if (ACPI_CheckRSDP(i_RSDP) == 0)
            {
                *RSDT = (_T_ACPI_RSDT *)(UINTN)i_RSDP->RsdtAddress;
                return EFI_SUCCESS;
            }
        }
    }

    *RSDT = NULL;
    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_ACPI_GetXSDT(_T_ACPI_XSDT ** XSDT)
{
    const EFI_GUID i_AT_GUID = EFI_ACPI_TABLE_GUID;
    const UINTN i_Count = gST->NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE *i_CT = gST->ConfigurationTable;

    for (UINTN i_Pos = 0; i_Pos < i_Count; i_Pos++)
    {
        if (_F_IsEqualGUID(&(i_CT[i_Pos].VendorGuid), &i_AT_GUID))
        {
            _T_ACPI_RSDP *i_RSDP = (_T_ACPI_RSDP *)(i_CT[i_Pos].VendorTable);

            if (ACPI_CheckRSDP(i_RSDP) == 0)
            {
                *XSDT = (_T_ACPI_XSDT *)(UINTN)i_RSDP->XsdtAddress;
                return EFI_SUCCESS;
            }
        }
    }

    *XSDT = NULL;
    return EFI_NOT_FOUND;
}

EFI_STATUS EFIAPI _F_ACPI_GetTable(_T_ACPI_XSDT * XSDT, ACPI_DESCRIPTION_HEADER **Table, UINTN *Next, UINT32 Signature)
{
    UINTN i_Count = XSDT->Header.Length - sizeof(_T_ACPI_XSDT);

    for (UINTN i_Pos = *Next; i_Pos < i_Count; i_Pos++)
    {
        ACPI_DESCRIPTION_HEADER *i_Table = (ACPI_DESCRIPTION_HEADER *)(UINTN)XSDT->Ptr[i_Pos];

        if (i_Table->Signature == Signature)
        {
            *Next = i_Pos + 1;
            *Table = i_Table;
            return EFI_SUCCESS;
        }
    }

    return EFI_END_OF_FILE;
}

EFI_STATUS EFIAPI _F_ACPI_GetTableD(ACPI_DESCRIPTION_HEADER **Table, UINT32 Signature)
{
    _T_ACPI_XSDT *i_XSDT;

    if (_F_ACPI_GetXSDT(&i_XSDT) == EFI_SUCCESS)
    {
        UINTN i_Next = 0;

        return _F_ACPI_GetTable(i_XSDT, Table, &i_Next, Signature);
    }

    return EFI_NO_MEDIA;
}

EFI_STATUS EFIAPI _F_ACPI_CheckTable(ACPI_DESCRIPTION_HEADER *Table)
{
    const UINT8 *i_Buffer = (UINT8 *)Table;
    const UINTN i_Size = Table->Length;
    UINT8 i_ChkSum = 0;

    for (UINTN i_Pos = 0; i_Pos < i_Size; i_Pos++)
	    i_ChkSum += i_Buffer[i_Pos];

    if (i_ChkSum != 0)
        return -1;

    return 0;
}

EFI_STATUS EFIAPI _F_ACPI_InstallTable(void *Buffer, UINTN Size, UINTN *Key)
{
    const EFI_GUID i_ATP_GUID = EFI_ACPI_TABLE_PROTOCOL_GUID;
    EFI_STATUS i_Ret;
    EFI_ACPI_TABLE_PROTOCOL *i_ATP_IF;

    i_Ret = gBS->LocateProtocol((EFI_GUID *)&i_ATP_GUID, 0, (void **)&i_ATP_IF);
    if (i_Ret != EFI_SUCCESS)
    {
        #ifdef _DEBUG
	    _M_DEBUG_Print("Unable to locate ACPI protocol");
        #endif
	    return i_Ret;
    }

    i_Ret = i_ATP_IF->InstallAcpiTable(i_ATP_IF, Buffer, Size, Key);
    #ifdef _DEBUG
    if (i_Ret != EFI_SUCCESS)
	    _M_DEBUG_Print("Unable to install ACPI table");
    #endif
    return i_Ret;
}

void EFIAPI _F_ACPI_InitTable(ACPI_DESCRIPTION_HEADER *Table, UINTN Size, UINT32 Signature)
{
    Table->Signature = Signature;
    Table->Length = (UINT32)Size;
    Table->Revision = 1;
    Table->Checksum = 0;
    memcpy(&(Table->OemId), &dtACPI_OemId, sizeof(Table->OemId));
    memcpy(&(Table->OemTableId), &dtACPI_TblUnk, sizeof(Table->OemTableId));
    Table->OemRevision = 1;
    memcpy(&(Table->CreatorId), &dtACPI_AslId, sizeof(Table->CreatorId));
    Table->CreatorRevision = 666;
}

void EFIAPI _F_ACPI_FinishTable(ACPI_DESCRIPTION_HEADER *Table)
{
    const UINTN i_Size = Table->Length;
    UINT8 *i_Buffer = (UINT8 *)Table;
    UINT8 i_ChkSum = 0;

    Table->Checksum = 0xFF;
    for (UINTN i_Pos = 0; i_Pos < i_Size; i_Pos++)
	    i_ChkSum += i_Buffer[i_Pos];
    Table->Checksum = 0xFF - i_ChkSum;
}

//------------------------------------------------------------------------------
