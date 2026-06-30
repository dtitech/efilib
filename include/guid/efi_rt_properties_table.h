//------------------------------------------------------------------------------
// @file
// EFI Properties Table
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
// ADDED: UEFI 2.8
// Replaces EFI_PROPERTIES_TABLE
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_RT_PROPERTIES_TABLE
#define _H_EFI_RT_PROPERTIES_TABLE
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_RT_PROPERTIES_TABLE_GUID        { 0xEB66918A, 0x7EEF, 0x402A, { 0x84, 0x2E, 0x93, 0x1D, 0x21, 0xC3, 0x8A, 0xE9 } }

#define EFI_RT_PROPERTIES_TABLE_VERSION     0x1

#define EFI_RT_SUPPORTED_GET_TIME                          0x0001
#define EFI_RT_SUPPORTED_SET_TIME                          0x0002
#define EFI_RT_SUPPORTED_GET_WAKEUP_TIME                   0x0004
#define EFI_RT_SUPPORTED_SET_WAKEUP_TIME                   0x0008
#define EFI_RT_SUPPORTED_GET_VARIABLE                      0x0010
#define EFI_RT_SUPPORTED_GET_NEXT_VARIABLE_NAME            0x0020
#define EFI_RT_SUPPORTED_SET_VARIABLE                      0x0040
#define EFI_RT_SUPPORTED_SET_VIRTUAL_ADDRESS_MAP           0x0080
#define EFI_RT_SUPPORTED_CONVERT_POINTER                   0x0100
#define EFI_RT_SUPPORTED_GET_NEXT_HIGH_MONOTONIC_COUNT     0x0200
#define EFI_RT_SUPPORTED_RESET_SYSTEM                      0x0400
#define EFI_RT_SUPPORTED_UPDATE_CAPSULE                    0x0800
#define EFI_RT_SUPPORTED_QUERY_CAPSULE_CAPABILITIES        0x1000
#define EFI_RT_SUPPORTED_QUERY_VARIABLE_INFO               0x2000

//------------------------------------------------------------------------------

typedef struct _EFI_RT_PROPERTIES_TABLE {
    UINT16                   Version;
    UINT16                   Length;
    UINT32                   RuntimeServicesSupported;
} EFI_RT_PROPERTIES_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_RT_PROPERTIES_TABLE
//------------------------------------------------------------------------------
