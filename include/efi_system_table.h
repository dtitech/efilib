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
#include <guid/efi_configuration_table.h>
#include <protocol/efi_simple_text_input.h>
#include <protocol/efi_simple_text_output.h>
#include <efi_runtime_services.h>
#include <efi_boot_services.h>
//------------------------------------------------------------------------------

#define EFI_SYSTEM_TABLE_SIGNATURE          0x5453595320494249llu
#define EFI_SYSTEM_TABLE_REVISION           EFI_2_110_SPECIFICATION_VERSION

//------------------------------------------------------------------------------

typedef struct _EFI_SYSTEM_TABLE_POINTER {
    UINT64                   Signature;
    EFI_PHYSICAL_ADDRESS     EfiSystemTableBase;
    UINT32                   Crc32;
} EFI_SYSTEM_TABLE_POINTER;

struct _EFI_SYSTEM_TABLE;
typedef struct _EFI_SYSTEM_TABLE EFI_SYSTEM_TABLE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IMAGE_ENTRY_POINT)(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable);

//------------------------------------------------------------------------------

struct _EFI_SYSTEM_TABLE {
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
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SYSTEM_TABLE
//------------------------------------------------------------------------------
