//------------------------------------------------------------------------------
// @file
// EFI Firmware Volume Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_VOLUME_PROTOCOL
#define _H_EFI_FIRMWARE_VOLUME_PROTOCOL
//------------------------------------------------------------------------------
#include <defs/efi_firmware_file_system.h>
//------------------------------------------------------------------------------

#define EFI_FIRMWARE_VOLUME_PROTOCOL_GUID   { 0x389F751F, 0x1838, 0x4388, { 0x83, 0x90, 0xCD, 0x81, 0x54, 0xBD, 0x27, 0xF8 } }

// FV2 Attributes bit definitions
#define EFI_FV_READ_DISABLE_CAP             0x00000001
#define EFI_FV_READ_ENABLE_CAP              0x00000002
#define EFI_FV_READ_STATUS                  0x00000004

#define EFI_FV_WRITE_DISABLE_CAP            0x00000008
#define EFI_FV_WRITE_ENABLE_CAP             0x00000010
#define EFI_FV_WRITE_STATUS                 0x00000020

#define EFI_FV_LOCK_CAP                     0x00000040
#define EFI_FV_LOCK_STATUS                  0x00000080
#define EFI_FV_WRITE_POLICY_RELIABLE        0x00000100

#define EFI_FV_ALIGNMENT_CAP                0x00008000
#define EFI_FV_ALIGNMENT_2                  0x00010000
#define EFI_FV_ALIGNMENT_4                  0x00020000
#define EFI_FV_ALIGNMENT_8                  0x00040000
#define EFI_FV_ALIGNMENT_16                 0x00080000
#define EFI_FV_ALIGNMENT_32                 0x00100000
#define EFI_FV_ALIGNMENT_64                 0x00200000
#define EFI_FV_ALIGNMENT_128                0x00400000
#define EFI_FV_ALIGNMENT_256                0x00800000
#define EFI_FV_ALIGNMENT_512                0x01000000
#define EFI_FV_ALIGNMENT_1K                 0x02000000
#define EFI_FV_ALIGNMENT_2K                 0x04000000
#define EFI_FV_ALIGNMENT_4K                 0x08000000
#define EFI_FV_ALIGNMENT_8K                 0x10000000
#define EFI_FV_ALIGNMENT_16K                0x20000000
#define EFI_FV_ALIGNMENT_32K                0x40000000
#define EFI_FV_ALIGNMENT_64K                0x80000000

#define EFI_FV_FILE_ATTRIB_ALIGNMENT        0x0000001F

#define EFI_FV_UNRELIABLE_WRITE             0x00000000
#define EFI_FV_RELIABLE_WRITE               0x00000001

//------------------------------------------------------------------------------

typedef UINT64 EFI_FV_ATTRIBUTES;
typedef UINT32 EFI_FV_FILE_ATTRIBUTES;
typedef UINT32 EFI_FV_WRITE_POLICY;

typedef struct _EFI_FV_WRITE_FILE_DATA {
    EFI_GUID                               *NameGuid;
    EFI_FV_FILETYPE                         Type;
    EFI_FV_FILE_ATTRIBUTES                  FileAttributes;
    VOID                                   *Buffer;
    UINT32                                  BufferSize;
} EFI_FV_WRITE_FILE_DATA;

struct _EFI_FIRMWARE_VOLUME_PROTOCOL;
typedef struct _EFI_FIRMWARE_VOLUME_PROTOCOL EFI_FIRMWARE_VOLUME_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI * EFI_FV_GET_ATTRIBUTES)(IN EFI_FIRMWARE_VOLUME_PROTOCOL *This, OUT EFI_FV_ATTRIBUTES *FvAttributes);
typedef EFI_STATUS (EFIAPI * EFI_FV_SET_ATTRIBUTES)(IN EFI_FIRMWARE_VOLUME_PROTOCOL *This, IN OUT EFI_FV_ATTRIBUTES *FvAttributes);
typedef EFI_STATUS (EFIAPI * EFI_FV_READ_FILE)(IN EFI_FIRMWARE_VOLUME_PROTOCOL *This, IN EFI_GUID *NameGuid, IN OUT VOID **Buffer, IN OUT UINTN *BufferSize, OUT EFI_FV_FILETYPE *FoundType, OUT EFI_FV_FILE_ATTRIBUTES *FileAttributes, OUT UINT32 *AuthenticationStatus);
typedef EFI_STATUS (EFIAPI * EFI_FV_READ_SECTION)(IN EFI_FIRMWARE_VOLUME_PROTOCOL *This, IN EFI_GUID *NameGuid, IN EFI_SECTION_TYPE SectionType, IN UINTN SectionInstance, IN OUT VOID **Buffer, IN OUT UINTN *BufferSize, OUT UINT32 *AuthenticationStatus);
typedef EFI_STATUS (EFIAPI * EFI_FV_WRITE_FILE)(IN EFI_FIRMWARE_VOLUME_PROTOCOL *This, IN UINT32 NumberOfFiles, IN EFI_FV_WRITE_POLICY WritePolicy, IN EFI_FV_WRITE_FILE_DATA *FileData);
typedef EFI_STATUS (EFIAPI * EFI_FV_GET_NEXT_FILE)(IN EFI_FIRMWARE_VOLUME_PROTOCOL *This, IN OUT VOID *Key, IN OUT EFI_FV_FILETYPE *FileType, OUT EFI_GUID *NameGuid, OUT EFI_FV_FILE_ATTRIBUTES *Attributes, OUT UINTN *Size);

//------------------------------------------------------------------------------

struct _EFI_FIRMWARE_VOLUME_PROTOCOL {
    EFI_FV_GET_ATTRIBUTES    GetVolumeAttributes;
    EFI_FV_SET_ATTRIBUTES    SetVolumeAttributes;
    EFI_FV_READ_FILE         ReadFile;
    EFI_FV_READ_SECTION      ReadSection;
    EFI_FV_WRITE_FILE        WriteFile;
    EFI_FV_GET_NEXT_FILE     GetNextFile;
    UINT32                   KeySize;
    EFI_HANDLE               ParentHandle;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_VOLUME_PROTOCOL
//------------------------------------------------------------------------------
