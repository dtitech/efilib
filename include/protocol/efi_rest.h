//------------------------------------------------------------------------------
// @file
// EFI REST Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_REST_PROTOCOL
#define _H_EFI_REST_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_http.h>
//------------------------------------------------------------------------------

#define EFI_REST_PROTOCOL_GUID    { 0x0DB48A36, 0x4E54, 0xEA9C, { 0x9B, 0x09, 0x1E, 0xA5, 0xBE, 0x3A, 0x66, 0x0B } }

//------------------------------------------------------------------------------

struct _EFI_REST_PROTOCOL;
typedef struct _EFI_REST_PROTOCOL EFI_REST_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_REST_SEND_RECEIVE)(IN EFI_REST_PROTOCOL *This, IN EFI_HTTP_MESSAGE *RequestMessage, OUT EFI_HTTP_MESSAGE *ResponseMessage);
typedef EFI_STATUS (EFIAPI *EFI_REST_GET_TIME)(IN EFI_REST_PROTOCOL *This, OUT EFI_TIME *Time);

//------------------------------------------------------------------------------

struct _EFI_REST_PROTOCOL {
    EFI_REST_SEND_RECEIVE         SendReceive;
    EFI_REST_GET_TIME             GetServiceTime;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_REST_PROTOCOL
//------------------------------------------------------------------------------
