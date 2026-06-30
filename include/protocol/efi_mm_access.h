//------------------------------------------------------------------------------
// @file
// EFI Management Mode Access Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_ACCESS_PROTOCOL
#define _H_EFI_MM_ACCESS_PROTOCOL
//------------------------------------------------------------------------------
#include <pi/pi_def.h>
//------------------------------------------------------------------------------

#define EFI_MM_ACCESS_PROTOCOL_GUID    { 0xC2702B74, 0x800C, 0x4131, { 0x87, 0x46, 0x8F, 0xB5, 0xB8, 0x9C, 0xE4, 0xAC } }

// Hardware state
#define EFI_MMRAM_OPEN                 0x00000001
#define EFI_MMRAM_CLOSED               0x00000002
#define EFI_MMRAM_LOCKED               0x00000004

// Capability
#define EFI_CACHEABLE                  0x00000008

// Logical usage
#define EFI_ALLOCATED                  0x00000010

// Directive prior to usage
#define EFI_NEEDS_TESTING              0x00000020
#define EFI_NEEDS_ECC_INITIALIZATION   0x00000040

//------------------------------------------------------------------------------

struct _EFI_MM_ACCESS_PROTOCOL ;
typedef struct _EFI_MM_ACCESS_PROTOCOL EFI_MM_ACCESS_PROTOCOL;
typedef struct _EFI_MM_ACCESS_PROTOCOL EFI_SMM_ACCESS2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_OPEN)(IN EFI_MM_ACCESS_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_MM_CLOSE)(IN EFI_MM_ACCESS_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_MM_LOCK)(IN EFI_MM_ACCESS_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_MM_CAPABILITIES)(IN CONST EFI_MM_ACCESS_PROTOCOL *This, IN OUT UINTN *MmramMapSize, IN OUT EFI_MMRAM_DESCRIPTOR *MmramMap);

//------------------------------------------------------------------------------

typedef struct _EFI_MM_ACCESS_PROTOCOL {
    EFI_MM_OPEN                        Open;
    EFI_MM_CLOSE                       Close;
    EFI_MM_LOCK                        Lock;
    EFI_MM_CAPABILITIES                GetCapabilities;
    BOOLEAN                            LockState ;
    BOOLEAN                            OpenState ;
} EFI_MM_ACCESS_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_ACCESS_PROTOCOL
//------------------------------------------------------------------------------
