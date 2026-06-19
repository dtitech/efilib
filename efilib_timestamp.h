//------------------------------------------------------------------------------
// @file
// EFILIB - Precise Timestamp functions
//
// Copyright (c) 2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_TIMESTAMP
#define _H_EFILIB_TIMESTAMP
//------------------------------------------------------------------------------
#include <efi.h>
//------------------------------------------------------------------------------

#define _D_TIMESTAMP_TIME    0x00 // Source GetTime
#if defined(MACHINE_X86)
#define _D_TIMESTAMP_TSC     0x01 // Source X86 CPU Timestamp Counter
#else
#define _D_TIMESTAMP_CNT     0x01 // Source AMR64 CPU Counter
#endif
#define _D_TIMESTAMP_TSP     0x02 // Source UEFI Timestamp Protocol

//------------------------------------------------------------------------------

typedef UINT64 (EFIAPI * _T_TIMESTAMP_Get)();

//------------------------------------------------------------------------------

// Get time from Init in us (microseconds)
extern _T_TIMESTAMP_Get      _F_TIMESTAMP_Get;

//------------------------------------------------------------------------------

// Initialize time
void EFIAPI _F_TIMESTAMP_Init();

// Get Timestamp source
UINTN EFIAPI _F_TIMESTAMP_Source();

//------------------------------------------------------------------------------
#endif // _H_EFILIB_TIMESTAMP
//------------------------------------------------------------------------------
