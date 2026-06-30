//------------------------------------------------------------------------------
// @file
// EFI ACPI S3 Save Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ACPI_S3_SAVE_PROTOCOL
#define _H_EFI_ACPI_S3_SAVE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ACPI_S3_SAVE_GUID_PROTOCOL_GUID { 0x125F2DE1, 0xFB85, 0x440C, { 0xA5, 0x4C, 0x4D, 0x99, 0x35, 0x8A, 0x8D, 0x38 } }

// For backward compatibility
#define EFI_ACPI_S3_SAVE_GUID EFI_ACPI_S3_SAVE_GUID_PROTOCOL_GUID

//------------------------------------------------------------------------------

struct _EFI_ACPI_S3_SAVE_PROTOCOL;
typedef struct _EFI_ACPI_S3_SAVE_PROTOCOL EFI_ACPI_S3_SAVE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ACPI_GET_LEGACY_MEMORY_SIZE)(IN EFI_ACPI_S3_SAVE_PROTOCOL *This, OUT UINTN *Size);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_S3_SAVE)(IN struct _EFI_ACPI_S3_SAVE_PROTOCOL *This, IN VOID *LegacyMemoryAddress);

//------------------------------------------------------------------------------

struct _EFI_ACPI_S3_SAVE_PROTOCOL {
    EFI_ACPI_GET_LEGACY_MEMORY_SIZE    GetLegacyMemorySize;
    EFI_ACPI_S3_SAVE                   S3Save;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_ACPI_S3_SAVE_PROTOCOL
//------------------------------------------------------------------------------
