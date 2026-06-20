//------------------------------------------------------------------------------
// @file
// EFI ACPI SDT Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ACPI_SDT_PROTOCOL
#define _H_EFI_ACPI_SDT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <acpi/acpi.h>
//------------------------------------------------------------------------------

#define EFI_ACPI_SDT_PROTOCOL_GUID          { 0xEB97088E, 0xCFDF, 0x49C6, { 0xBE, 0x4B, 0xD9, 0x06, 0xA5, 0xB2, 0x0E, 0x86 } }

#define EFI_ACPI_TABLE_VERSION_NONE         (1 << 0)
#define EFI_ACPI_TABLE_VERSION_1_0B         (1 << 1)
#define EFI_ACPI_TABLE_VERSION_2_0          (1 << 2)
#define EFI_ACPI_TABLE_VERSION_3_0          (1 << 3)
#define EFI_ACPI_TABLE_VERSION_4_0          (1 << 4)
#define EFI_ACPI_TABLE_VERSION_5_0          (1 << 5)

#define EFI_ACPI_DATA_TYPE_NONE             0
#define EFI_ACPI_DATA_TYPE_OPCODE           1
#define EFI_ACPI_DATA_TYPE_NAME_STRING      2
#define EFI_ACPI_DATA_TYPE_OP               3
#define EFI_ACPI_DATA_TYPE_UINT             4
#define EFI_ACPI_DATA_TYPE_STRING           5
#define EFI_ACPI_DATA_TYPE_CHILD            6

//------------------------------------------------------------------------------

typedef ACPI_DESCRIPTION_HEADER   EFI_ACPI_SDT_HEADER;

typedef VOID      *EFI_ACPI_HANDLE;
typedef UINT32     EFI_ACPI_TABLE_VERSION;
typedef UINT32     EFI_ACPI_DATA_TYPE;

struct _EFI_ACPI_SDT_PROTOCOL;
typedef struct _EFI_ACPI_SDT_PROTOCOL EFI_ACPI_SDT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ACPI_NOTIFICATION_FN)(IN EFI_ACPI_SDT_HEADER *Table, IN EFI_ACPI_TABLE_VERSION Version, IN UINTN TableKey);

typedef EFI_STATUS (EFIAPI *EFI_ACPI_GET_TABLE)(IN UINTN Index, OUT EFI_ACPI_SDT_HEADER **Table, OUT EFI_ACPI_TABLE_VERSION *Version, OUT UINTN *TableKey);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_REGISTER_NOTIFY)(IN BOOLEAN Register, IN EFI_ACPI_NOTIFICATION_FN Notification);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_OPEN)(IN VOID *Buffer, OUT EFI_ACPI_HANDLE *Handle);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_OPEN_SDT)(IN UINTN TableKey, OUT EFI_ACPI_HANDLE *Handle);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_CLOSE)(IN EFI_ACPI_HANDLE Handle);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_GET_CHILD)(IN EFI_ACPI_HANDLE ParentHandle, IN OUT EFI_ACPI_HANDLE *Handle);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_GET_OPTION)(IN EFI_ACPI_HANDLE Handle, IN UINTN Index, OUT EFI_ACPI_DATA_TYPE *DataType, OUT CONST VOID **Data, OUT UINTN *DataSize);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_SET_OPTION)(IN EFI_ACPI_HANDLE Handle, IN UINTN Index, IN CONST VOID *Data, IN UINTN DataSize);
typedef EFI_STATUS (EFIAPI *EFI_ACPI_FIND_PATH)(IN EFI_ACPI_HANDLE HandleIn, IN VOID *AcpiPath, OUT EFI_ACPI_HANDLE *HandleOut);

//------------------------------------------------------------------------------

struct _EFI_ACPI_SDT_PROTOCOL {
    EFI_ACPI_TABLE_VERSION        AcpiVersion;
    EFI_ACPI_GET_TABLE            GetAcpiTable;
    EFI_ACPI_REGISTER_NOTIFY      RegisterNotify;
    EFI_ACPI_OPEN                 Open;
    EFI_ACPI_OPEN_SDT             OpenSdt;
    EFI_ACPI_CLOSE                Close;
    EFI_ACPI_GET_CHILD            GetChild;
    EFI_ACPI_GET_OPTION           GetOption;
    EFI_ACPI_SET_OPTION           SetOption;
    EFI_ACPI_FIND_PATH            FindPath;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_ACPI_SDT_PROTOCOL
//------------------------------------------------------------------------------
