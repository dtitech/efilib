//------------------------------------------------------------------------------
// @file
// EFILIB - ACPI tables manipulation utils
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_ACPI
#define _H_EFILIB_ACPI
//------------------------------------------------------------------------------
#include <efilib_global.h>
#include <acpi/acpi.h>
//------------------------------------------------------------------------------

typedef struct _ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER   _T_ACPI_RSDP;

#pragma pack(push,1)
typedef struct _S_ACPI_RSDT
{
   ACPI_DESCRIPTION_HEADER        Header;
   UINT32                         Ptr[];
} _T_ACPI_RSDT;

typedef struct _S_ACPI_XSDT
{
   ACPI_DESCRIPTION_HEADER        Header;
   UINT64                         Ptr[];
} _T_ACPI_XSDT;
#pragma pack(pop)

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_ACPI_GetRSDT(_T_ACPI_RSDT ** RSDT);
EFI_STATUS EFIAPI _F_ACPI_GetXSDT(_T_ACPI_XSDT ** XSDT);

EFI_STATUS EFIAPI _F_ACPI_GetTable(_T_ACPI_XSDT * XSDT, ACPI_DESCRIPTION_HEADER **Table, UINTN *Next, UINT32 Signature);
EFI_STATUS EFIAPI _F_ACPI_GetTableD(ACPI_DESCRIPTION_HEADER **Table, UINT32 Signature);
EFI_STATUS EFIAPI _F_ACPI_CheckTable(ACPI_DESCRIPTION_HEADER *Table);

EFI_STATUS EFIAPI _F_ACPI_InstallTable(void *Buffer, UINTN Size, UINTN *Key);

void EFIAPI _F_ACPI_InitTable(ACPI_DESCRIPTION_HEADER *Table, UINTN Size, UINT32 Signature);
void EFIAPI _F_ACPI_FinishTable(ACPI_DESCRIPTION_HEADER *Table);

//------------------------------------------------------------------------------
#endif // _H_EFILIB_ACPI
//------------------------------------------------------------------------------
