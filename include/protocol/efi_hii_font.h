//------------------------------------------------------------------------------
// @file
// EFI HII Font Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_FONT_PROTOCOL
#define _H_EFI_HII_FONT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_database.h>
#include <protocol/efi_hii_string.h>
#include <protocol/efi_hii_image.h>
//------------------------------------------------------------------------------

#define EFI_HII_FONT_PROTOCOL_GUID { 0xE9CA4775, 0x8657, 0x47FC, { 0x97, 0xE7, 0x7E, 0xD6, 0x5A, 0x08, 0x43, 0x24 } }

#define EFI_FONT_INFO_SYS_FONT              0x00000001
#define EFI_FONT_INFO_SYS_SIZE              0x00000002
#define EFI_FONT_INFO_SYS_STYLE             0x00000004
#define EFI_FONT_INFO_SYS_FORE_COLOR        0x00000010
#define EFI_FONT_INFO_SYS_BACK_COLOR        0x00000020
#define EFI_FONT_INFO_RESIZE                0x00001000
#define EFI_FONT_INFO_RESTYLE               0x00002000
#define EFI_FONT_INFO_ANY_FONT              0x00010000
#define EFI_FONT_INFO_ANY_SIZE              0x00020000
#define EFI_FONT_INFO_ANY_STYLE             0x00040000

#define EFI_HII_FONT_STYLE_NORMAL           0x00000000
#define EFI_HII_FONT_STYLE_BOLD             0x00000001
#define EFI_HII_FONT_STYLE_ITALIC           0x00000002
#define EFI_HII_FONT_STYLE_EMBOSS           0x00010000
#define EFI_HII_FONT_STYLE_OUTLINE          0x00020000
#define EFI_HII_FONT_STYLE_SHADOW           0x00040000
#define EFI_HII_FONT_STYLE_UNDERLINE        0x00080000
#define EFI_HII_FONT_STYLE_DBL_UNDER        0x00100000

#define EFI_HII_OUT_FLAG_CLIP               0x00000001
#define EFI_HII_OUT_FLAG_WRAP               0x00000002
#define EFI_HII_OUT_FLAG_CLIP_CLEAN_Y       0x00000004
#define EFI_HII_OUT_FLAG_CLIP_CLEAN_X       0x00000008
#define EFI_HII_OUT_FLAG_TRANSPARENT        0x00000010
#define EFI_HII_IGNORE_IF_NO_GLYPH          0x00000020
#define EFI_HII_IGNORE_LINE_BREAK           0x00000040
#define EFI_HII_DIRECT_TO_SCREEN            0x00000080

//------------------------------------------------------------------------------

typedef UINT32                              EFI_FONT_INFO_MASK;
typedef UINT32                              EFI_HII_FONT_STYLE;
typedef UINT32                              EFI_HII_OUT_FLAGS;
typedef VOID                               *EFI_FONT_HANDLE;

typedef struct _EFI_HII_GLYPH_BLOCK {
    UINT8                                   BlockType;
    UINT8                                   BlockBody[];
} EFI_HII_GLYPH_BLOCK;

typedef struct _EFI_HII_GLYPH_INFO {
    UINT16                                  Width;
    UINT16                                  Height;
    INT16                                   OffsetX;
    INT16                                   OffsetY;
    INT16                                   AdvanceX;
} EFI_HII_GLYPH_INFO;

typedef struct _EFI_FONT_INFO {
    EFI_HII_FONT_STYLE                      FontStyle;
    UINT16                                  FontSize;
    CHAR16                                  FontName[];
} EFI_FONT_INFO;

typedef struct _EFI_FONT_DISPLAY_INFO {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL           ForegroundColor;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL           BackgroundColor;
    EFI_FONT_INFO_MASK                      FontInfoMask;
    EFI_FONT_INFO                           FontInfo;
} EFI_FONT_DISPLAY_INFO;

typedef struct _EFI_HII_FONT_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
    UINT32                                  HdrSize;
    UINT32                                  GlyphBlockOffset;
    EFI_HII_GLYPH_INFO                      Cell;
    EFI_HII_FONT_STYLE                      FontStyle;
    CHAR16                                  FontFamily[];
} EFI_HII_FONT_PACKAGE_HDR;

typedef struct _EFI_HII_ROW_INFO {
    UINTN                                   StartIndex;
    UINTN                                   EndIndex;
    UINTN                                   LineHeight;
    UINTN                                   LineWidth;
    UINTN                                   BaselineOffset;
} EFI_HII_ROW_INFO;

struct _EFI_HII_FONT_PROTOCOL;
typedef struct _EFI_HII_FONT_PROTOCOL EFI_HII_FONT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_STRING_TO_IMAGE) (IN CONST EFI_HII_FONT_PROTOCOL *This, IN EFI_HII_OUT_FLAGS Flags, IN CONST EFI_STRING String, IN CONST EFI_FONT_DISPLAY_INFO *StringInfo OPTIONAL, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN BltX, IN UINTN BltY, OUT EFI_HII_ROW_INFO **RowInfoArray OPTIONAL, OUT UINTN *RowInfoArraySize OPTIONAL, OUT UINTN *ColumnInfoArray OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_STRING_ID_TO_IMAGE) (IN CONST EFI_HII_FONT_PROTOCOL *This, IN EFI_HII_OUT_FLAGS Flags, IN EFI_HII_HANDLE PackageList, IN EFI_STRING_ID StringId, IN CONST CHAR8* Language, IN CONST EFI_FONT_DISPLAY_INFO *StringInfo OPTIONAL, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN BltX, IN UINTN BltY, OUT EFI_HII_ROW_INFO **RowInfoArray OPTIONAL, OUT UINTN *RowInfoArraySize OPTIONAL, OUT UINTN *ColumnInfoArray OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_GLYPH) (IN CONST EFI_HII_FONT_PROTOCOL *This, IN CHAR16 Char, IN CONST EFI_FONT_DISPLAY_INFO *StringInfo, OUT EFI_IMAGE_OUTPUT **Blt, OUT UINTN *Baseline OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_FONT_INFO) (IN CONST EFI_HII_FONT_PROTOCOL *This, IN OUT EFI_FONT_HANDLE *FontHandle, IN CONST EFI_FONT_DISPLAY_INFO *StringInfoIn OPTIONAL, OUT EFI_FONT_DISPLAY_INFO **StringInfoOut, IN CONST EFI_STRING String OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_HII_FONT_PROTOCOL {
    EFI_HII_STRING_TO_IMAGE                 StringToImage;
    EFI_HII_STRING_ID_TO_IMAGE              StringIdToImage;
    EFI_HII_GET_GLYPH                       GetGlyph;
    EFI_HII_GET_FONT_INFO                   GetFontInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_FONT_PROTOCOL
//------------------------------------------------------------------------------
