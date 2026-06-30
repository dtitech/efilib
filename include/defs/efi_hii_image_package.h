//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Image Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_IMAGE_PACKAGE
#define _H_EFI_HII_IMAGE_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_IIBT_END                    0x00
#define EFI_HII_IIBT_IMAGE_1BIT             0x10
#define EFI_HII_IIBT_IMAGE_1BIT_TRANS       0x11
#define EFI_HII_IIBT_IMAGE_4BIT             0x12
#define EFI_HII_IIBT_IMAGE_4BIT_TRANS       0x13
#define EFI_HII_IIBT_IMAGE_8BIT             0x14
#define EFI_HII_IIBT_IMAGE_8BIT_TRANS       0x15
#define EFI_HII_IIBT_IMAGE_24BIT            0x16
#define EFI_HII_IIBT_IMAGE_24BIT_TRANS      0x17
#define EFI_HII_IIBT_IMAGE_JPEG             0x18
#define EFI_HII_IIBT_IMAGE_PNG              0x19
#define EFI_HII_IIBT_DUPLICATE              0x20
#define EFI_HII_IIBT_SKIP2                  0x21
#define EFI_HII_IIBT_SKIP1                  0x22
#define EFI_HII_IIBT_EXT1                   0x30
#define EFI_HII_IIBT_EXT2                   0x31
#define EFI_HII_IIBT_EXT4                   0x32

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_IMAGE_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
    UINT32                                  ImageInfoOffset;
    UINT32                                  PaletteInfoOffset;
} EFI_HII_IMAGE_PACKAGE_HDR;

typedef struct _EFI_HII_IMAGE_BLOCK {
    UINT8                                   BlockType;
    // UINT8                                BlockBody[];
} EFI_HII_IMAGE_BLOCK;

typedef struct _EFI_HII_IIBT_IMAGE_1BIT_BASE {
    UINT16                                  Width;
    UINT16                                  Height;
    UINT8                                   Data[];
} EFI_HII_IIBT_IMAGE_1BIT_BASE;

typedef struct _EFI_HII_IIBT_IMAGE_4BIT_BASE {
    UINT16                                  Width;
    UINT16                                  Height;
    UINT8                                   Data[];
} EFI_HII_IIBT_IMAGE_4BIT_BASE;

typedef struct _EFI_HII_IIBT_IMAGE_8BIT_BASE {
    UINT16                                  Width;
    UINT16                                  Height;
    UINT8                                   Data[];
}   EFI_HII_IIBT_IMAGE_8BIT_BASE;

typedef struct _EFI_HII_IIBT_IMAGE_24BIT_BASE {
    UINT16                                  Width;
    UINT16                                  Height;
    EFI_HII_RGB_PIXEL                       Bitmap[];
} EFI_HII_IIBT_IMAGE_24BIT_BASE;

typedef struct _EFI_HII_IMAGE_PALETTE_INFO {
    UINT16                                  PaletteSize;
    EFI_HII_RGB_PIXEL                       PaletteValue[];
} EFI_HII_IMAGE_PALETTE_INFO;

typedef struct _EFI_HII_IMAGE_PALETTE_INFO_HEADER {
    UINT16                                  PaletteCount;
} EFI_HII_IMAGE_PALETTE_INFO_HEADER;

// Marks the end of the image information
typedef struct _EFI_HII_IIBT_END_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
} EFI_HII_IIBT_END_BLOCK;

// One bit-per-pixel graphics image with palette information
typedef struct _EFI_HII_IIBT_IMAGE_1BIT_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   PaletteIndex;
    EFI_HII_IIBT_IMAGE_1BIT_BASE            Bitmap;
} EFI_HII_IIBIT_IMAGE_1BIT_BLOCK;

// One bit-per-pixel graphics image with palette information and transparency
typedef struct _EFI_HII_IIBT_IMAGE_1BIT_TRANS_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   PaletteIndex;
    EFI_HII_IIBT_IMAGE_1BIT_BASE            Bitmap;
} EFI_HII_IIBT_IMAGE_1BIT_TRANS_BLOCK;

// Four bits-per-pixel graphics image with palette information
typedef struct _EFI_HII_IIBT_IMAGE_4BIT_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   PaletteIndex;
    EFI_HII_IIBT_IMAGE_4BIT_BASE            Bitmap;
} EFI_HII_IIBT_IMAGE_4BIT_BLOCK;

// Four bits-per-pixel graphics image with palette information and transparency
typedef struct _EFI_HII_IIBT_IMAGE_4BIT_TRANS_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   PaletteIndex;
    EFI_HII_IIBT_IMAGE_4BIT_BASE            Bitmap;
} EFI_HII_IIBT_IMAGE_4BIT_TRANS_BLOCK;

// Eight bits-per-pixel graphics image with palette information
typedef struct _EFI_HII_IIBT_IMAGE_8BIT_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   PaletteIndex;
    EFI_HII_IIBT_IMAGE_8BIT_BASE            Bitmap;
} EFI_HII_IIBT_IMAGE_8BIT_BLOCK;

// Eight bits-per-pixel graphics image with palette information and transparency
typedef struct _EFI_HII_IIBT_IMAGE_8BIT_TRANS_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   PaletteIndex;
    EFI_HII_IIBT_IMAGE_8BIT_BASE            Bitmap;
} EFI_HII_IIBT_IMAGE_8BIT_TRANS_BLOCK;

// A 24 bit-per-pixel graphics image
typedef struct _EFI_HII_IIBT_IMAGE_24BIT_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    EFI_HII_IIBT_IMAGE_24BIT_BASE           Bitmap;
} EFI_HII_IIBT_IMAGE_24BIT_BLOCK;

// A 24 bit-per-pixel graphics image with transparency
typedef struct EFI_HII_IIBT_IMAGE_24BIT_TRANS_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    EFI_HII_IIBT_IMAGE_24BIT_BASE           Bitmap;
} EFI_HII_IIBT_IMAGE_24BIT_TRANS_BLOCK;

// A true-color bitmap is in JPEG format
typedef struct _EFI_HII_IIBT_JPEG_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT32                                  Size;
    UINT8                                   Data[];
} EFI_HII_IIBT_JPEG;

// A true-color bitmap is in PNG format
typedef struct _EFI_HII_IIBT_PNG_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT32                                  Size;
    UINT8                                   Data[];
} EFI_IIBT_PNG_BLOCK;

// Assigns a new character value to a previously defined image
typedef struct _EFI_HII_IIBT_DUPLICATE_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    EFI_IMAGE_ID                            ImageId;
} EFI_HII_IIBT_DUPLICATE_BLOCK;

// Skips image IDs
typedef struct _EFI_HII_IIBT_SKIP2_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT16                                  SkipCount;
} EFI_HII_IIBT_SKIP2_BLOCK;

// Skips image IDs
typedef struct _EFI_HII_IIBT_SKIP1_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   SkipCount;
} EFI_HII_IIBT_SKIP1_BLOCK;

// Generic prefix for image information with a 1-byte length
typedef struct _EFI_HII_IIBT_EXT1_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   BlockType2;
    UINT8                                   Length;
} EFI_HII_IIBT_EXT1_BLOCK;

// Generic prefix for image information with a 2-byte length
typedef struct _EFI_HII_IIBT_EXT2_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   BlockType2;
    UINT16                                  Length;
} EFI_HII_IIBT_EXT2_BLOCK;

// Generic prefix for image information with a 4-byte length
typedef struct _EFI_HII_IIBT_EXT4_BLOCK {
    EFI_HII_IMAGE_BLOCK                     Header;
    UINT8                                   BlockType2;
    UINT32                                  Length;
} EFI_HII_IIBT_EXT4_BLOCK;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_IMAGE_PACKAGE
//------------------------------------------------------------------------------
