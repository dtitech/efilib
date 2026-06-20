//------------------------------------------------------------------------------
// @file
// EDK2 Get PCD Info Protocol
//
// Different with the EFI_GET_PCD_INFO_PROTOCOL defined in PI 1.2.1 specification,
// the native PCD INFO PROTOCOL provide interfaces for dynamic and dynamic-ex type PCD.
// The interfaces for dynamic type PCD do not require the token space guid as parameter,
// but interfaces for dynamic-ex type PCD require token space guid as parameter.
//
// Copyright (c) 2013 - 2018, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_GET_PCD_INFO_PROTOCOL
#define _H_EDK2_GET_PCD_INFO_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_get_pcd_info.h>
//------------------------------------------------------------------------------

#define GET_PCD_INFO_PROTOCOL_GUID     { 0x5BE40F57, 0xFA68, 0x4610, { 0xBB, 0xBF, 0xE9, 0xC5, 0xFC, 0xDA, 0xD3, 0x65 } }

//------------------------------------------------------------------------------

struct _GET_PCD_INFO_PROTOCOL;
typedef struct _GET_PCD_INFO_PROTOCOL GET_PCD_INFO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *GET_PCD_INFO_PROTOCOL_GET_INFO)(IN UINTN TokenNumber, OUT EFI_PCD_INFO *PcdInfo);
typedef EFI_STATUS (EFIAPI *GET_PCD_INFO_PROTOCOL_GET_INFO_EX)(IN CONST EFI_GUID *Guid, IN UINTN TokenNumber, OUT EFI_PCD_INFO *PcdInfo);
typedef UINTN (EFIAPI *GET_PCD_INFO_PROTOCOL_GET_SKU)(VOID);

//------------------------------------------------------------------------------

struct _GET_PCD_INFO_PROTOCOL {
    GET_PCD_INFO_PROTOCOL_GET_INFO     GetInfo;
    GET_PCD_INFO_PROTOCOL_GET_INFO_EX  GetInfoEx;
    GET_PCD_INFO_PROTOCOL_GET_SKU      GetSku;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_GET_PCD_INFO_PROTOCOL
//------------------------------------------------------------------------------
