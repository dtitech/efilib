//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Simple Font Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_SIMPLE_FONT_PACKAGE
#define _H_EFI_HII_SIMPLE_FONT_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

// Contents of EFI_NARROW_GLYPH.Attributes
#define EFI_GLYPH_NON_SPACING               0x01
#define EFI_GLYPH_WIDE                      0x02
#define EFI_GLYPH_HEIGHT                    19
#define EFI_GLYPH_WIDTH                     8

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_NARROW_GLYPH {
  CHAR16                          UnicodeWeight;
  UINT8                           Attributes;
  UINT8                           GlyphCol1[EFI_GLYPH_HEIGHT];
} EFI_NARROW_GLYPH;

typedef struct _EFI_WIDE_GLYPH {
  CHAR16                          UnicodeWeight;
  UINT8                           Attributes;
  UINT8                           GlyphCol1[EFI_GLYPH_HEIGHT];
  UINT8                           GlyphCol2[EFI_GLYPH_HEIGHT];
  UINT8                           Pad[3];
} EFI_WIDE_GLYPH;

typedef struct _EFI_HII_SIMPLE_FONT_PACKAGE_HDR {
  EFI_HII_PACKAGE_HEADER          Header;
  UINT16                          NumberOfNarrowGlyphs;
  UINT16                          NumberOfWideGlyphs;
  // EFI_NARROW_GLYPH             NarrowGlyphs[];
  // EFI_WIDE_GLYPH               WideGlyphs[];
} EFI_HII_SIMPLE_FONT_PACKAGE_HDR;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_SIMPLE_FONT_PACKAGE
//------------------------------------------------------------------------------
