//------------------------------------------------------------------------------
// @file
// EFI Arch Supplement Protocols
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ARCH_PROTOCOLS
#define _H_EFI_ARCH_PROTOCOLS
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_MONOTONIC_COUNTER_ARCH_PROTOCOL_GUID { 0x1DA97072, 0xBDDC, 0x4B30, { 0x99, 0xF1, 0x72, 0xA0, 0xB5, 0x6F, 0xFF, 0x2A } }
#define EFI_REAL_TIME_CLOCK_ARCH_PROTOCOL_GUID   { 0x27CFAC87, 0x46CC, 0x11D4, { 0x9A, 0x38, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define EFI_RESET_ARCH_PROTOCOL_GUID             { 0x27CFAC88, 0x46CC, 0x11D4, { 0x9A, 0x38, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define EFI_VARIABLE_ARCH_PROTOCOL_GUID          { 0x1E5668E2, 0x8481, 0x11D4, { 0xBC, 0xF1, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 } }
#define EFI_VARIABLE_WRITE_ARCH_PROTOCOL_GUID    { 0x6441F818, 0x6362, 0x4E44, { 0xB5, 0x70, 0x7D, 0xBA, 0x31, 0xDD, 0x24, 0x53 } }
#define EFI_CAPSULE_ARCH_PROTOCOL_GUID           { 0x5053697E, 0x2CBC, 0x4819, { 0x90, 0xD9, 0x05, 0x80, 0xDE, 0xEE, 0x57, 0x54 } }

//------------------------------------------------------------------------------
#endif // _H_EFI_ARCH_PROTOCOLS
//------------------------------------------------------------------------------
