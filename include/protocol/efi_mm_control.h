//------------------------------------------------------------------------------
// @file
// EFI Management Mode Control Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_CONTROL_PROTOCOL
#define _H_EFI_MM_CONTROL_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MM_CONTROL_PROTOCOL_GUID   { 0x843DC720, 0xAB1E, 0x42CB, { 0x93, 0x57, 0x8A, 0x00, 0x78, 0xF3, 0x56, 0x1B } }

//------------------------------------------------------------------------------

typedef UINTN EFI_MM_PERIOD;

struct _EFI_MM_CONTROL_PROTOCOL;
typedef struct _EFI_MM_CONTROL_PROTOCOL EFI_MM_CONTROL_PROTOCOL;
typedef struct _EFI_MM_CONTROL_PROTOCOL EFI_SMM_CONTROL2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_ACTIVATE)(IN CONST EFI_MM_CONTROL_PROTOCOL *This, IN OUT UINT8 *CommandPort OPTIONAL, IN OUT UINT8 *DataPort OPTIONAL, IN BOOLEAN Periodic OPTIONAL, IN UINTN ActivationInterval OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_MM_DEACTIVATE)(IN CONST EFI_MM_CONTROL_PROTOCOL *This, IN BOOLEAN Periodic OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_MM_CONTROL_PROTOCOL {
    EFI_MM_ACTIVATE                    Trigger;
    EFI_MM_DEACTIVATE                  Clear;
    EFI_MM_PERIOD                      MinimumTriggerPeriod;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_CONTROL_PROTOCOL
//------------------------------------------------------------------------------
