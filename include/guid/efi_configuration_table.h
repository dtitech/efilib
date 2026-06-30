//------------------------------------------------------------------------------
// @file
// EFI Configuration Table
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
// ADDED: EFI 1.10
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_CONFIGURATION_TABLE
#define _H_EFI_CONFIGURATION_TABLE
//------------------------------------------------------------------------------
#include <guid/efi_properties_table.h>
#include <guid/efi_rt_properties_table.h>
#include <guid/efi_memory_attributes_table.h>
#include <guid/efi_memory_range_capsule.h>
#include <guid/efi_system_resource_table.h>
//------------------------------------------------------------------------------

// ACPI 2.0 or newer tables should use EFI_ACPI_TABLE_GUID
#define EFI_ACPI_TABLE_GUID                 { 0x8868E871, 0xE4F1, 0x11D3, { 0xBC, 0x22, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 } }
#define EFI_ACPI_20_TABLE_GUID              EFI_ACPI_TABLE_GUID
#define ACPI_TABLE_GUID                     { 0xEB9D2D30, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define ACPI_10_TABLE_GUID                  ACPI_TABLE_GUID

#define SAL_SYSTEM_TABLE_GUID               { 0xEB9D2D32, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define MPS_TABLE_GUID                      { 0xEB9D2D2F, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

#define SMBIOS_TABLE_GUID                   { 0xEB9D2D31, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define SMBIOS3_TABLE_GUID                  { 0xF2FD1544, 0x9794, 0x4A2C, { 0x99, 0x2E, 0xE5, 0xBB, 0xCF, 0x20, 0xE3, 0x94 } }

// JSON Configuration Tables
#define EFI_JSON_CONFIG_DATA_TABLE_GUID     { 0x87367f87, 0x1119, 0x41ce, { 0xaa, 0xec, 0x8b, 0xe0, 0x11, 0x1f, 0x55, 0x8a } }
#define EFI_JSON_CAPSULE_DATA_TABLE_GUID    { 0x35e7a725, 0x8dd2, 0x4cac, { 0x80, 0x11, 0x33, 0xcd, 0xa8, 0x10, 0x90, 0x56 } }
#define EFI_JSON_CAPSULE_RESULT_TABLE_GUID  { 0xdbc461c3, 0xb3de, 0x422a, { 0xb9, 0xb4, 0x98, 0x86, 0xfd, 0x49, 0xa1, 0xe5 } }

// Devicetree table, in Flattened Devicetree Blob (DTB) format
#define EFI_DTB_TABLE_GUID                  { 0xb1b621d5, 0xf19c, 0x41a5, { 0x83, 0x0b, 0xd9, 0x15, 0x2c, 0x69, 0xaa, 0xe0 } }

//------------------------------------------------------------------------------

typedef struct _EFI_CONFIGURATION_TABLE {
    EFI_GUID                                VendorGuid;
    VOID                                   *VendorTable;
} EFI_CONFIGURATION_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_CONFIGURATION_TABLE
//------------------------------------------------------------------------------
