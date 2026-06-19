//------------------------------------------------------------------------------
// @file
// EFI File Info
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FILE_INFO
#define _H_EFI_FILE_INFO
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_FILE_INFO_ID                    { 0x09576E92, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }

//------------------------------------------------------------------------------

typedef struct _EFI_FILE_INFO {
    UINT64                                  Size;
    UINT64                                  FileSize;
    UINT64                                  PhysicalSize;
    EFI_TIME                                CreateTime;
    EFI_TIME                                LastAccessTime;
    EFI_TIME                                ModificationTime;
    UINT64                                  Attribute;
    CHAR16                                  FileName[];
} EFI_FILE_INFO;

//------------------------------------------------------------------------------
#endif // _H_EFI_FILE_INFO
//------------------------------------------------------------------------------
