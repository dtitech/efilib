//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Font Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_FONT_PACKAGE
#define _H_EFI_HII_FONT_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_FONT_STYLE_NORMAL           0x00000000
#define EFI_HII_FONT_STYLE_BOLD             0x00000001
#define EFI_HII_FONT_STYLE_ITALIC           0x00000002
#define EFI_HII_FONT_STYLE_EMBOSS           0x00010000
#define EFI_HII_FONT_STYLE_OUTLINE          0x00020000
#define EFI_HII_FONT_STYLE_SHADOW           0x00040000
#define EFI_HII_FONT_STYLE_UNDERLINE        0x00080000
#define EFI_HII_FONT_STYLE_DBL_UNDER        0x00100000

#define EFI_HII_GIBT_END                    0x00
#define EFI_HII_GIBT_GLYPH                  0x10
#define EFI_HII_GIBT_GLYPHS                 0x11
#define EFI_HII_GIBT_GLYPH_DEFAULT          0x12
#define EFI_HII_GIBT_GLYPHS_DEFAULT         0x13
#define EFI_HII_GIBT_GLYPH_VARIABILITY      0x14
#define EFI_HII_GIBT_DUPLICATE              0x20
#define EFI_HII_GIBT_SKIP2                  0x21
#define EFI_HII_GIBT_SKIP1                  0x22
#define EFI_HII_GIBT_DEFAULTS               0x23
#define EFI_HII_GIBT_EXT1                   0x30
#define EFI_HII_GIBT_EXT2                   0x31
#define EFI_HII_GIBT_EXT4                   0x32

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef UINT32 EFI_HII_FONT_STYLE;

typedef struct _EFI_HII_GLYPH_BLOCK {
    UINT8                                   BlockType;
    // UINT8                                BlockBody[];
} EFI_HII_GLYPH_BLOCK;

typedef struct _EFI_HII_GLYPH_INFO {
    UINT16                                  Width;
    UINT16                                  Height;
    INT16                                   OffsetX;
    INT16                                   OffsetY;
    INT16                                   AdvanceX;
} EFI_HII_GLYPH_INFO;

typedef struct _EFI_HII_FONT_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
    UINT32                                  HdrSize;
    UINT32                                  GlyphBlockOffset;
    EFI_HII_GLYPH_INFO                      Cell;
    EFI_HII_FONT_STYLE                      FontStyle;
    CHAR16                                  FontFamily[];
} EFI_HII_FONT_PACKAGE_HDR;


// Marks the end of the glyph information
typedef struct _EFI_GLYPH_GIBT_END_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
} EFI_GLYPH_GIBT_END_BLOCK;

// Provide the bitmap for a single glyph
typedef struct _EFI_HII_GIBT_GLYPH_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    EFI_HII_GLYPH_INFO                      Cell;
    UINT8                                   BitmapData[];
} EFI_HII_GIBT_GLYPH_BLOCK;

// Provide the bitmaps for multiple glyphs with the same cell information
typedef struct _EFI_HII_GIBT_GLYPHS_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    EFI_HII_GLYPH_INFO                      Cell;
    UINT16                                  Count;
    UINT8                                   BitmapData[];
} EFI_HII_GIBT_GLYPHS_BLOCK;

// Provide the bitmap for a single glyph, using the default cell information
typedef struct _EFI_HII_GIBT_GLYPH_DEFAULT_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT8                                   BitmapData[];
} EFI_HII_GIBT_GLYPH_DEFAULT_BLOCK;

// Provide the bitmaps for multiple glyphs with the default cell information
typedef struct _EFI_HII_GIBT_GLYPHS_DEFAULT_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT16                                  Count;
    UINT8                                   BitmapData[];
} EFI_HII_GIBT_GLYPHS_DEFAULT_BLOCK;

typedef struct _EFI_HII_GIBT_VARIABILITY_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    EFI_HII_GLYPH_INFO                      Cell;
    UINT8                                   GlyphPackInBits;
    UINT8                                   BitmapData[];
} EFI_HII_GIBT_VARIABILITY_BLOCK;

// Assigns a new character value to a previously defined glyph
typedef struct _EFI_HII_GIBT_DUPLICATE_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    CHAR16                                  CharValue;
} EFI_HII_GIBT_DUPLICATE_BLOCK;

// Increments the current character value CharValueCurrent by the number specified
typedef struct _EFI_HII_GIBT_SKIP2_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT16                                  SkipCount;
} EFI_HII_GIBT_SKIP2_BLOCK;

// Increments the current character value CharValueCurrent by the number specified
typedef struct _EFI_HII_GIBT_SKIP1_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT8                                   SkipCount;
} EFI_HII_GIBT_SKIP1_BLOCK;

// Changes the default character cell information
typedef struct _EFI_HII_GIBT_DEFAULTS_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    EFI_HII_GLYPH_INFO                      Cell;
} EFI_HII_GIBT_DEFAULTS_BLOCK;

// Future expansion block type which have a length byte
typedef struct _EFI_HII_GIBT_EXT1_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT8                                   BlockType2;
    UINT8                                   Length;
} EFI_HII_GIBT_EXT1_BLOCK;

// Future expansion block type which have a length byte
typedef struct _EFI_HII_GIBT_EXT2_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT8                                   BlockType2;
    UINT16                                  Length;
} EFI_HII_GIBT_EXT2_BLOCK;

// Future expansion block type which have a length byte
typedef struct _EFI_HII_GIBT_EXT4_BLOCK {
    EFI_HII_GLYPH_BLOCK                     Header;
    UINT8                                   BlockType2;
    UINT32                                  Length;
} EFI_HII_GIBT_EXT4_BLOCK;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_FONT_PACKAGE
//------------------------------------------------------------------------------
