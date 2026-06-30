//------------------------------------------------------------------------------
// @file
// EFI Firmware Volume2 Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_VOLUME2_PROTOCOL
#define _H_EFI_FIRMWARE_VOLUME2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_firmware_volume.h>
//------------------------------------------------------------------------------

#define EFI_FIRMWARE_VOLUME2_PROTOCOL_GUID  { 0x220E73B6, 0x6BDB, 0x4413, { 0x84, 0x05, 0xB9, 0x74, 0xB1, 0x08, 0x61, 0x9A } }

// FV2 Attributes bit definitions
#define EFI_FV2_READ_DISABLE_CAP            0x00000001
#define EFI_FV2_READ_ENABLE_CAP             0x00000002
#define EFI_FV2_READ_STATUS                 0x00000004

#define EFI_FV2_WRITE_DISABLE_CAP           0x00000008
#define EFI_FV2_WRITE_ENABLE_CAP            0x00000010
#define EFI_FV2_WRITE_STATUS                0x00000020

#define EFI_FV2_LOCK_CAP                    0x00000040
#define EFI_FV2_LOCK_STATUS                 0x00000080
#define EFI_FV2_WRITE_POLICY_RELIABLE       0x00000100

#define EFI_FV2_READ_LOCK_CAP               0x00001000
#define EFI_FV2_READ_LOCK_STATUS            0x00002000
#define EFI_FV2_WRITE_LOCK_CAP              0x00004000
#define EFI_FV2_WRITE_LOCK_STATUS           0x00008000
#define EFI_FV2_ALIGNMENT                   0x001F0000

#define EFI_FV2_ALIGNMENT_1                 0x00000000
#define EFI_FV2_ALIGNMENT_2                 0x00010000
#define EFI_FV2_ALIGNMENT_4                 0x00020000
#define EFI_FV2_ALIGNMENT_8                 0x00030000
#define EFI_FV2_ALIGNMENT_16                0x00040000
#define EFI_FV2_ALIGNMENT_32                0x00050000
#define EFI_FV2_ALIGNMENT_64                0x00060000
#define EFI_FV2_ALIGNMENT_128               0x00070000
#define EFI_FV2_ALIGNMENT_256               0x00080000
#define EFI_FV2_ALIGNMENT_512               0x00090000
#define EFI_FV2_ALIGNMENT_1K                0x000A0000
#define EFI_FV2_ALIGNMENT_2K                0x000B0000
#define EFI_FV2_ALIGNMENT_4K                0x000C0000
#define EFI_FV2_ALIGNMENT_8K                0x000D0000
#define EFI_FV2_ALIGNMENT_16K               0x000E0000
#define EFI_FV2_ALIGNMENT_32K               0x000F0000
#define EFI_FV2_ALIGNMENT_64K               0x00100000
#define EFI_FV2_ALIGNMENT_128K              0x00110000
#define EFI_FV2_ALIGNMENT_256K              0x00120000
#define EFI_FV2_ALIGNMENT_512K              0x00130000
#define EFI_FV2_ALIGNMENT_1M                0x00140000
#define EFI_FV2_ALIGNMENT_2M                0x00150000
#define EFI_FV2_ALIGNMENT_4M                0x00160000
#define EFI_FV2_ALIGNMENT_8M                0x00170000
#define EFI_FV2_ALIGNMENT_16M               0x00180000
#define EFI_FV2_ALIGNMENT_32M               0x00190000
#define EFI_FV2_ALIGNMENT_64M               0x001A0000
#define EFI_FV2_ALIGNMENT_128M              0x001B0000
#define EFI_FV2_ALIGNMENT_256M              0x001C0000
#define EFI_FV2_ALIGNMENT_512M              0x001D0000
#define EFI_FV2_ALIGNMENT_1G                0x001E0000
#define EFI_FV2_ALIGNMENT_2G                0x001F0000

#define EFI_FV_FILE_ATTRIB_FIXED            0x00000100
#define EFI_FV_FILE_ATTRIB_MEMORY_MAPPED    0x00000200

//------------------------------------------------------------------------------

struct _EFI_FIRMWARE_VOLUME2_PROTOCOL;
typedef struct _EFI_FIRMWARE_VOLUME2_PROTOCOL EFI_FIRMWARE_VOLUME2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_FV2_GET_ATTRIBUTES)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, OUT EFI_FV_ATTRIBUTES *FvAttributes);
typedef EFI_STATUS (EFIAPI *EFI_FV2_SET_ATTRIBUTES)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN OUT EFI_FV_ATTRIBUTES *FvAttributes);
typedef EFI_STATUS (EFIAPI *EFI_FV2_READ_FILE)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN CONST EFI_GUID *NameGuid, IN OUT VOID **Buffer, IN OUT UINTN *BufferSize, OUT EFI_FV_FILETYPE *FoundType, OUT EFI_FV_FILE_ATTRIBUTES *FileAttributes, OUT UINT32 *AuthenticationStatus);
typedef EFI_STATUS (EFIAPI *EFI_FV2_READ_SECTION)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN CONST EFI_GUID *NameGuid, IN EFI_SECTION_TYPE SectionType, IN UINTN SectionInstance, IN OUT VOID **Buffer, IN OUT UINTN *BufferSize, OUT UINT32 *AuthenticationStatus);
typedef EFI_STATUS (EFIAPI *EFI_FV2_WRITE_FILE)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN UINT32 NumberOfFiles, IN EFI_FV_WRITE_POLICY WritePolicy, IN EFI_FV_WRITE_FILE_DATA *FileData);
typedef EFI_STATUS (EFIAPI *EFI_FV2_GET_NEXT_FILE)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN OUT VOID *Key, IN OUT EFI_FV_FILETYPE *FileType, OUT EFI_GUID *NameGuid, OUT EFI_FV_FILE_ATTRIBUTES *Attributes, OUT UINTN *Size);
typedef EFI_STATUS (EFIAPI *EFI_FV2_GET_INFO)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN CONST EFI_GUID *InformationType, IN OUT UINTN *BufferSize, OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_FV2_SET_INFO)(IN CONST EFI_FIRMWARE_VOLUME2_PROTOCOL *This, IN CONST EFI_GUID *InformationType, IN UINTN BufferSize, IN CONST VOID *Buffer);

//------------------------------------------------------------------------------

struct _EFI_FIRMWARE_VOLUME2_PROTOCOL {
    EFI_FV2_GET_ATTRIBUTES                  GetVolumeAttributes;
    EFI_FV2_SET_ATTRIBUTES                  SetVolumeAttributes;
    EFI_FV2_READ_FILE                       ReadFile;
    EFI_FV2_READ_SECTION                    ReadSection;
    EFI_FV2_WRITE_FILE                      WriteFile;
    EFI_FV2_GET_NEXT_FILE                   GetNextFile;
    UINT32                                  KeySize;
    EFI_HANDLE                              ParentHandle;
    EFI_FV2_GET_INFO                        GetInfo;
    EFI_FV2_SET_INFO                        SetInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_VOLUME2_PROTOCOL
//------------------------------------------------------------------------------
