//------------------------------------------------------------------------------
// @file
// EFI Platform basic functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_BASIC
#define _H_EFI_PLATFORM_BASIC
//------------------------------------------------------------------------------
#include <efi_platform_defs.h>
//------------------------------------------------------------------------------
#ifndef __EFI
#include <string.h>
#endif
//------------------------------------------------------------------------------

extern void *memset(void *s, int c, size_t n);
extern void *memcpy(void *dest, const void *src, size_t n);
extern int memcmp(const void *s1, const void *s2, size_t n);
extern size_t strlen(const char *s);

//------------------------------------------------------------------------------
#endif // _H_EFI_PLATFORM_BASIC
//------------------------------------------------------------------------------
