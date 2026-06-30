//------------------------------------------------------------------------------
// @file
// EFI EAP Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_EAP_PROTOCOL
#define _H_EFI_EAP_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_EAP_PROTOCOL_GUID          { 0x5D9F96DB, 0xE731, 0x4CAA, { 0xA0, 0x0D, 0x72, 0xE1, 0x87, 0xCD, 0x77, 0x62 } }

#define EFI_EAP_TYPE_TLS               13 // REQUIRED - RFC 5216

//------------------------------------------------------------------------------

struct _EFI_EAP_PROTOCOL;
typedef struct _EFI_EAP_PROTOCOL EFI_EAP_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_EAP_BUILD_RESPONSE_PACKET)(IN EFI_PORT_HANDLE PortNumber, IN UINT8 *RequestBuffer, IN UINTN RequestSize, IN UINT8 *Buffer, IN OUT UINTN *BufferSize);

typedef EFI_STATUS (EFIAPI *EFI_EAP_SET_DESIRED_AUTHENTICATION_METHOD)(IN struct _EFI_EAP_PROTOCOL *This, IN UINT8 EapAuthType);
typedef EFI_STATUS (EFIAPI *EFI_EAP_REGISTER_AUTHENTICATION_METHOD)(IN struct _EFI_EAP_PROTOCOL *This, IN UINT8 EapAuthType, IN EFI_EAP_BUILD_RESPONSE_PACKET Handler);

//------------------------------------------------------------------------------

struct _EFI_EAP_PROTOCOL {
    EFI_EAP_SET_DESIRED_AUTHENTICATION_METHOD    SetDesiredAuthMethod;
    EFI_EAP_REGISTER_AUTHENTICATION_METHOD       RegisterAuthMethod;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_EAP_PROTOCOL
//------------------------------------------------------------------------------
