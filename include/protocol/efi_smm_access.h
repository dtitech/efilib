//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Access Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_ACCESS_PROTOCOL
#define _H_EFI_SMM_ACCESS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <pi/pi_def.h>
//------------------------------------------------------------------------------

#define EFI_SMM_ACCESS_PROTOCOL_GUID        { 0x3792095A, 0xE309, 0x4C1E, { 0xAA, 0x01, 0x85, 0xF5, 0x65, 0x5A, 0x17, 0xF1 } }

//------------------------------------------------------------------------------

struct _EFI_SMM_ACCESS_PROTOCOL;
typedef struct _EFI_SMM_ACCESS_PROTOCOL EFI_SMM_ACCESS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMM_OPEN)(IN EFI_SMM_ACCESS_PROTOCOL *This, UINTN DescriptorIndex);
typedef EFI_STATUS (EFIAPI *EFI_SMM_CLOSE)(IN EFI_SMM_ACCESS_PROTOCOL *This, UINTN DescriptorIndex);
typedef EFI_STATUS (EFIAPI *EFI_SMM_LOCK)(IN EFI_SMM_ACCESS_PROTOCOL *This, UINTN DescriptorIndex);
typedef EFI_STATUS (EFIAPI *EFI_SMM_CAPABILITIES)(IN EFI_SMM_ACCESS_PROTOCOL *This, IN OUT UINTN *SmramMapSize, IN OUT EFI_SMRAM_DESCRIPTOR *SmramMap);

//------------------------------------------------------------------------------

struct _EFI_SMM_ACCESS_PROTOCOL {
    EFI_SMM_OPEN             Open;
    EFI_SMM_CLOSE            Close;
    EFI_SMM_LOCK             Lock;
    EFI_SMM_CAPABILITIES     GetCapabilities;
    BOOLEAN                  LockState;
    BOOLEAN                  OpenState;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_ACCESS_PROTOCOL
//------------------------------------------------------------------------------
