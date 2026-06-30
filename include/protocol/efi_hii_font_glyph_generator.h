//------------------------------------------------------------------------------
// @file
// EFI HII Font Glyph Generator Protocol
// ADDED: UEFI 2.6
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

struct _EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL;
typedef struct _EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_GENERATE_GLYPH)(IN CONST EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL *This, IN CHAR16 Char, IN CONST EFI_FONT_DISPLAY_INFO *FontInfo, OUT EFI_HII_GIBT_VARIABILITY_BLOCK *GlyphBlock);
typedef EFI_STATUS (EFIAPI *EFI_HII_GENERATE_GLYPH_IMAGE)(IN CONST EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL *This, IN CONST EFI_HII_GLYPH_INFO *Cell, IN UINT8 *GlyphBuffer, IN CONST EFI_FONT_DISPLAY_INFO *FontInfo, IN OUT EFI_IMAGE_OUTPUT *Image, IN INT32 *BltX, IN INT32 *BltY, IN BOOLEAN Transparent);

//------------------------------------------------------------------------------

struct _EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL {
    EFI_HII_GENERATE_GLYPH             GenerateGlyph;
    EFI_HII_GENERATE_GLYPH_IMAGE       GenerateGlyphImage;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_FONT_GLYPH_GENERATOR_PROTOCOL
//------------------------------------------------------------------------------
