//------------------------------------------------------------------------------
// @file
// AMI Screen Management Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_AMI_SCREEN_MANAGEMENT_PROTOCOL
#define _H_AMI_SCREEN_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// D6EB696B-7EC3-4D1B-AA28-6775744C9EB5
#define AMI_SCREEN_MANAGEMENT_PROTOCOL_GUID { 0xD6EB696B, 0x7EC3, 0x4D1B, { 0xAA, 0x28, 0x67, 0x75, 0x74, 0x4C, 0x9E, 0xB5 } }

//------------------------------------------------------------------------------

struct _AMI_SCREEN_MANAGEMENT_PROTOCOL;
typedef struct _AMI_SCREEN_MANAGEMENT_PROTOCOL AMI_SCREEN_MANAGEMENT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *AMI_SCREEN_MANAGEMENT_SaveScreen)(VOID);
typedef EFI_STATUS (EFIAPI *AMI_SCREEN_MANAGEMENT_RestoreScreen)(VOID);
typedef EFI_STATUS (EFIAPI *AMI_SCREEN_MANAGEMENT_ResetScreen)(UINT8 ConsoleAttributes);

//------------------------------------------------------------------------------
 
struct _AMI_SCREEN_MANAGEMENT_PROTOCOL {
    AMI_SCREEN_MANAGEMENT_SaveScreen        SaveScreen;
    AMI_SCREEN_MANAGEMENT_RestoreScreen     RestoreScreen;
    AMI_SCREEN_MANAGEMENT_ResetScreen       ResetScreen;
};
 
//------------------------------------------------------------------------------
#endif // _H_AMI_SCREEN_MANAGEMENT_PROTOCOL
//------------------------------------------------------------------------------
