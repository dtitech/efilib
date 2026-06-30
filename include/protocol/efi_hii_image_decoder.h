//------------------------------------------------------------------------------
// @file
// EFI HII Image Decoder Protocol
// ADDED: UEFI 2.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_IMAGE_DECODER_PROTOCOL
#define _H_EFI_HII_IMAGE_DECODER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_image.h>
//------------------------------------------------------------------------------

#define EFI_HII_IMAGE_DECODER_PROTOCOL_GUID      { 0x9E66F251, 0x727C, 0x418C, { 0xBF, 0xD6, 0xC2, 0xB4, 0x25, 0x28, 0x18, 0xEA } }
#define EFI_HII_IMAGE_DECODER_NAME_JPEG_GUID     { 0xEFEFD093, 0x0D9B, 0x46EB, { 0xA8, 0x56, 0x48, 0x35, 0x07, 0x00, 0xC9, 0x08 } }
#define EFI_HII_IMAGE_DECODER_NAME_PNG_GUID      { 0xAF060190, 0x5E3A, 0x4025, { 0xAF, 0xBD, 0xE1, 0xF9, 0x05, 0xBF, 0xAA, 0x4C } }

//------------------------------------------------------------------------------

struct _EFI_HII_IMAGE_DECODER_PROTOCOL;
typedef struct _EFI_HII_IMAGE_DECODER_PROTOCOL EFI_HII_IMAGE_DECODER_PROTOCOL;

//------------------------------------------------------------------------------

typedef enum _EFI_HII_IMAGE_DECODER_COLOR_TYPE {
    EFI_HII_IMAGE_DECODER_COLOR_TYPE_RGB         = 0,
    EFI_HII_IMAGE_DECODER_COLOR_TYPE_RGBA        = 1,
    EFI_HII_IMAGE_DECODER_COLOR_TYPE_CMYK        = 2,
    EFI_HII_IMAGE_DECODER_COLOR_TYPE_UNKNOWN     = 0xff,
} EFI_HII_IMAGE_DECODER_COLOR_TYPE;

typedef struct _EFI_HII_IMAGE_DECODER_IMAGE_INFO_HEADER {
    EFI_GUID                                DecoderName;
    UINT16                                  ImageInfoSize;
    UINT16                                  ImageWidth;
    UINT16                                  ImageHeight;
    EFI_HII_IMAGE_DECODER_COLOR_TYPE        ColorType;
    UINT8                                   ColorDepthInBits;
} EFI_HII_IMAGE_DECODER_IMAGE_INFO_HEADER;

typedef struct _EFI_HII_IMAGE_DECODER_JPEG_INFO {
    EFI_HII_IMAGE_DECODER_IMAGE_INFO_HEADER Header;
    UINT16                                  ScanType;
    UINT64                                  Reserved;
} EFI_HII_IMAGE_DECODER_JPEG_INFO;

typedef struct _EFI_HII_IMAGE_DECODER_PNG_INFO {
    EFI_HII_IMAGE_DECODER_IMAGE_INFO_HEADER Header;
    UINT16                                  Channels;
    UINT64                                  Reserved;
} EFI_HII_IMAGE_DECODER_PNG_INFO;

typedef struct _EFI_HII_IMAGE_DECODER_OTHER_INFO {
    EFI_HII_IMAGE_DECODER_IMAGE_INFO_HEADER Header;
    CHAR16                                  ImageExtenion[];
} EFI_HII_IMAGE_DECODER_OTHER_INFO;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HII_IMAGE_DECODER_GET_NAME)(IN CONST EFI_HII_IMAGE_DECODER_PROTOCOL *This, IN OUT EFI_GUID **DecoderName, OUT UINT16 *NumberOfDecoderName);
typedef EFI_STATUS (EFIAPI *EFI_HII_IMAGE_DECODER_GET_IMAGE_INFO)(IN CONST EFI_HII_IMAGE_DECODER_PROTOCOL *This, IN VOID *Image, IN UINTN SizeOfImage, IN OUT EFI_HII_IMAGE_DECODER_IMAGE_INFO_HEADER **ImageInfo);
typedef EFI_STATUS (EFIAPI *EFI_HII_IMAGE_DECODER_DECODE)(IN CONST EFI_HII_IMAGE_DECODER_PROTOCOL *This, IN VOID *Image, IN UINTN ImageRawDataSize, IN OUT EFI_IMAGE_OUTPUT **Bitmap, IN BOOLEAN Transparent);

//------------------------------------------------------------------------------

struct _EFI_HII_IMAGE_DECODER_PROTOCOL {
    EFI_HII_IMAGE_DECODER_GET_NAME          GetImageDecoderName;
    EFI_HII_IMAGE_DECODER_GET_IMAGE_INFO    GetImageInfo;
    EFI_HII_IMAGE_DECODER_DECODE            DecodeImage;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_IMAGE_DECODER_PROTOCOL
//------------------------------------------------------------------------------
