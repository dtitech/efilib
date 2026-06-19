//------------------------------------------------------------------------------
// @file
// EFI UGA Draw Protocol
// (deprecated)
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_UGA_DRAW_PROTOCOL
#define _H_EFI_UGA_DRAW_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_UGA_DRAW_PROTOCOL_GUID     { 0x982C298B, 0xF4FA, 0x41CB, { 0xB8, 0x38, 0x77, 0xAA, 0x68, 0x8F, 0xB8, 0x39 } }

//------------------------------------------------------------------------------

typedef struct _EFI_UGA_PIXEL {
    UINT8          Blue;
    UINT8          Green;
    UINT8          Red;
    UINT8          Reserved;
} EFI_UGA_PIXEL;

typedef enum _EFI_UGA_BLT_OPERATION {
    EfiUgaVideoFill,
    EfiUgaVideoToBltBuffer,
    EfiUgaBltBufferToVideo,
    EfiUgaVideoToVideo,
    EfiUgaBltMax
} EFI_UGA_BLT_OPERATION; 

//------------------------------------------------------------------------------

struct _EFI_UGA_DRAW_PROTCOL;
typedef struct _EFI_UGA_DRAW_PROTCOL EFI_UGA_DRAW_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_UGA_DRAW_PROTOCOL_GET_MODE)(IN EFI_UGA_DRAW_PROTOCOL *This, OUT UINT32 *HorizontalResolution, OUT UINT32 *VerticalResolution, OUT UINT32 *ColorDepth, OUT UINT32 *RefreshRate);
typedef EFI_STATUS (EFIAPI *EFI_UGA_DRAW_PROTOCOL_SET_MODE)(IN EFI_UGA_DRAW_PROTOCOL *This, IN UINT32 HorizontalResolution, IN UINT32 VerticalResolution, IN UINT32 ColorDepth, IN UINT32 RefreshRate);
typedef EFI_STATUS (EFIAPI *EFI_UGA_DRAW_PROTOCOL_BLT)(IN EFI_UGA_DRAW_PROTOCOL *This, IN OUT EFI_UGA_PIXEL *BltBuffer OPTIONAL, IN EFI_UGA_BLT_OPERATION BltOperation, IN UINTN SourceX, IN UINTN SourceY, IN UINTN DestinationX, IN UINTN DestinationY, IN UINTN Width, IN UINTN Height, IN UINTN Delta OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_UGA_DRAW_PROTCOL {
    EFI_UGA_DRAW_PROTOCOL_GET_MODE     GetMode;
    EFI_UGA_DRAW_PROTOCOL_SET_MODE     SetMode;
    EFI_UGA_DRAW_PROTOCOL_BLT          Blt;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_UGA_DRAW_PROTOCOL
//------------------------------------------------------------------------------
