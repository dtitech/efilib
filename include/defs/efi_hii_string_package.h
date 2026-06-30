//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure String Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_STRING_PACKAGE
#define _H_EFI_HII_STRING_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_font_package.h>
//------------------------------------------------------------------------------

#define EFI_HII_SIBT_END                    0x00
#define EFI_HII_SIBT_STRING_SCSU            0x10
#define EFI_HII_SIBT_STRING_SCSU_FONT       0x11
#define EFI_HII_SIBT_STRINGS_SCSU           0x12
#define EFI_HII_SIBT_STRINGS_SCSU_FONT      0x13
#define EFI_HII_SIBT_STRING_UCS2            0x14
#define EFI_HII_SIBT_STRING_UCS2_FONT       0x15
#define EFI_HII_SIBT_STRINGS_UCS2           0x16
#define EFI_HII_SIBT_STRINGS_UCS2_FONT      0x17
#define EFI_HII_SIBT_DUPLICATE              0x20
#define EFI_HII_SIBT_SKIP2                  0x21
#define EFI_HII_SIBT_SKIP1                  0x22
#define EFI_HII_SIBT_EXT1                   0x30
#define EFI_HII_SIBT_EXT2                   0x31
#define EFI_HII_SIBT_EXT4                   0x32
#define EFI_HII_SIBT_FONT                   0x40

#define UEFI_CONFIG_LANG                    "x-UEFI"
#define UEFI_CONFIG_LANG_2                  "x-i-UEFI"

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_STRING_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
    UINT32                                  HdrSize;
    UINT32                                  StringInfoOffset;
    CHAR16                                  LanguageWindow[16];
    EFI_STRING_ID                           LanguageName;
    CHAR8                                   Language[];
} EFI_HII_STRING_PACKAGE_HDR;

typedef struct _EFI_HII_STRING_BLOCK {
    UINT8                                   BlockType;
    // UINT8                                BlockBody[];
} EFI_HII_STRING_BLOCK;

// Marks the end of the string information
typedef struct _EFI_HII_SIBT_END_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
} EFI_HII_SIBT_END_BLOCK;

// Describe a string encoded using SCSU, in the default font
typedef struct _EFI_HII_SIBT_STRING_SCSU_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   StringText[];
} EFI_HII_SIBT_STRING_SCSU_BLOCK;

// Describe a string in the specified font
typedef struct _EFI_HII_SIBT_STRING_SCSU_FONT_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   FontIdentifier;
    UINT8                                   StringText[];
} EFI_HII_SIBT_STRING_SCSU_FONT_BLOCK;

// Describe strings in the default font
typedef struct _EFI_HII_SIBT_STRINGS_SCSU_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT16                                  StringCount;
    UINT8                                   StringText[];
} EFI_HII_SIBT_STRINGS_SCSU_BLOCK;

// Describe strings in the specified font
typedef struct _EFI_HII_SIBT_STRINGS_SCSU_FONT_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   FontIdentifier;
    UINT16                                  StringCount;
    UINT8                                   StringText[];
} EFI_HII_SIBT_STRINGS_SCSU_FONT_BLOCK;

// Describe a string in the default font
typedef struct _EFI_HII_SIBT_STRING_UCS2_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    CHAR16                                  StringText[];
} EFI_HII_SIBT_STRING_UCS2_BLOCK;

// Describe a string in the specified font
typedef struct _EFI_HII_SIBT_STRING_UCS2_FONT_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   FontIdentifier;
    CHAR16                                  StringText[];
} EFI_HII_SIBT_STRING_UCS2_FONT_BLOCK;

// Describes strings in the default font
typedef struct _EFI_HII_SIBT_STRINGS_UCS2_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT16                                  StringCount;
    CHAR16                                  StringText[];
} EFI_HII_SIBT_STRINGS_UCS2_BLOCK;

// Describes strings in the specified font
typedef struct _EFI_HII_SIBT_STRINGS_UCS2_FONT_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   FontIdentifier;
    UINT16                                  StringCount;
    CHAR16                                  StringText[];
} EFI_HII_SIBT_STRINGS_UCS2_FONT_BLOCK;

// Creates a duplicate of a previously defined string
typedef struct _EFI_HII_SIBT_DUPLICATE_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    EFI_STRING_ID                           StringId;
} EFI_HII_SIBT_DUPLICATE_BLOCK;

// Skips string identifiers
typedef struct _EFI_HII_SIBT_SKIP2_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT16                                  SkipCount;
} EFI_HII_SIBT_SKIP2_BLOCK;

// Skips string identifiers
typedef struct _EFI_HII_SIBT_SKIP1_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   SkipCount;
} EFI_HII_SIBT_SKIP1_BLOCK;

// Future expansion block type which have a length byte
typedef struct _EFI_HII_SIBT_EXT1_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   BlockType2;
    UINT8                                   Length;
} EFI_HII_SIBT_EXT1_BLOCK;

// Future expansion block type which have a length byte
typedef struct _EFI_HII_SIBT_EXT2_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   BlockType2;
    UINT16                                  Length;
} EFI_HII_SIBT_EXT2_BLOCK;

// Future expansion block type which have a length byte
typedef struct _EFI_HII_SIBT_EXT4_BLOCK {
    EFI_HII_STRING_BLOCK                    Header;
    UINT8                                   BlockType2;
    UINT32                                  Length;
} EFI_HII_SIBT_EXT4_BLOCK;

// Provide information about a single font
typedef struct _EFI_HII_SIBT_FONT_BLOCK {
    EFI_HII_SIBT_EXT2_BLOCK                 Header;
    UINT8                                   FontId;
    UINT16                                  FontSize;
    EFI_HII_FONT_STYLE                      FontStyle;
    CHAR16                                  FontName[];
} EFI_HII_SIBT_FONT_BLOCK;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_STRING_PACKAGE
//------------------------------------------------------------------------------
