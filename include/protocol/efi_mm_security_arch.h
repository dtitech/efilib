//------------------------------------------------------------------------------
// @file
// EFI Management Mode Security Architecture Protocol
// ADDED: PI 1.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_SECURITY_ARCH_PROTOCOL
#define _H_EFI_MM_SECURITY_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_security_arch.h>
//------------------------------------------------------------------------------

#define EFI_MM_SECURITY_ARCH_PROTOCOL_GUID  { 0xb48e70a3, 0x476f, 0x486d, { 0xb9, 0xc0, 0xc2, 0xd0, 0xf8, 0xb9, 0x44, 0xd9 } }

//------------------------------------------------------------------------------

typedef EFI_SECURITY_ARCH_PROTOCOL EFI_MM_SECURITY_ARCH_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_SECURITY_ARCH_PROTOCOL
//------------------------------------------------------------------------------
