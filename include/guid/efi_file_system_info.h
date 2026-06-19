//------------------------------------------------------------------------------
// @file
// EFI File System Info
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FILE_SYSTEM_INFO
#define _H_EFI_FILE_SYSTEM_INFO
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_FILE_SYSTEM_INFO_ID             { 0x09576E93, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } } 

//------------------------------------------------------------------------------

typedef struct _EFI_FILE_SYSTEM_INFO {
    UINT64                                  Size;
    BOOLEAN                                 ReadOnly;
    UINT64                                  VolumeSize;
    UINT64                                  FreeSpace;
    UINT32                                  BlockSize;
    CHAR16                                  VolumeLabel;
} EFI_FILE_SYSTEM_INFO;

//------------------------------------------------------------------------------
#endif // _H_EFI_FILE_SYSTEM_INFO
//------------------------------------------------------------------------------
