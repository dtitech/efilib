//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Control Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_CONTROL_PROTOCOL
#define _H_EFI_SMM_CONTROL_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMM_CONTROL_PROTOCOL_GUID       { 0x8D12E231, 0xC667, 0x4FD1, { 0x98, 0xF2, 0x24, 0x49, 0xA7, 0xE7, 0xB2, 0xE5 } }

//------------------------------------------------------------------------------

// The period is in increments of 10 ns
typedef UINTN EFI_SMM_PERIOD;

typedef struct _EFI_SMM_CONTROL_REGISTER {
    UINT8               SmiTriggerRegister;
    UINT8               SmiDataRegister;
} EFI_SMM_CONTROL_REGISTER;

struct _EFI_SMM_CONTROL_PROTOCOL;
typedef struct _EFI_SMM_CONTROL_PROTOCOL EFI_SMM_CONTROL_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMM_ACTIVATE)(IN EFI_SMM_CONTROL_PROTOCOL *This, IN OUT INT8 *ArgumentBuffer OPTIONAL, IN OUT UINTN *ArgumentBufferSize OPTIONAL, IN BOOLEAN Periodic OPTIONAL, IN UINTN ActivationInterval OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMM_DEACTIVATE)(IN EFI_SMM_CONTROL_PROTOCOL *This, IN BOOLEAN Periodic OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMM_GET_REGISTER_INFO)(IN EFI_SMM_CONTROL_PROTOCOL *This, IN OUT EFI_SMM_CONTROL_REGISTER *SmiRegister);

//------------------------------------------------------------------------------

struct _EFI_SMM_CONTROL_PROTOCOL {
    EFI_SMM_ACTIVATE              Trigger;
    EFI_SMM_DEACTIVATE            Clear;
    EFI_SMM_GET_REGISTER_INFO     GetRegisterInfo;
    UINTN                         MinimumTriggerPeriod;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_CONTROL_PROTOCOL
//------------------------------------------------------------------------------
