//------------------------------------------------------------------------------
// @file
// EFI Management Mode Save State IO Info
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_MM_SAVE_STATE_IO_INFO
#define _H_EFI_MM_SAVE_STATE_IO_INFO
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

typedef enum _EFI_MM_SAVE_STATE_IO_WIDTH {
    EFI_MM_SAVE_STATE_IO_WIDTH_UINT8 = 0,
    EFI_MM_SAVE_STATE_IO_WIDTH_UINT16 = 1,
    EFI_MM_SAVE_STATE_IO_WIDTH_UINT32 = 2,
    EFI_MM_SAVE_STATE_IO_WIDTH_UINT64 = 3
} EFI_MM_SAVE_STATE_IO_WIDTH;

typedef enum _EFI_MM_SAVE_STATE_IO_TYPE {
    EFI_MM_SAVE_STATE_IO_TYPE_INPUT = 1,
    EFI_MM_SAVE_STATE_IO_TYPE_OUTPUT = 2,
    EFI_MM_SAVE_STATE_IO_TYPE_STRING = 4,
    EFI_MM_SAVE_STATE_IO_TYPE_REP_PREFIX = 8
} EFI_MM_SAVE_STATE_IO_TYPE;

typedef struct _EFI_MM_SAVE_STATE_IO_INFO {
    UINT64                        IoData;
    UINT16                        IoPort;
    EFI_MM_SAVE_STATE_IO_WIDTH    IoWidth;
    EFI_MM_SAVE_STATE_IO_TYPE     IoType;
} EFI_MM_SAVE_STATE_IO_INFO;

typedef struct _EFI_MM_SAVE_STATE_IO_INFO EFI_SMM_SAVE_STATE_IO_INFO;

//------------------------------------------------------------------------------
#endif // _H_EFI_MM_SAVE_STATE_IO_INFO
//------------------------------------------------------------------------------
