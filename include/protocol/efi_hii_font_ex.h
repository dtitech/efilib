//------------------------------------------------------------------------------
// @file
// EFI HII Font Ex Protocol
// ADDED: UEFI 2.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_FONT_EX_PROTOCOL
#define _H_EFI_HII_FONT_EX_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_font.h>
//------------------------------------------------------------------------------

#define EFI_HII_FONT_EX_PROTOCOL_GUID { 0x849E6875, 0xDB35, 0x4DF8, { 0xB4, 0x1E, 0xC8, 0xF3, 0x37, 0x18, 0x07, 0x3F } }

//------------------------------------------------------------------------------

struct _EFI_HII_FONT_EX_PROTOCOL;
typedef struct _EFI_HII_FONT_EX_PROTOCOL EFI_HII_FONT_EX_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_STRING_TO_IMAGE_EX)(IN CONST EFI_HII_FONT_EX_PROTOCOL *This, IN EFI_HII_OUT_FLAGS Flags, IN CONST EFI_STRING String, IN CONST EFI_FONT_DISPLAY_INFO *StringInfo OPTIONAL, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN BltX, IN UINTN BltY, OUT EFI_HII_ROW_INFO **RowInfoArray OPTIONAL, OUT UINTN *RowInfoArraySize OPTIONAL, OUT UINTN *ColumnInfoArray OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_STRING_ID_TO_IMAGE_EX)(IN CONST EFI_HII_FONT_EX_PROTOCOL *This, IN EFI_HII_OUT_FLAGS Flags, IN EFI_HII_HANDLE PackageList, IN EFI_STRING_ID StringId, IN CONST CHAR8 *Language, IN CONST EFI_FONT_DISPLAY_INFO *StringInfo OPTIONAL, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN BltX, IN UINTN BltY, OUT EFI_HII_ROW_INFO **RowInfoArray OPTIONAL, OUT UINTN *RowInfoArraySize OPTIONAL, OUT UINTN *ColumnInfoArray OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_GLYPH_EX)(IN CONST EFI_HII_FONT_EX_PROTOCOL *This, IN CHAR16 Char, IN CONST EFI_FONT_DISPLAY_INFO *StringInfo, IN OUT EFI_IMAGE_OUTPUT **Blt, IN UINTN Baseline OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_FONT_INFO_EX)(IN CONST EFI_HII_FONT_EX_PROTOCOL *This, IN OUT EFI_FONT_HANDLE *FontHandle, IN CONST EFI_FONT_DISPLAY_INFO *StringInfoIn OPTIONAL, OUT EFI_FONT_DISPLAY_INFO **StringInfoOut, IN CONST EFI_STRING String OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_HII_GET_GLYPH_INFO)(IN CONST EFI_HII_FONT_EX_PROTOCOL *This, IN CHAR16 Char, IN CONST EFI_FONT_DISPLAY_INFO *FontDisplayInfo, OUT EFI_HII_GLYPH_INFO * GlyphInfo);

//------------------------------------------------------------------------------

struct _EFI_HII_FONT_EX_PROTOCOL {
    EFI_HII_STRING_TO_IMAGE_EX         StringToImageEx;
    EFI_HII_STRING_ID_TO_IMAGE_EX      StringIdToImageEx;
    EFI_HII_GET_GLYPH_EX               GetGlyphEx;
    EFI_HII_GET_FONT_INFO_EX           GetFontInfoEx;
    EFI_HII_GET_GLYPH_INFO             GetGlyphInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_FONT_EX_PROTOCOL
//------------------------------------------------------------------------------
