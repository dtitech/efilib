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

//------------------------------------------------------------------------------

// Get Volume Handle
EFI_STATUS EFIAPI _F_VOL_GetHandle(EFI_FIRMWARE_VOLUME2_PROTOCOL * Volume, EFI_HANDLE * Handle);

// Get Volume NameGuid
EFI_STATUS EFIAPI _F_VOL_GetName(EFI_FIRMWARE_VOLUME2_PROTOCOL * Volume, EFI_GUID * GUID);

// Search for volume by GUID
EFI_STATUS EFIAPI _F_VOL_FindVolume(const EFI_GUID * GUID, EFI_FIRMWARE_VOLUME2_PROTOCOL ** Volume);

// Search for volume containing file
EFI_STATUS EFIAPI _F_VOL_FindVolumeByFile(const EFI_GUID *NameGuid, EFI_FIRMWARE_VOLUME2_PROTOCOL ** Volume);

// Search for volumes containing file
// If *Volume it not NULL, it indicates that output buffer is caller allocated,
// in this case *Count indicates buffer capacity
// If *Volume is NULL, new buffer will be allocated and *Count will indicate buffer capacity
EFI_STATUS EFIAPI _F_VOL_FindVolumesByFile(const EFI_GUID *NameGuid, EFI_FIRMWARE_VOLUME2_PROTOCOL *** Volumes, UINTN *Count);

// Read section from file, search in all volumes
// Buffer and BufferSize parameters behave according to ReadSection
EFI_STATUS EFIAPI _F_VOL_ReadSection(const EFI_GUID *NameGuid, EFI_SECTION_TYPE SectionType, void **Buffer, UINTN *BufferSize);

// Read text from USER_INTERFACE section
// If found, *Text will be newly allocated buffer
static EFI_STATUS EFIAPI _F_VOL_ReadSection_UI(const EFI_GUID *NameGuid, CHAR16 **Text)
{
    UINTN i_BufferSize = 0;
    *Text = NULL;
    return _F_VOL_ReadSection(NameGuid, EFI_SECTION_USER_INTERFACE, (VOID **)Text, &i_BufferSize);
}

// Read data from first RAW section
// Buffer and BufferSize parameters behave according to ReadSection
static EFI_STATUS EFIAPI _F_VOL_ReadSection_RAW(const EFI_GUID *NameGuid, void **Buffer, UINTN *BufferSize)
{
    return _F_VOL_ReadSection(NameGuid, EFI_SECTION_RAW, Buffer, BufferSize);
}

//------------------------------------------------------------------------------
#endif // _H_EFI_VOLUME
//------------------------------------------------------------------------------
