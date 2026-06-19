//------------------------------------------------------------------------------
// @file
// EFILIB - Volume functions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_VOLUME
#define _H_EFI_VOLUME
//------------------------------------------------------------------------------
#include <efi.h>
#include <protocol/efi_firmware_volume2.h>
//------------------------------------------------------------------------------

extern const EFI_GUID gEFI_FIRMWARE_VOLUME2_PROTOCOL_GUID;

// Search for volume containing file
EFI_STATUS EFIAPI _F_EFI_Volumes_FindVolumeByFile(const EFI_GUID *NameGuid, EFI_FIRMWARE_VOLUME2_PROTOCOL ** Volume);

// Read section from file, search in all volumes
EFI_STATUS EFIAPI _F_EFI_Volumes_ReadSection(const EFI_GUID *NameGuid, EFI_SECTION_TYPE SectionType, void **Buffer, UINTN *BufferSize);

// Read text from USER_INTERFACE section
static EFI_STATUS EFIAPI _F_EFI_Volumes_ReadSection_UI(const EFI_GUID *NameGuid, CHAR16 **Text)
{
    UINTN i_BufferSize = 0;
    return _F_EFI_Volumes_ReadSection(NameGuid, EFI_SECTION_USER_INTERFACE, (VOID **)Text, &i_BufferSize);
}

// Read data from first RAW section
static EFI_STATUS EFIAPI _F_EFI_Volumes_ReadSection_RAW(const EFI_GUID *NameGuid, void **Buffer, UINTN *BufferSize)
{
    return _F_EFI_Volumes_ReadSection(NameGuid, EFI_SECTION_RAW, Buffer, BufferSize);
}

//------------------------------------------------------------------------------
#endif // _H_EFI_VOLUME
//------------------------------------------------------------------------------
