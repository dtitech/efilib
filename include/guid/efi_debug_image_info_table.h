//------------------------------------------------------------------------------
// @file
// EFI Debug Image Info GUID
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEBUG_IMAGE_INFO
#define _H_EFI_DEBUG_IMAGE_INFO
//------------------------------------------------------------------------------
#include <protocol/efi_loaded_image.h>
//------------------------------------------------------------------------------

#define EFI_DEBUG_IMAGE_INFO_TABLE_GUID     { 0x49152E77, 0x1ADA, 0x4764, { 0xB7, 0xA2, 0x7A, 0xFE, 0xFE, 0xD9, 0x5E, 0x8B } }

// UpdateStatus bits
#define EFI_DEBUG_IMAGE_INFO_UPDATE_IN_PROGRESS  0x01
#define EFI_DEBUG_IMAGE_INFO_TABLE_MODIFIED      0x02

#define EFI_DEBUG_IMAGE_INFO_TYPE_NORMAL         0x01

//------------------------------------------------------------------------------

typedef struct _EFI_DEBUG_IMAGE_INFO_NORMAL {
    UINT32                        ImageInfoType;
    EFI_LOADED_IMAGE_PROTOCOL    *LoadedImageProtocolInstance;
    EFI_HANDLE                    ImageHandle;
} EFI_DEBUG_IMAGE_INFO_NORMAL;

typedef union _EFI_DEBUG_IMAGE_INFO {
    UINT32                       *ImageInfoType;
    EFI_DEBUG_IMAGE_INFO_NORMAL  *NormalImage;
} EFI_DEBUG_IMAGE_INFO;

typedef struct _EFI_DEBUG_IMAGE_INFO_TABLE_HEADER {
    volatile UINT32               UpdateStatus;
    UINT32                        TableSize;
    EFI_DEBUG_IMAGE_INFO         *EfiDebugImageInfoTable;
} EFI_DEBUG_IMAGE_INFO_TABLE_HEADER;

//------------------------------------------------------------------------------
#endif // _H_EFI_DEBUG_IMAGE_INFO
//------------------------------------------------------------------------------
