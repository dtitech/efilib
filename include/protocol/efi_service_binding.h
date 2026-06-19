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

#define EFI_ISA_HC_SERVICE_BINDING_PROTOCOL_GUID { 0xFAD7933A, 0x6C21, 0x4234, { 0xA4, 0x34, 0x0A, 0x8A, 0x0D, 0x2B, 0x07, 0x81 } }
#define EFI_HASH_SERVICE_BINDING_PROTOCOL_GUID   { 0x42881C98, 0xA4F3, 0x44B0, { 0xA3, 0x9D, 0xDF, 0xA1, 0x86, 0x67, 0xD8, 0xCD } }
#define EFI_HASH2_SERVICE_BINDING_PROTOCOL_GUID  { 0xDA836F8D, 0x217F, 0x4CA0, { 0x99, 0xC2, 0x1C, 0xA4, 0xE1, 0x60, 0x77, 0xEA } }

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
