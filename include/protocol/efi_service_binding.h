//------------------------------------------------------------------------------
// @file
// EFI Service Binding Protocol
// ADDED: UEFI 2.0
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
