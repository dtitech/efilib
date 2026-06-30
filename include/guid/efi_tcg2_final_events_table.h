//------------------------------------------------------------------------------
// @file
// EFI TCG2 Final Events Table
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TCG2_FINAL_EVENTS_TABLE
#define _H_EFI_TCG2_FINAL_EVENTS_TABLE
//------------------------------------------------------------------------------
#include <standards/std_tcg.h>
//------------------------------------------------------------------------------

#define EFI_TCG2_FINAL_EVENTS_TABLE_GUID    { 0x1E2ED096, 0x30E2, 0x4254, { 0xBD, 0x89, 0x86, 0x3B, 0xBE, 0xF8, 0x23, 0x25 } }

#define EFI_TCG2_FINAL_EVENTS_TABLE_VERSION 1

//------------------------------------------------------------------------------

typedef struct _EFI_TCG2_FINAL_EVENTS_TABLE {
    UINT64                             Version;
    UINT64                             NumberOfEvents;
    TCG_PCR_EVENT2                     Event; // Array []
} EFI_TCG2_FINAL_EVENTS_TABLE;

//------------------------------------------------------------------------------
#endif // _H_EFI_TCG2_FINAL_EVENTS_TABLE
//------------------------------------------------------------------------------
