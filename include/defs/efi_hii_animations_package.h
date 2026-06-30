//------------------------------------------------------------------------------
// @file
// EFI Human Interface Infrastructure Animations Package
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_ANIMATIONS_PACKAGE
#define _H_EFI_HII_ANIMATIONS_PACKAGE
//------------------------------------------------------------------------------
#include <defs/efi_hii_defs.h>
//------------------------------------------------------------------------------

#define EFI_HII_AIBT_END                    0x00
#define EFI_HII_AIBT_OVERLAY_IMAGES         0x10
#define EFI_HII_AIBT_CLEAR_IMAGES           0x11
#define EFI_HII_AIBT_RESTORE_SCRN           0x12
#define EFI_HII_AIBT_OVERLAY_IMAGES_LOOP    0x18
#define EFI_HII_AIBT_CLEAR_IMAGES_LOOP      0x19
#define EFI_HII_AIBT_RESTORE_SCRN_LOOP      0x1A
#define EFI_HII_AIBT_DUPLICATE              0x20
#define EFI_HII_AIBT_SKIP2                  0x21
#define EFI_HII_AIBT_SKIP1                  0x22
#define EFI_HII_AIBT_EXT1                   0x30
#define EFI_HII_AIBT_EXT2                   0x31
#define EFI_HII_AIBT_EXT4                   0x32

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_HII_ANIMATION_PACKAGE_HDR {
    EFI_HII_PACKAGE_HEADER                  Header;
    UINT32                                  AnimationInfoOffset;
} EFI_HII_ANIMATION_PACKAGE_HDR;

typedef struct _EFI_HII_ANIMATION_BLOCK {
    UINT8                                   BlockType;
    // UINT8                                BlockBody[];
} EFI_HII_ANIMATION_BLOCK;

typedef struct _EFI_HII_ANIMATION_CELL {
    UINT16                                  OffsetX;
    UINT16                                  OffsetY;
    EFI_IMAGE_ID                            ImageId;
    UINT16                                  Delay;
} EFI_HII_ANIMATION_CELL;

// Marks the end of the animation information
typedef struct _EFI_HII_AIBT_END_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
} EFI_HII_AIBT_END_BLOCK;

// An animation block to describe an animation sequence that does not cycle, and where one image is simply displayed over the previous image
typedef struct _EFI_HII_AIBT_OVERLAY_IMAGES_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_IMAGE_ID                            DftImageId;
    UINT16                                  Width;
    UINT16                                  Height;
    UINT16                                  CellCount;
    EFI_HII_ANIMATION_CELL                  AnimationCell[];
} EFI_HII_AIBT_OVERLAY_IMAGES_BLOCK;

// An animation block to describe an animation sequence that does not cycle, and where the logical window is cleared to the specified color before the next image is displayed
typedef struct _EFI_HII_AIBT_CLEAR_IMAGES_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_IMAGE_ID                            DftImageId;
    UINT16                                  Width;
    UINT16                                  Height;
    UINT16                                  CellCount;
    EFI_HII_RGB_PIXEL                       BackgndColor;
    EFI_HII_ANIMATION_CELL                  AnimationCell[];
} EFI_HII_AIBT_CLEAR_IMAGES_BLOCK;

// An animation block to describe an animation sequence that does not cycle, and where the screen is restored to the original state before the next image is displayed
typedef struct _EFI_HII_AIBT_RESTORE_SCRN_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_IMAGE_ID                            DftImageId;
    UINT16                                  Width;
    UINT16                                  Height;
    UINT16                                  CellCount;
    EFI_HII_ANIMATION_CELL                  AnimationCell[];
} EFI_HII_AIBT_RESTORE_SCRN_BLOCK;

// An animation block to describe an animation sequence that continuously cycles, and where one image is simply displayed over the previous image
typedef struct EFI_HII_AIBT_OVERLAY_IMAGES_LOOP_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_IMAGE_ID                            DftImageId;
    UINT16                                  Width;
    UINT16                                  Height;
    UINT16                                  CellCount;
    EFI_HII_ANIMATION_CELL                  AnimationCell[];
} EFI_HII_AIBT_OVERLAY_IMAGES_LOOP_BLOCK;

// An animation block to describe an animation sequence that continuously cycles, and where the logical window is cleared to the specified color before the next image is displayed
typedef struct EFI_HII_AIBT_CLEAR_IMAGES_LOOP_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_IMAGE_ID                            DftImageId;
    UINT16                                  Width;
    UINT16                                  Height;
    UINT16                                  CellCount;
    EFI_HII_RGB_PIXEL                       BackgndColor;
    EFI_HII_ANIMATION_CELL                  AnimationCell[];
} EFI_HII_AIBT_CLEAR_IMAGES_LOOP_BLOCK;

// An animation block to describe an animation sequence that continuously cycles, and where the screen is restored to the original state before the next image is displayed
typedef struct EFI_HII_AIBT_RESTORE_SCRN_LOOP_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_IMAGE_ID                            DftImageId;
    UINT16                                  Width;
    UINT16                                  Height;
    UINT16                                  CellCount;
    EFI_HII_ANIMATION_CELL                  AnimationCell[];
} EFI_HII_AIBT_RESTORE_SCRN_LOOP_BLOCK;

// Assigns a new character value to a previously defined animation sequence
typedef struct _EFI_HII_AIBT_DUPLICATE_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    EFI_ANIMATION_ID                        AnimationId;
} EFI_HII_AIBT_DUPLICATE_BLOCK;

// Skips animation IDs
typedef struct _EFI_HII_AIBT_SKIP2_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    UINT16                                  SkipCount;
} EFI_HII_AIBT_SKIP2_BLOCK;

// Skips animation IDs
typedef struct _EFI_HII_AIBT_SKIP1_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    UINT8                                   SkipCount;
} EFI_HII_AIBT_SKIP1_BLOCK;

// Generic prefix for animation information with a 1-byte length
typedef struct _EFI_HII_AIBT_EXT1_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    UINT8                                   BlockType2;
    UINT8                                   Length;
} EFI_HII_AIBT_EXT1_BLOCK;

// Generic prefix for animation information with a 2-byte length
typedef struct _EFI_HII_AIBT_EXT2_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    UINT8                                   BlockType2;
    UINT16                                  Length;
} EFI_HII_AIBT_EXT2_BLOCK;

// Generic prefix for animation information with a 4-byte length
typedef struct _EFI_HII_AIBT_EXT4_BLOCK {
    EFI_HII_ANIMATION_BLOCK                 Header;
    UINT8                                   BlockType2;
    UINT32                                  Length;
} EFI_HII_AIBT_EXT4_BLOCK;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_EFI_HII_ANIMATIONS_PACKAGE
//------------------------------------------------------------------------------
