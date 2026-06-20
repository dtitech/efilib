//------------------------------------------------------------------------------
// @file
// EFI Service Binding Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SERVICE_BINDING_PROTOCOL
#define _H_EFI_SERVICE_BINDING_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// TODO:
// EFI_MANAGED_NETWORK_SERVICE_BINDING_PROTOCOL
// EFI_ARP_SERVICE_BINDING_PROTOCOL
// EFI_EAP_SERVICE_BINDING_PROTOCOL
// EFI_IP4_SERVICE_BINDING_PROTOCOL
// EFI_TCP4_SERVICE_BINDING_PROTOCOL
// EFI_UDP4_SERVICE_BINDING_PROTOCOL
// EFI_MTFTP4_SERVICE_BINDING_PROTOCOL
// EFI_DHCP4_SERVICE_BINDING_PROTOCOL
// EFI_REST_EX_SERVICE_BINDING_PROTOCOL

//------------------------------------------------------------------------------

struct _EFI_SERVICE_BINDING_PROTOCOL;
typedef struct _EFI_SERVICE_BINDING_PROTOCOL EFI_SERVICE_BINDING_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SERVICE_BINDING_CREATE_CHILD)(IN EFI_SERVICE_BINDING_PROTOCOL *This, IN OUT EFI_HANDLE *ChildHandle);
typedef EFI_STATUS (EFIAPI *EFI_SERVICE_BINDING_DESTROY_CHILD)(IN EFI_SERVICE_BINDING_PROTOCOL *This, IN EFI_HANDLE ChildHandle);

//------------------------------------------------------------------------------

struct _EFI_SERVICE_BINDING_PROTOCOL {
    EFI_SERVICE_BINDING_CREATE_CHILD             CreateChild;
    EFI_SERVICE_BINDING_DESTROY_CHILD            DestroyChild;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SERVICE_BINDING_PROTOCOL
//------------------------------------------------------------------------------
