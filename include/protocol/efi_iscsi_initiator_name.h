//------------------------------------------------------------------------------
// @file
// EFI iSCSI Initiator Name Protocol
// ADDED: UEFI 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ISCSI_INITIATOR_NAME_PROTOCOL
#define _H_EFI_ISCSI_INITIATOR_NAME_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ISCSI_INITIATOR_NAME_PROTOCOL_GUID { 0x59324945, 0xEC44, 0x4C0D, { 0xB1, 0xCD, 0x9D, 0xB1, 0x39, 0xDF, 0x07, 0x0C } }

//------------------------------------------------------------------------------

struct _EFI_ISCSI_INITIATOR_NAME_PROTOCOL;
typedef struct _EFI_ISCSI_INITIATOR_NAME_PROTOCOL EFI_ISCSI_INITIATOR_NAME_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ISCSI_INITIATOR_NAME_GET)(IN EFI_ISCSI_INITIATOR_NAME_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_ISCSI_INITIATOR_NAME_SET)(IN EFI_ISCSI_INITIATOR_NAME_PROTOCOL *This, IN OUT UINTN *BufferSize, IN VOID *Buffer);

//------------------------------------------------------------------------------

typedef struct _EFI_ISCSI_INITIATOR_NAME_PROTOCOL {
    EFI_ISCSI_INITIATOR_NAME_GET       Get;
    EFI_ISCSI_INITIATOR_NAME_SET       Set;
} EFI_ISCSI_INITIATOR_NAME_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_ISCSI_INITIATOR_NAME_PROTOCOL
//------------------------------------------------------------------------------
