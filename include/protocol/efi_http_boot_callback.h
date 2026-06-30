//------------------------------------------------------------------------------
// @file
// EFI HTTP Boot Callback Protocol
// ADDED: UEFI 2.7
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HTTP_BOOT_CALLBACK_PROTOCOL
#define _H_EFI_HTTP_BOOT_CALLBACK_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_HTTP_BOOT_CALLBACK_PROTOCOL_GUID { 0xBA23B311, 0x343D, 0x11E6, { 0x91, 0x85, 0x58, 0x20, 0xB1, 0xD6, 0x52, 0x99 } }

//------------------------------------------------------------------------------

typedef enum _EFI_HTTP_BOOT_CALLBACK_DATA_TYPE {
    HttpBootDhcp4,
    HttpBootDhcp6,
    HttpBootHttpRequest,
    HttpBootHttpResponse,
    HttpBootHttpEntityBody,
    HttpBootHttpAuthInfo,
    HttpBootTypeMax
} EFI_HTTP_BOOT_CALLBACK_DATA_TYPE;

struct _EFI_HTTP_BOOT_CALLBACK_PROTOCOL;
typedef struct _EFI_HTTP_BOOT_CALLBACK_PROTOCOL EFI_HTTP_BOOT_CALLBACK_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HTTP_BOOT_CALLBACK)(IN EFI_HTTP_BOOT_CALLBACK_PROTOCOL *This, IN EFI_HTTP_BOOT_CALLBACK_DATA_TYPE DataType, IN BOOLEAN Received, IN UINT32 DataLength, IN VOID *Data OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_HTTP_BOOT_CALLBACK_PROTOCOL {
    EFI_HTTP_BOOT_CALLBACK             Callback;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HTTP_BOOT_CALLBACK_PROTOCOL
//------------------------------------------------------------------------------
