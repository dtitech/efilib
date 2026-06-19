//------------------------------------------------------------------------------
// @file
// ACPI GUIDs
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ACPI
#define _H_EFI_ACPI
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// ACPI 2.0 or newer tables should use EFI_ACPI_TABLE_GUID
#define EFI_ACPI_TABLE_GUID                 { 0x8868E871, 0xE4F1, 0x11D3, { 0xBC, 0x22, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 } }
#define EFI_ACPI_20_TABLE_GUID              EFI_ACPI_TABLE_GUID
#define ACPI_TABLE_GUID                     { 0xEB9D2D30, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define ACPI_10_TABLE_GUID                  ACPI_TABLE_GUID

//------------------------------------------------------------------------------
#endif // _H_EFI_ACPI
//------------------------------------------------------------------------------
