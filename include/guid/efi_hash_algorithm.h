//------------------------------------------------------------------------------
// @file
// ACPI Hash Algorithms GUIDs
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HASH_ALGORITHM
#define _H_EFI_HASH_ALGORITHM
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_HASH_ALGORITHM_MD5_GUID              { 0x0AF7C79C, 0x65B5, 0x4319, { 0xB0, 0xAE, 0x44, 0xEC, 0x48, 0x4E, 0x4A, 0xD7 } }
#define EFI_HASH_ALGORITHM_SHA1_GUID             { 0x2AE9D80F, 0x3FB2, 0x4095, { 0xB7, 0xB1, 0xE9, 0x31, 0x57, 0xB9, 0x46, 0xB6 } }
#define EFI_HASH_ALGORITHM_SHA224_GUID           { 0x8DF01A06, 0x9BD5, 0x4BF7, { 0xB0, 0x21, 0xDB, 0x4F, 0xD9, 0xCC, 0xF4, 0x5B } }
#define EFI_HASH_ALGORITHM_SHA256_GUID           { 0x51AA59DE, 0xFDF2, 0x4EA3, { 0xBC, 0x63, 0x87, 0x5F, 0xB7, 0x84, 0x2E, 0xE9 } }
#define EFI_HASH_ALGORITHM_SHA384_GUID           { 0xEFA96432, 0xDE33, 0x4DD2, { 0xAE, 0xE6, 0x32, 0x8C, 0x33, 0xDF, 0x77, 0x7A } }
#define EFI_HASH_ALGORITHM_SHA512_GUID           { 0xCAA4381E, 0x750C, 0x4770, { 0xB8, 0x70, 0x7A, 0x23, 0xB4, 0xE4, 0x21, 0x30 } }

#define EFI_HASH_ALGORITHM_SHA1_NOPAD_GUID       { 0x24C5DC2F, 0x53E2, 0x40CA, { 0x9E, 0xD6, 0xA5, 0xD9, 0xA4, 0x9F, 0x46, 0x3B } }
#define EFI_HASH_ALGORITHM_SHA256_NOPAD_GUID     { 0x8628752A, 0x6CB7, 0x4814, { 0x96, 0xFC, 0x24, 0xA8, 0x15, 0xAC, 0x22, 0x26 } }

//------------------------------------------------------------------------------
#endif // _H_EFI_HASH_ALGORITHM
//------------------------------------------------------------------------------
