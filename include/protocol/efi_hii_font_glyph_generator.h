//------------------------------------------------------------------------------
// @file
// EFI HII Font Glyph Generator Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL
#define _H_EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_font.h>
//------------------------------------------------------------------------------

#define EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL_GUID { 0xF7102853, 0x7787, 0x4DC2, { 0xA8, 0xA8, 0x21, 0xB5, 0xDD, 0x05, 0xC8, 0x9B } }

//------------------------------------------------------------------------------

typedef struct _EFI_HII_GIBT_DEFAULTS_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    EFI_HII_GLYPH_INFO            Cell;
} EFI_HII_GIBT_DEFAULTS_BLOCK;

typedef struct _EFI_HII_GIBT_DUPLICATE_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    CHAR16                        CharValue;
} EFI_HII_GIBT_DUPLICATE_BLOCK;

typedef struct _EFI_GLYPH_GIBT_END_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
} EFI_GLYPH_GIBT_END_BLOCK;

typedef struct _EFI_HII_GIBT_EXT1_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT8                         BlockType2;
    UINT8                         Length;
} EFI_HII_GIBT_EXT1_BLOCK;

typedef struct _EFI_HII_GIBT_EXT2_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT8                         BlockType2;
    UINT16                        Length;
} EFI_HII_GIBT_EXT2_BLOCK;

typedef struct _EFI_HII_GIBT_EXT4_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT8                         BlockType2;
    UINT32                        Length;
} EFI_HII_GIBT_EXT4_BLOCK;

typedef struct _EFI_HII_GIBT_GLYPH_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    EFI_HII_GLYPH_INFO            Cell;
    UINT8                         BitmapData[1];
} EFI_HII_GIBT_GLYPH_BLOCK;

typedef struct _EFI_HII_GIBT_GLYPHS_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    EFI_HII_GLYPH_INFO            Cell;
    UINT16                        Count;
    UINT8                         BitmapData[1];
} EFI_HII_GIBT_GLYPHS_BLOCK;

typedef struct _EFI_HII_GIBT_GLYPH_DEFAULT_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT8                         BitmapData[];
} EFI_HII_GIBT_GLYPH_DEFAULT_BLOCK;

typedef struct _EFI_HII_GIBT_GLYPHS_DEFAULT_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT16                        Count;
    UINT8                         BitmapData[];
} EFI_HII_GIBT_GLYPHS_DEFAULT_BLOCK;

typedef struct _EFI_HII_GIBT_SKIP1_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT8                         SkipCount;
} EFI_HII_GIBT_SKIP1_BLOCK;

typedef struct _EFI_HII_GIBT_SKIP2_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    UINT16                        SkipCount;
} EFI_HII_GIBT_SKIP2_BLOCK;

typedef struct _EFI_HII_GIBT_VARIABILITY_BLOCK {
    UINT8                         BlockType; // EFI_HII_GLYPH_BLOCK
    EFI_HII_GLYPH_INFO            Cell;
    UINT8                         GlyphPackInBits;
    UINT8                         BitmapData[1];
} EFI_HII_GIBT_VARIABILITY_BLOCK;

//------------------------------------------------------------------------------

struct _EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL;
typedef struct _EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_GENERATE_GLYPH)(IN CONST EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL *This, IN CHAR16 Char, IN CONST EFI_FONT_DISPLAY_INFO *FontInfo, OUT EFI_HII_GIBT_VARIABILITY_BLOCK *GlyphBlock);
typedef EFI_STATUS (EFIAPI *EFI_HII_GENERATE_GLYPH_IMAGE)(IN CONST EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL *This, IN CONST EFI_HII_GLYPH_INFO *Cell, IN UINT8 *GlyphBuffer, IN CONST EFI_FONT_DISPLAY_INFO *FontInfo, IN OUT EFI_IMAGE_OUTPUT *Image, IN INT32 *BltX, IN INT32 *BltY, IN BOOLEAN Transparent);

struct _EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL {
    EFI_HII_GENERATE_GLYPH             GenerateGlyph;
    EFI_HII_GENERATE_GLYPH_IMAGE       GenerateGlyphImage;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL
//------------------------------------------------------------------------------
