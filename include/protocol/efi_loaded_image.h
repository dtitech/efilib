//------------------------------------------------------------------------------
// @file
// EFI Loaded Image Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LOADED_IMAGE_PROTOCOL
#define _H_EFI_LOADED_IMAGE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_system_table.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_LOADED_IMAGE_PROTOCOL_GUID      { 0x5B1B31A1, 0x9562, 0x11D2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }

#define EFI_LOADED_IMAGE_PROTOCOL_REVISION  0x1000

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IMAGE_UNLOAD)(IN EFI_HANDLE ImageHandle);

//------------------------------------------------------------------------------

typedef struct _EFI_LOADED_IMAGE_PROTOCOL {
    UINT32                                  Revision;
    EFI_HANDLE                              ParentHandle;
    EFI_SYSTEM_TABLE                       *SystemTable;
    // Source location of the image
    EFI_HANDLE                              DeviceHandle;
    EFI_DEVICE_PATH_PROTOCOL               *FilePath;
    VOID                                   *Reserved;
    // Image's load options
    UINT32                                  LoadOptionsSize;
    VOID                                   *LoadOptions;
    // Location where image was loaded
    VOID                                   *ImageBase;
    UINT64                                  ImageSize;
    EFI_MEMORY_TYPE                         ImageCodeType;
    EFI_MEMORY_TYPE                         ImageDataType;
    EFI_IMAGE_UNLOAD                        UnLoad;
} EFI_LOADED_IMAGE_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_LOADED_IMAGE
//------------------------------------------------------------------------------
