//------------------------------------------------------------------------------
// @file
// EFI Management Mode Ready to Lock Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_READY_TO_LOCK_SMM_PROTOCOL
#define _H_EFI_MM_READY_TO_LOCK_SMM_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MM_READY_TO_LOCK_PROTOCOL_GUID { 0x47B7FA8C, 0xF4BD, 0x4AF6, { 0x82, 0x00, 0x33, 0x30, 0x86, 0xF0, 0xD2, 0xC8 } }

// For backward compatibility
#define EFI_SMM_READY_TO_LOCK_SMM_PROTOCOL EFI_MM_READY_TO_LOCK_PROTOCOL_GUID
#define EFI_SMM_READY_TO_LOCK_PROTOCOL_GUID EFI_MM_READY_TO_LOCK_PROTOCOL_GUID

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_READY_TO_LOCK_SMM_PROTOCOL
//------------------------------------------------------------------------------
