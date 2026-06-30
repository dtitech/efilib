//------------------------------------------------------------------------------
// @file
// EFI Get PCD Info Protocol
// ADDED: PI 1.2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_GET_PCD_INFO_PROTOCOL
#define _H_EFI_GET_PCD_INFO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_GET_PCD_INFO_PROTOCOL_GUID { 0xFD0F4478, 0x0EFD, 0x461D, { 0xBA, 0x2D, 0xE5, 0x8C, 0x45, 0xFD, 0x5F, 0x5E } }

//------------------------------------------------------------------------------

typedef enum _EFI_PCD_TYPE {
    EFI_PCD_TYPE_8,
    EFI_PCD_TYPE_16,
    EFI_PCD_TYPE_32,
    EFI_PCD_TYPE_64,
    EFI_PCD_TYPE_BOOL,
    EFI_PCD_TYPE_PTR
} EFI_PCD_TYPE;

typedef struct _EFI_PCD_INFO {
    EFI_PCD_TYPE             PcdType;
    UINTN                    PcdSize;
    CHAR8                   *PcdName;
} EFI_PCD_INFO;

struct _EFI_GET_PCD_INFO_PROTOCOL;
typedef struct _EFI_GET_PCD_INFO_PROTOCOL EFI_GET_PCD_INFO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_GET_PCD_INFO_PROTOCOL_GET_INFO)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, OUT EFI_PCD_INFO *PcdInfo);
typedef UINTN (EFIAPI *EFI_GET_PCD_INFO_PROTOCOL_GET_SKU)(VOID);

//------------------------------------------------------------------------------

struct _EFI_GET_PCD_INFO_PROTOCOL {
    EFI_GET_PCD_INFO_PROTOCOL_GET_INFO      GetInfo;
    EFI_GET_PCD_INFO_PROTOCOL_GET_SKU       GetSku;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_GET_PCD_INFO_PROTOCOL
//------------------------------------------------------------------------------
