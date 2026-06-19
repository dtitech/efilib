//------------------------------------------------------------------------------
// @file
// EFILIB - Functions and definitions for Debuging
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_DEBUG
#define _H_EFILIB_DEBUG
//------------------------------------------------------------------------------
#include "efilib_global.h"
//------------------------------------------------------------------------------
#include <efilib_status.h>
//------------------------------------------------------------------------------

#ifndef _DEBUG
#define _M_DEBUG_Print(Text)
#define _M_DEBUG_PrintF(Format, ...)
#else
#define _M_DEBUG_Print(Text) _F_DEBUG_PrintF("[%s:%" PRIuN "] " Text NEWLINE, __FILE__, __LINE__)
#define _M_DEBUG_PrintF(Format, ...) _F_DEBUG_PrintF("[%s:%" PRIuN "] " Format NEWLINE, __FILE__, __LINE__, __VA_ARGS__)

EFI_STATUS EFIAPI _F_DEBUG_Init(UINTN Capacity);

EFI_STATUS EFIAPI _F_DEBUG_Print(const CHAR8 *Text);
EFI_STATUS EFIAPI _F_DEBUG_PrintFV(const CHAR8 *Format, VA_LIST VA);
EFI_STATUS EFIAPI _F_DEBUG_PrintF(const CHAR8 *Format, ...);
#endif

//------------------------------------------------------------------------------
#endif // _H_EFILIB_DEBUG
//------------------------------------------------------------------------------
