//------------------------------------------------------------------------------
// @file
// EFI System Table definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SYSTEM_TABLE
#define _H_EFI_SYSTEM_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_simple_text_input.h>
#include <protocol/efi_simple_text_output.h>
#include <efi_runtime_services.h>
#include <efi_boot_services.h>
//------------------------------------------------------------------------------

#define SAL_SYSTEM_TABLE_GUID               { 0xEB9D2D32, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define MPS_TABLE_GUID                      { 0xEB9D2D2F, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

//------------------------------------------------------------------------------

typedef struct _EFI_CONFIGURATION_TABLE {
    EFI_GUID                                VendorGuid;
    VOID                                   *VendorTable;
} EFI_CONFIGURATION_TABLE;

typedef struct _EFI_SYSTEM_TABLE {
    EFI_TABLE_HEADER                        Hdr;
    CHAR16                                 *FirmwareVendor;
    UINT32                                  FirmwareRevision;
    EFI_HANDLE                              ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL         *ConIn;
    EFI_HANDLE                              ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL        *ConOut;
    EFI_HANDLE                              StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL        *StdErr;
    EFI_RUNTIME_SERVICES                   *RuntimeServices;
    EFI_BOOT_SERVICES                      *BootServices;
    UINTN                                   NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE                *ConfigurationTable;
} EFI_SYSTEM_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_SYSTEM_TABLE
//------------------------------------------------------------------------------
