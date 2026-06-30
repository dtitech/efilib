//------------------------------------------------------------------------------
// @file
// EFI Super IO Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SIO_PROTOCOL
#define _H_EFI_SIO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SIO_PROTOCOL_GUID          { 0x215FDD18, 0xBD50, 0x4FEB, { 0x89, 0x0B, 0x58, 0xCA, 0x0B, 0x47, 0x39, 0xE9 } }

//------------------------------------------------------------------------------

typedef union _ACPI_SMALL_RESOURCE_HEADER {
    UINT8          Byte;
    struct {
        UINT8      Length:3;
        UINT8      Name:4;
        UINT8      Type:1;
    } Bits;
} ACPI_SMALL_RESOURCE_HEADER;

typedef struct _ACPI_LARGE_RESOURCE_HEADER {
    union {
        UINT8      Byte;
        struct {
            UINT8  Name:7;
            UINT8  Type:1;
        } Bits;
    } Header;
    UINT16         Length;
} ACPI_LARGE_RESOURCE_HEADER;

typedef union _ACPI_RESOURCE_HEADER_PTR {
    ACPI_SMALL_RESOURCE_HEADER   *SmallHeader;
    ACPI_LARGE_RESOURCE_HEADER   *LargeHeader;
} ACPI_RESOURCE_HEADER_PTR;

typedef struct _EFI_SIO_REGISTER_MODIFY {
    UINT8                         Register;
    UINT8                         AndMask;
    UINT8                         OrMask;
} EFI_SIO_REGISTER_MODIFY;

struct _EFI_SIO_PROTOCOL;
typedef struct _EFI_SIO_PROTOCOL EFI_SIO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SIO_REGISTER_ACCESS)(IN CONST EFI_SIO_PROTOCOL *This, IN BOOLEAN Write, IN BOOLEAN ExitCfgMode, IN UINT8 Register, IN OUT UINT8 *Value);
typedef EFI_STATUS (EFIAPI *EFI_SIO_GET_RESOURCES)(IN CONST EFI_SIO_PROTOCOL *This, OUT ACPI_RESOURCE_HEADER_PTR *ResourceList);
typedef EFI_STATUS (EFIAPI *EFI_SIO_SET_RESOURCES)(IN CONST EFI_SIO_PROTOCOL *This, IN ACPI_RESOURCE_HEADER_PTR ResourceList);
typedef EFI_STATUS (EFIAPI *EFI_SIO_POSSIBLE_RESOURCES)(IN CONST EFI_SIO_PROTOCOL *This, OUT ACPI_RESOURCE_HEADER_PTR *ResourceCollection);
typedef EFI_STATUS (EFIAPI *EFI_SIO_MODIFY)( IN CONST EFI_SIO_PROTOCOL *This, IN CONST EFI_SIO_REGISTER_MODIFY *Command, IN UINTN NumberOfCommands);

//------------------------------------------------------------------------------

struct _EFI_SIO_PROTOCOL {
    EFI_SIO_REGISTER_ACCESS       RegisterAccess;
    EFI_SIO_GET_RESOURCES         GetResources;
    EFI_SIO_SET_RESOURCES         SetResources;
    EFI_SIO_POSSIBLE_RESOURCES    PossibleResources;
    EFI_SIO_MODIFY                Modify;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SIO_PROTOCOL
//------------------------------------------------------------------------------
