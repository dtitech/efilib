//------------------------------------------------------------------------------
// @file
// EFI Firmware File System
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FIRMWARE_FILE_SYSTEM
#define _H_EFI_FIRMWARE_FILE_SYSTEM
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// {8C8CE578-8A3D-4f1c-9935-896185C32DD3}
#define EFI_FIRMWARE_FILE_SYSTEM2_GUID      { 0x8C8CE578, 0x8A3D, 0x4F1C, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xC3, 0x2D, 0xD3 } }

// {5473C07A-3DCB-4dca-BD6F-1E9689E7349A}
#define EFI_FIRMWARE_FILE_SYSTEM3_GUID      { 0x5473C07A, 0x3DCB, 0x4DCA, { 0xBD, 0x6F, 0x1E, 0x96, 0x89, 0xE7, 0x34, 0x9A } }

// {1BA0062E-C779-4582-8566-336AE8F78F09}
#define EFI_FFS_VOLUME_TOP_FILE_GUID        { 0x1BA0062E, 0xC779, 0x4582, { 0x85, 0x66, 0x33, 0x6A, 0xE8, 0xF7, 0x8F, 0x09 } }

#define EFI_FIRMWARE_CONTENTS_SIGNED_GUID   { 0x0F9D89E8, 0x9259, 0x4F76, { 0xA5, 0xAF, 0x0C, 0x89, 0xE3, 0x40, 0x23, 0xDF } }

// FFS File Type
#define EFI_FILETYPE_RAW                          0x01
#define EFI_FILETYPE_FREEFORM                     0x02
#define EFI_FILETYPE_SECURITY_CORE                0x03
#define EFI_FILETYPE_PEI_CORE                     0x04
#define EFI_FILETYPE_DXE_CORE                     0x05
#define EFI_FILETYPE_PEIM                         0x06
#define EFI_FILETYPE_DRIVER                       0x07
#define EFI_FILETYPE_COMBINED_PEIM_DRIVER         0x08
#define EFI_FILETYPE_APPLICATION                  0x09
#define EFI_FILETYPE_MM                           0x0A
#define EFI_FILETYPE_FIRMWARE_VOLUME_IMAGE        0x0B
#define EFI_FILETYPE_COMBINED_MM_DXE              0x0C
#define EFI_FILETYPE_MM_CORE                      0x0D
#define EFI_FILETYPE_MM_STANDALONE                0x0E
#define EFI_FILETYPE_MM_CORE_STANDALONE           0x0F
#define EFI_FILETYPE_OEM_MIN                      0xC0
#define EFI_FILETYPE_OEM_MAX                      0xDF
#define EFI_FILETYPE_DEBUG_MIN                    0xE0
#define EFI_FILETYPE_DEBUG_MAX                    0xEF
#define EFI_FILETYPE_PAD                          0xF0
#define EFI_FILETYPE_FFS_MAX                      0xFF

// FFS File Attributes
#define FFS_ATTRIB_LARGE_FILE                     0x01
#define FFS_ATTRIB_FIXED                          0x04
#define FFS_ATTRIB_DATA_ALIGNMENT                 0x38
#define FFS_ATTRIB_CHECKSUM                       0x40

// FFS File State Bits
#define EFI_FILE_HEADER_CONSTRUCTION              0x01
#define EFI_FILE_HEADER_VALID                     0x02
#define EFI_FILE_DATA_VALID                       0x04
#define EFI_FILE_MARKED_FOR_UPDATE                0x08
#define EFI_FILE_DELETED                          0x10
#define EFI_FILE_HEADER_INVALID                   0x20

// FFS Section Types
#define EFI_SECTION_ALL                           0x00
#define EFI_SECTION_COMPRESSION                   0x01
#define EFI_SECTION_GUID_DEFINED                  0x02
#define EFI_SECTION_DISPOSABLE                    0x03
#define EFI_SECTION_PE32                          0x10
#define EFI_SECTION_PIC                           0x11
#define EFI_SECTION_TE                            0x12
#define EFI_SECTION_DXE_DEPEX                     0x13
#define EFI_SECTION_VERSION                       0x14
#define EFI_SECTION_USER_INTERFACE                0x15
#define EFI_SECTION_COMPATIBILITY16               0x16
#define EFI_SECTION_FIRMWARE_VOLUME_IMAGE         0x17
#define EFI_SECTION_FREEFORM_SUBTYPE_GUID         0x18
#define EFI_SECTION_RAW                           0x19
#define EFI_SECTION_PEI_DEPEX                     0x1B
#define EFI_SECTION_MM_DEPEX                      0x1C

// FFS Section CompressionType
#define EFI_NOT_COMPRESSED                        0x00
#define EFI_STANDARD_COMPRESSION                  0x01

// FFS GuidedSectionHeader.Attributes
#define EFI_GUIDED_SECTION_PROCESSING_REQUIRED    0x01
#define EFI_GUIDED_SECTION_AUTH_STATUS_VALID      0x02

//------------------------------------------------------------------------------

typedef UINT8  EFI_FV_FILETYPE;
typedef UINT8  EFI_FFS_FILE_ATTRIBUTES;
typedef UINT8  EFI_FFS_FILE_STATE;
typedef UINT8  EFI_SECTION_TYPE;

typedef union _EFI_FFS_INTEGRITY_CHECK {
    struct {
        UINT8                     Header;
        UINT8                     File;
    }                             Checksum;
    UINT16                        Checksum16;
} EFI_FFS_INTEGRITY_CHECK;

typedef struct _EFI_COMMON_SECTION_HEADER {
    UINT8                         Size[3];
    EFI_SECTION_TYPE              Type;
} EFI_COMMON_SECTION_HEADER;

typedef struct _EFI_COMMON_SECTION_HEADER2 {
    UINT8                         Size[3];
    EFI_SECTION_TYPE              Type;
    UINT32                        ExtendedSize;
} EFI_COMMON_SECTION_HEADER2;

typedef EFI_COMMON_SECTION_HEADER  EFI_COMPATIBILITY16_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_COMPATIBILITY16_SECTION2;

typedef struct _EFI_COMPRESSION_SECTION {
    EFI_COMMON_SECTION_HEADER     CommonHeader;
    UINT32                        UncompressedLength;
    UINT8                         CompressionType;
} EFI_COMPRESSION_SECTION;

typedef struct _EFI_COMPRESSION_SECTION2 {
    EFI_COMMON_SECTION_HEADER2    CommonHeader;
    UINT32                        UncompressedLength;
    UINT8                         CompressionType;
} EFI_COMPRESSION_SECTION2;

typedef EFI_COMMON_SECTION_HEADER  EFI_DISPOSABLE_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_DISPOSABLE_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_DXE_DEPEX_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_DXE_DEPEX_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_FIRMWARE_VOLUME_IMAGE_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_FIRMWARE_VOLUME_IMAGE_SECTION2;

typedef struct _EFI_FREEFORM_SUBTYPE_GUID_SECTION {
    EFI_COMMON_SECTION_HEADER     CommonHeader;
    EFI_GUID                      SubTypeGuid;
} EFI_FREEFORM_SUBTYPE_GUID_SECTION;

typedef struct _EFI_FREEFORM_SUBTYPE_GUID_SECTION2 {
    EFI_COMMON_SECTION_HEADER2    CommonHeader;
    EFI_GUID                      SubTypeGuid;
} EFI_FREEFORM_SUBTYPE_GUID_SECTION2;

typedef struct _EFI_GUID_DEFINED_SECTION {
    EFI_COMMON_SECTION_HEADER     CommonHeader;
    EFI_GUID                      SectionDefinitionGuid;
    UINT16                        DataOffset;
    UINT16                        Attributes;
    //                            GuidSpecificHeaderFields;
} EFI_GUID_DEFINED_SECTION;

typedef struct _EFI_GUID_DEFINED_SECTION2 {
    EFI_COMMON_SECTION_HEADER2    CommonHeader;
    EFI_GUID                      SectionDefinitionGuid;
    UINT16                        DataOffset;
    UINT16                        Attributes;
    //                            GuidSpecificHeaderFields;
} EFI_GUID_DEFINED_SECTION2;

typedef EFI_COMMON_SECTION_HEADER  EFI_PE32_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_PE32_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_PEI_DEPEX_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_PEI_DEPEX_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_PIC_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_PIC_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_RAW_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_RAW_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_MM_DEPEX_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_MM_DEPEX_SECTION2;
typedef EFI_COMMON_SECTION_HEADER  EFI_TE_SECTION;
typedef EFI_COMMON_SECTION_HEADER2 EFI_TE_SECTION2;

typedef struct _EFI_USER_INTERFACE_SECTION {
    EFI_COMMON_SECTION_HEADER     CommonHeader;
    CHAR16                        FileNameString[];
} EFI_USER_INTERFACE_SECTION;

typedef struct _EFI_USER_INTERFACE_SECTION2 {
    EFI_COMMON_SECTION_HEADER2    CommonHeader;
    CHAR16                        FileNameString[];
} EFI_USER_INTERFACE_SECTION2;

typedef struct _EFI_VERSION_SECTION {
    EFI_COMMON_SECTION_HEADER     CommonHeader;
    UINT16                        BuildNumber;
    CHAR16                        VersionString[];
} EFI_VERSION_SECTION;

typedef struct _EFI_VERSION_SECTION2 {
    EFI_COMMON_SECTION_HEADER2    CommonHeader;
    UINT16                        BuildNumber;
    CHAR16                        VersionString[];
} EFI_VERSION_SECTION2;

typedef struct _EFI_FFS_FILE_HEADER {
    EFI_GUID                      Name;
    EFI_FFS_INTEGRITY_CHECK       IntegrityCheck;
    EFI_FV_FILETYPE               Type;
    EFI_FFS_FILE_ATTRIBUTES       Attributes;
    UINT8                         Size[3];
    EFI_FFS_FILE_STATE            State;
} EFI_FFS_FILE_HEADER;

typedef struct _EFI_FFS_FILE_HEADER2 {
    EFI_GUID                      Name;
    EFI_FFS_INTEGRITY_CHECK       IntegrityCheck;
    EFI_FV_FILETYPE               Type;
    EFI_FFS_FILE_ATTRIBUTES       Attributes;
    UINT8                         Size[3];
    EFI_FFS_FILE_STATE            State;
    UINT64                        ExtendedSize;
} EFI_FFS_FILE_HEADER2;

//------------------------------------------------------------------------------
#endif // _H_EFI_FIRMWARE_FILE_SYSTEM
//------------------------------------------------------------------------------
