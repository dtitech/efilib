//------------------------------------------------------------------------------
// @file
// EFILIB - Stack protector
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_STACKP
#define _H_EFILIB_STACKP
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------

#if defined(__SSP__)
extern VOID                            * __stack_chk_guard;
extern void EFIAPI __stack_chk_fail(void);
#endif

//------------------------------------------------------------------------------
#endif // _H_EFILIB_STACKP
//------------------------------------------------------------------------------
