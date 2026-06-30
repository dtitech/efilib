//------------------------------------------------------------------------------
// @file
// EFI ACPI Support Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ACPI_SUPPORT_PROTOCOL
#define _H_EFI_ACPI_SUPPORT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ACPI_SUPPORT_PROTOCOL_GUID { 0xDBFF9D55, 0x89B7, 0x46DA, {0xBD, 0xDF, 0x67, 0x7D, 0x3D, 0xC0, 0x24, 0x1D } }
#define EFI_ACPI_SUPPORT_GUID EFI_ACPI_SUPPORT_PROTOCOL_GUID

#define EFI_ACPI_TABLE_VERSION_NONE    (1 << 0)
#define EFI_ACPI_TABLE_VERSION_1_0B    (1 << 1)
#define EFI_ACPI_TABLE_VERSION_2_0     (1 << 2)
#define EFI_ACPI_TABLE_VERSION_3_0     (1 << 3)
#define EFI_ACPI_TABLE_VERSION_4_0     (1 << 4)
#define EFI_ACPI_TABLE_VERSION_5_0     (1 << 5)

//------------------------------------------------------------------------------

typedef UINT32 EFI_ACPI_TABLE_VERSION;

struct _EFI_ACPI_SUPPORT_PROTOCOL;
typedef struct _EFI_ACPI_SUPPORT_PROTOCOL EFI_ACPI_SUPPORT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ACPI_GET_ACPI_TABLE)(IN EFI_ACPI_SUPPORT_PROTOCOL *This, IN INTN Index, OUT VOID **Table, OUT EFI_ACPI_TABLE_VERSION *Version, OUT UINTN *Handle);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_SET_ACPI_TABLE)(IN EFI_ACPI_SUPPORT_PROTOCOL *This, IN VOID *Table OPTIONAL, IN BOOLEAN Checksum, IN EFI_ACPI_TABLE_VERSION Version, IN OUT UINTN *Handle);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_PUBLISH_TABLES)(IN EFI_ACPI_SUPPORT_PROTOCOL *This, IN EFI_ACPI_TABLE_VERSION Version);

//------------------------------------------------------------------------------

struct _EFI_ACPI_SUPPORT_PROTOCOL {
    EFI_ACPI_GET_ACPI_TABLE       GetAcpiTable;
    EFI_ACPI_SET_ACPI_TABLE       SetAcpiTable;
    EFI_ACPI_PUBLISH_TABLES       PublishTables;
};


//------------------------------------------------------------------------------
#endif // _H_EFI_ACPI_TABLE_PROTOCOL
//------------------------------------------------------------------------------
