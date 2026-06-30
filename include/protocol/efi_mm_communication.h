//------------------------------------------------------------------------------
// @file
// EFI Management Mode Communication Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_COMMUNICATION_PROTOCOL
#define _H_EFI_MM_COMMUNICATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MM_COMMUNICATION_PROTOCOL_GUID  { 0xC68ED8E2, 0x9DC6, 0x4CBD, { 0x9D, 0x94, 0xDB, 0x65, 0xAC, 0xC5, 0xC3, 0x32 } }
#define EFI_MM_COMMUNICATION2_PROTOCOL_GUID { 0x378DAEDC, 0xF06B, 0x4446, { 0x83, 0x14, 0x40, 0xAB, 0x93, 0x3C, 0x87, 0xA3 } }
#define EFI_MM_COMMUNICATION3_PROTOCOL_GUID { 0xF7234A14, 0x0DF2, 0x46C0, { 0xAD, 0x28, 0x90, 0xE6, 0xB8, 0x83, 0xA7, 0x2F } }

//------------------------------------------------------------------------------

struct _EFI_MM_COMMUNICATION_PROTOCOL;
struct _EFI_MM_COMMUNICATION2_PROTOCOL;
struct _EFI_MM_COMMUNICATION3_PROTOCOL;
typedef struct _EFI_MM_COMMUNICATION_PROTOCOL EFI_MM_COMMUNICATION_PROTOCOL;
typedef struct _EFI_MM_COMMUNICATION_PROTOCOL EFI_SMM_COMMUNICATION_PROTOCOL;
typedef struct _EFI_MM_COMMUNICATION2_PROTOCOL EFI_MM_COMMUNICATION2_PROTOCOL;
typedef struct _EFI_MM_COMMUNICATION3_PROTOCOL EFI_MM_COMMUNICATION3_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_MM_COMMUNICATE)(IN CONST EFI_MM_COMMUNICATION_PROTOCOL *This, IN OUT VOID *CommBuffer, IN OUT UINTN *CommSize OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_MM_COMMUNICATE2)(IN CONST EFI_MM_COMMUNICATION2_PROTOCOL *This,IN OUT VOID *CommBufferPhysical, IN OUT VOID *CommBufferVirtual, IN OUT UINTN *CommSize OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_MM_COMMUNICATE3)(IN CONST EFI_MM_COMMUNICATION3_PROTOCOL *This, IN OUT VOID *CommBufferPhysical, IN OUT VOID *CommBufferVirtual);

//------------------------------------------------------------------------------

struct _EFI_MM_COMMUNICATION_PROTOCOL {
    EFI_MM_COMMUNICATE       Communicate;
};

struct _EFI_MM_COMMUNICATION2_PROTOCOL {
    EFI_MM_COMMUNICATE2      Communicate;
};

struct _EFI_MM_COMMUNICATION3_PROTOCOL {
    EFI_MM_COMMUNICATE3      Communicate;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_COMMUNICATION_PROTOCOL
//------------------------------------------------------------------------------
