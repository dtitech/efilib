//------------------------------------------------------------------------------
// @file
// EFI Timestamp Protocol
// ADDED: UEFI 2.4
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TIMESTAMP_PROTOCOL
#define _H_EFI_TIMESTAMP_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_TIMESTAMP_PROTOCOL_GUID { 0xAFBFDE41, 0x2E6E, 0x4262, { 0xBA, 0x65, 0x62, 0xB9, 0x23, 0x6E, 0x54, 0x95 } }

//------------------------------------------------------------------------------

typedef struct {
   UINT64                         Frequency;
   UINT64                         EndValue;
} EFI_TIMESTAMP_PROPERTIES;

//------------------------------------------------------------------------------

typedef UINT64 (EFIAPI *TIMESTAMP_GET)(VOID);
typedef EFI_STATUS (EFIAPI *TIMESTAMP_GET_PROPERTIES)(OUT EFI_TIMESTAMP_PROPERTIES *Properties);

//------------------------------------------------------------------------------

typedef struct _EFI_TIMESTAMP_PROTOCOL {
   TIMESTAMP_GET                  GetTimestamp;
   TIMESTAMP_GET_PROPERTIES       GetProperties;
} EFI_TIMESTAMP_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_TIMESTAMP_PROTOCOL
//------------------------------------------------------------------------------
