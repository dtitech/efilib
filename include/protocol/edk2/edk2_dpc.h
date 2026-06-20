//------------------------------------------------------------------------------
// @file
// EDK2 Deferred Procedure Call Protocol
//
// Copyright (c) 2007 - 2018, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_DPC_PROTOCOL
#define _H_EDK2_DPC_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DPC_PROTOCOL_GUID          { 0x480F8AE9, 0xC46, 0x4AA9, { 0xBC, 0x89, 0xDB, 0x9F, 0xBA, 0x61, 0x98, 0x06 } }

//------------------------------------------------------------------------------

struct _EFI_DPC_PROTOCOL;
typedef struct _EFI_DPC_PROTOCOL EFI_DPC_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_DPC_PROCEDURE)(IN VOID *DpcContext);

typedef EFI_STATUS (EFIAPI *EFI_DPC_QUEUE_DPC)(IN EFI_DPC_PROTOCOL *This, IN EFI_TPL DpcTpl, IN EFI_DPC_PROCEDURE DpcProcedure, IN VOID *DpcContext OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DPC_DISPATCH_DPC)(IN EFI_DPC_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_DPC_PROTOCOL {
    EFI_DPC_QUEUE_DPC        QueueDpc;
    EFI_DPC_DISPATCH_DPC     DispatchDpc;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_DPC_PROTOCOL
//------------------------------------------------------------------------------
