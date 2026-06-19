//------------------------------------------------------------------------------
// @file
// EFI File System Volume Label
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FILE_SYSTEM_VOLUME_LABEL
#define _H_EFI_FILE_SYSTEM_VOLUME_LABEL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_FILE_SYSTEM_VOLUME_LABEL_ID     { 0xDB47D7D3, 0xFE81, 0x11D3, { 0x9A, 0x35, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

//------------------------------------------------------------------------------

typedef struct _EFI_FILE_SYSTEM_VOLUME_LABEL {
    CHAR16                                  VolumeLabel[1];
} EFI_FILE_SYSTEM_VOLUME_LABEL;

//------------------------------------------------------------------------------
#endif // _H_EFI_FILE_SYSTEM_VOLUME_LABEL
//------------------------------------------------------------------------------
