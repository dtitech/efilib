//------------------------------------------------------------------------------
// @file
// EFILIB - BMP file decoder/encoder
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#include "efilib_gfx_bmp.h"
//------------------------------------------------------------------------------
#include <efilib_mem.h>
//------------------------------------------------------------------------------

// Default BW palette is little obvious
static const UINT32 _I_BMP_CDEF_2[2] = {
    0x000000, 0xFFFFFF
};

// Recreation of Windows default 16 color palette
static const UINT32 _I_BMP_CDEF_16[16] = {
    0x000000, 0x800000, 0x008000, 0x808000, 0x000080, 0x800080, 0x008080, 0xC0C0C0,
    0x808080, 0xFF0000, 0x00FF00, 0xFFFF00, 0x0000FF, 0xFF00FF, 0x00FFFF, 0xFFFFFF
};

// Recreation of Windows default 256 color palette
static const UINT32 _I_BMP_CDEF_256[256] = {
    0x000000 ,0x800000 ,0x008000 ,0x808000 ,0x000080 ,0x800080 ,0x008080 ,0xC0C0C0,
    0xC0DCC0 ,0xA6CAF0 ,0x2A3FAA ,0x2A3FFF ,0x2A5F00 ,0x2A5F55 ,0x2A5FAA ,0x2A5FFF,
    0x2A7F00 ,0x2A7F55 ,0x2A7FAA ,0x2A7FFF ,0x2A9F00 ,0x2A9F55 ,0x2A9FAA ,0x2A9FFF,
    0x2ABF00 ,0x2ABF55 ,0x2ABFAA ,0x2ABFFF ,0x2ADF00 ,0x2ADF55 ,0x2ADFAA ,0x2ADFFF,
    0x2AFF00 ,0x2AFF55 ,0x2AFFAA ,0x2AFFFF ,0x550000 ,0x550055 ,0x5500AA ,0x5500FF,
    0x551F00 ,0x551F55 ,0x551FAA ,0x551FFF ,0x553F00 ,0x553F55 ,0x553FAA ,0x553FFF,
    0x555F00 ,0x555F55 ,0x555FAA ,0x555FFF ,0x557F00 ,0x557F55 ,0x557FAA ,0x557FFF,
    0x559F00 ,0x559F55 ,0x559FAA ,0x559FFF ,0x55BF00 ,0x55BF55 ,0x55BFAA ,0x55BFFF,
    0x55DF00 ,0x55DF55 ,0x55DFAA ,0x55DFFF ,0x55FF00 ,0x55FF55 ,0x55FFAA ,0x55FFFF,
    0x7F0000 ,0x7F0055 ,0x7F00AA ,0x7F00FF ,0x7F1F00 ,0x7F1F55 ,0x7F1FAA ,0x7F1FFF,
    0x7F3F00 ,0x7F3F55 ,0x7F3FAA ,0x7F3FFF ,0x7F5F00 ,0x7F5F55 ,0x7F5FAA ,0x7F5FFF,
    0x7F7F00 ,0x7F7F55 ,0x7F7FAA ,0x7F7FFF ,0x7F9F00 ,0x7F9F55 ,0x7F9FAA ,0x7F9FFF,
    0x7FBF00 ,0x7FBF55 ,0x7FBFAA ,0x7FBFFF ,0x7FDF00 ,0x7FDF55 ,0x7FDFAA ,0x7FDFFF,
    0x7FFF00 ,0x7FFF55 ,0x7FFFAA ,0x7FFFFF ,0xAA0000 ,0xAA0055 ,0xAA00AA ,0xAA00FF,
    0xAA1F00 ,0xAA1F55 ,0xAA1FAA ,0xAA1FFF ,0xAA3F00 ,0xAA3F55 ,0xAA3FAA ,0xAA3FFF,
    0xAA5F00 ,0xAA5F55 ,0xAA5FAA ,0xAA5FFF ,0xAA7F00 ,0xAA7F55 ,0xAA7FAA ,0xAA7FFF,
    0xAA9F00 ,0xAA9F55 ,0xAA9FAA ,0xAA9FFF ,0xAABF00 ,0xAABF55 ,0xAABFAA ,0xAABFFF,
    0xAADF00 ,0xAADF55 ,0xAADFAA ,0xAADFFF ,0xAAFF00 ,0xAAFF55 ,0xAAFFAA ,0xAAFFFF,
    0xD40000 ,0xD40055 ,0xD400AA ,0xD400FF ,0xD41F00 ,0xD41F55 ,0xD41FAA ,0xD41FFF,
    0xD43F00 ,0xD43F55 ,0xD43FAA ,0xD43FFF ,0xD45F00 ,0xD45F55 ,0xD45FAA ,0xD45FFF,
    0xD47F00 ,0xD47F55 ,0xD47FAA ,0xD47FFF ,0xD49F00 ,0xD49F55 ,0xD49FAA ,0xD49FFF,
    0xD4BF00 ,0xD4BF55 ,0xD4BFAA ,0xD4BFFF ,0xD4DF00 ,0xD4DF55 ,0xD4DFAA ,0xD4DFFF,
    0xD4FF00 ,0xD4FF55 ,0xD4FFAA ,0xD4FFFF ,0xFF0055 ,0xFF00AA ,0xFF1F00 ,0xFF1F55,
    0xFF1FAA ,0xFF1FFF ,0xFF3F00 ,0xFF3F55 ,0xFF3FAA ,0xFF3FFF ,0xFF5F00 ,0xFF5F55,
    0xFF5FAA ,0xFF5FFF ,0xFF7F00 ,0xFF7F55 ,0xFF7FAA ,0xFF7FFF ,0xFF9F00 ,0xFF9F55,
    0xFF9FAA ,0xFF9FFF ,0xFFBF00 ,0xFFBF55 ,0xFFBFAA ,0xFFBFFF ,0xFFDF00 ,0xFFDF55,
    0xFFDFAA ,0xFFDFFF ,0xFFFF55 ,0xFFFFAA ,0xCCCCFF ,0xFFCCFF ,0x33FFFF ,0x66FFFF,
    0x99FFFF ,0xCCFFFF ,0x007F00 ,0x007F55 ,0x007FAA ,0x007FFF ,0x009F00 ,0x009F55,
    0x009FAA ,0x009FFF ,0x00BF00 ,0x00BF55 ,0x00BFAA ,0x00BFFF ,0x00DF00 ,0x00DF55,
    0x00DFAA ,0x00DFFF ,0x00FF55 ,0x00FFAA ,0x2A0000 ,0x2A0055 ,0x2A00AA ,0x2A00FF,
    0x2A1F00 ,0x2A1F55 ,0x2A1FAA ,0x2A1FFF ,0x2A3F00 ,0x2A3F55 ,0xFFFBF0 ,0xA0A0A4,
    0x808080 ,0xFF0000 ,0x00FF00 ,0xFFFF00 ,0x0000FF ,0xFF00FF ,0x00FFFF ,0xFFFFFF
};

//------------------------------------------------------------------------------

// Compression RGB
// 1bit - 8bit have palette
// forced RGB555 for 16bit

// Compression BITFIELDS
// use color masks for 16bit and 32bit

#define _D_BMP_Compression_RGB         0
#define _D_BMP_Compression_RLE_8B      1
#define _D_BMP_Compression_RLE_4B      2
#define _D_BMP_Compression_BITFIELDS   3
#define _D_BMP_Compression_JPEG        4
#define _D_BMP_Compression_PNG         5
#define _D_BMP_Compression_ALPHABIT    6
#define _D_BMP_Compression_CMYK       11
#define _D_BMP_Compression_CMYKRLE8   12
#define _D_BMP_Compression_CMYKRLE4   13

//------------------------------------------------------------------------------

#pragma pack(push,1)
// Windows 1.x DDB
typedef struct _S_DDB_H {
    UINT16 s_Type;          // Always 0
    UINT16 s_Width;
    UINT16 s_Height;
    UINT16 s_ByteWidth;
    BYTE   s_Planes;
    BYTE   s_BitCount;
} _T_DDB_H;

// Windows 2.x BMP
typedef struct _S_BMP_FH {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
} _T_BMP_FH;

// Windows 2.x BMP with common Size
typedef struct _S_BMP_FHC {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Common Headers
    UINT32 s_Size;
} _T_BMP_FHC;

// Windows 2.0 or OS/2 1.x
typedef struct _S_BMP_BCH1 {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Core Header
    UINT32 s_Size;
    UINT16 s_Width;
    UINT16 s_Height;
    UINT16 s_Planes;
    UINT16 s_BitCount;
} _T_BMP_BCH1;

typedef struct _S_BMP_BCH2S {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Core Header 2
    UINT32 s_Size;
    UINT32 s_Width;
    UINT32 s_Height;
    UINT16 s_Planes;
    UINT16 s_BitCount;
} _T_BMP_BCH2S;

typedef struct _S_BMP_BCH2L {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Core Header 2
    UINT32 s_Size;
    UINT32 s_Width;
    UINT32 s_Height;
    UINT16 s_Planes;
    UINT16 s_BitCount;
    UINT32 s_Compression;
    UINT32 s_ImageSize;           // Compressed
    UINT32 s_XPixM;               // X pixels per M
    UINT32 s_YPixM;               // Y pixels per M
    UINT32 s_ColorsUsed;
    UINT32 s_ColorsImportant;     // 0 = all
    UINT16 s_ResUnit;
    UINT16 s_Reserved2;
    UINT16 s_Orientation;
    UINT16 s_Halftoning;
    UINT32 s_HalftoneSize1;
    UINT32 s_HalftoneSize2;
    UINT32 s_ColorSpace;
    UINT32 s_AppData;
} _T_BMP_BCH2L;

// Windows NT or 3.1x or later (16b and 32b support)
typedef struct _S_BMP_BIH1 {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Info Header
    UINT32 s_Size;
    SINT32 s_Width;
    SINT32 s_Height;              // Top-Down if Negative
    UINT16 s_Planes;
    UINT16 s_BitCount;
    UINT32 s_Compression;
    UINT32 s_ImageSize;           // Compressed
    UINT32 s_XPixM;               // X pixels per M
    UINT32 s_YPixM;               // Y pixels per M
    UINT32 s_ColorsUsed;
    UINT32 s_ColorsImportant;     // 0 = all
} _T_BMP_BIH1;

// Undocumented
typedef struct _S_BMP_BIH2 {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Info Header
    UINT32 s_Size;
    SINT32 s_Width;
    SINT32 s_Height;              // Top-Down if Negative
    UINT16 s_Planes;
    UINT16 s_BitCount;
    UINT32 s_Compression;
    UINT32 s_ImageSize;           // Compressed
    UINT32 s_XPixM;               // X pixels per M
    UINT32 s_YPixM;               // Y pixels per M
    UINT32 s_ColorsUsed;
    UINT32 s_ColorsImportant;     // 0 = all
    // Info Header 2
    UINT32 s_RedMask;
    UINT32 s_GreenMask;
    UINT32 s_BlueMask;
} _T_BMP_BIH2;

// Undocumented
typedef struct _S_BMP_BIH3 {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Info Header
    UINT32 s_Size;
    SINT32 s_Width;
    SINT32 s_Height;              // Top-Down if Negative
    UINT16 s_Planes;
    UINT16 s_BitCount;
    UINT32 s_Compression;
    UINT32 s_ImageSize;           // Compressed
    UINT32 s_XPixM;               // X pixels per M
    UINT32 s_YPixM;               // Y pixels per M
    UINT32 s_ColorsUsed;
    UINT32 s_ColorsImportant;     // 0 = all
    // Info Header 2
    UINT32 s_RedMask;
    UINT32 s_GreenMask;
    UINT32 s_BlueMask;
    // Info Header 3
    UINT32 s_AlphaMask;
} _T_BMP_BIH3;

// Windows NT 4.0, 95 or later
typedef struct _S_BMP_BIH4 {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Info Header
    UINT32 s_Size;
    SINT32 s_Width;
    SINT32 s_Height;              // Top-Down if Negative
    UINT16 s_Planes;
    UINT16 s_BitCount;
    UINT32 s_Compression;
    UINT32 s_ImageSize;           // Compressed
    UINT32 s_XPixM;               // X pixels per M
    UINT32 s_YPixM;               // Y pixels per M
    UINT32 s_ColorsUsed;
    UINT32 s_ColorsImportant;     // 0 = all
    // Info Header 2
    UINT32 s_RedMask;
    UINT32 s_GreenMask;
    UINT32 s_BlueMask;
    // Info Header 3
    UINT32 s_AlphaMask;
    // Info Header 4
    UINT32 s_CSType;
    UINT32 s_RedX;
    UINT32 s_RedY;
    UINT32 s_RedZ;
    UINT32 s_GreenX;
    UINT32 s_GreenY;
    UINT32 s_GreenZ;
    UINT32 s_BlueX;
    UINT32 s_BlueY;
    UINT32 s_BlueZ;
    UINT32 s_GammaRed;
    UINT32 s_GammaGreen;
    UINT32 s_GammaBlue;
} _T_BMP_BIH4;

// Windows NT 4.0, 98 or later
typedef struct _S_BMP_BIH5 {
    // File Header
    UINT16 s_Signature;
    UINT32 s_FileSize;
    UINT32 s_Reserved;
    UINT32 s_DataOffset;
    // Info Header
    UINT32 s_Size;
    SINT32 s_Width;
    SINT32 s_Height;              // Top-Down if Negative
    UINT16 s_Planes;
    UINT16 s_BitCount;
    UINT32 s_Compression;
    UINT32 s_ImageSize;           // Compressed
    UINT32 s_XPixM;               // X pixels per M
    UINT32 s_YPixM;               // Y pixels per M
    UINT32 s_ColorsUsed;
    UINT32 s_ColorsImportant;     // 0 = all
    // Extended V3
    UINT32 s_RedMask;
    UINT32 s_GreenMask;
    UINT32 s_BlueMask;
    // Extended V4
    UINT32 s_AlphaMask;
    UINT32 s_CSType;
    UINT32 s_RedX;
    UINT32 s_RedY;
    UINT32 s_RedZ;
    UINT32 s_GreenX;
    UINT32 s_GreenY;
    UINT32 s_GreenZ;
    UINT32 s_BlueX;
    UINT32 s_BlueY;
    UINT32 s_BlueZ;
    UINT32 s_GammaRed;
    UINT32 s_GammaGreen;
    UINT32 s_GammaBlue;
    // Extended V5
    UINT32 s_Intent;
    UINT32 s_ProfileData;
    UINT32 s_ProfileSize;
    UINT32 s_ReservedV5;
} _T_BMP_BIH5;
#pragma pack(pop)

//------------------------------------------------------------------------------

#define _D_BMP_DH_Flag_TopDown         (1     )
#define _D_BMP_DH_Flag_Alpha           (1 << 8)

//------------------------------------------------------------------------------

typedef struct _S_BMP_DH {
    UINTN               s_Flags;
    UINTN               s_Width;
    UINTN               s_Height;
    UINT8             * s_Data;
    UINTN               s_DataSize;
} _T_BMP_DH;

typedef struct _S_BMP_MaskMapC {
    UINTN               s_Mask;   // Mask to isolate color
    UINTN               s_HShift; // Shift home to base
    SINTN               s_CShift; // Left or Right correction shift
} _T_BMP_MaskMapC;

typedef struct _S_BMP_MaskMap {
    _T_BMP_MaskMapC     s_Blue;
    _T_BMP_MaskMapC     s_Green;
    _T_BMP_MaskMapC     s_Red;
    _T_BMP_MaskMapC     s_Alpha;
} _T_BMP_MaskMap;

//------------------------------------------------------------------------------

#define _D_BMP_HeadTotalSize(Header) (Header->s_Size + sizeof(_T_BMP_FH))
#define _D_BMP_BCH1_BHSize  (sizeof(_T_BMP_BCH1)  - sizeof(_T_BMP_FH)) // 12
#define _D_BMP_BCH2S_BHSize (sizeof(_T_BMP_BCH2S) - sizeof(_T_BMP_FH)) // 16
#define _D_BMP_BCH2L_BHSize (sizeof(_T_BMP_BCH2L) - sizeof(_T_BMP_FH)) // 64
#define _D_BMP_BIH1_BHSize  (sizeof(_T_BMP_BIH1)  - sizeof(_T_BMP_FH)) // 40
#define _D_BMP_BIH2_BHSize  (sizeof(_T_BMP_BIH2)  - sizeof(_T_BMP_FH)) // 52
#define _D_BMP_BIH3_BHSize  (sizeof(_T_BMP_BIH3)  - sizeof(_T_BMP_FH)) // 56
#define _D_BMP_BIH4_BHSize  (sizeof(_T_BMP_BIH4)  - sizeof(_T_BMP_FH)) // 108
#define _D_BMP_BIH5_BHSize  (sizeof(_T_BMP_BIH5)  - sizeof(_T_BMP_FH)) // 124

//------------------------------------------------------------------------------

static void EFIAPI BMP_DoMaskMapC(_T_BMP_MaskMapC *Color, UINTN Mask, UINTN Shift)
{
    Color->s_Mask = Mask;
    const UINTN i_HShift = _F_CTZN(Mask); // Shift home
    Color->s_HShift = i_HShift;
    const UINTN i_SMask  = Mask >> i_HShift; // Shifted mask
    Color->s_CShift = 8 - _F_FLSN(i_SMask); // Correction shift
}

static _M_FORCEINLINE UINT32 EFIAPI BMP_DoMaskColor(const UINT32 Input, const _T_BMP_MaskMapC *Color)
{
    UINT32 i_C = Input & Color->s_Mask;
    if (i_C > 0)
    {
        if (Color->s_CShift > 0)
            return (((i_C >> Color->s_HShift) + 1) << Color->s_CShift) - 1;
        else
            return (i_C >> Color->s_HShift) >> (Color->s_CShift * -1);
    }
    return 0;
}

static _M_FORCEINLINE UINT32 EFIAPI BMP_DoMaskColorS(const UINT32 Input, const _T_BMP_MaskMapC *Color, const UINTN Shift)
{
    return BMP_DoMaskColor(Input, Color) << Shift;
}

static int EFIAPI BMP_MakeMaskMap(_T_BMP_MaskMap * Map, UINT32 Red, UINT32 Green, UINT32 Blue, UINT32 Alpha, _T_BMP_DH *DH)
{
    if ((Red | Green | Blue) > 0)
    {
        memset(Map, 0, sizeof(_T_BMP_MaskMap));
        BMP_DoMaskMapC(&(Map->s_Blue), Blue, 16);
        BMP_DoMaskMapC(&(Map->s_Green), Green, 8);
        BMP_DoMaskMapC(&(Map->s_Red), Red, 0);
        if (Alpha > 0)
        {
            BMP_DoMaskMapC(&(Map->s_Alpha), Alpha, 24);
            DH->s_Flags |= _D_BMP_DH_Flag_Alpha;
        }

        return 0;
    }

    return -1;
}

static int EFIAPI BMP_DoMaskMap(_T_BMP_MaskMap * Map, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH, UINTN UseMasks)
{
    if (((HDR->s_BlueMask | HDR->s_GreenMask | HDR->s_RedMask) > 0) && (UseMasks > 0))
    {
        memset(Map, 0, sizeof(_T_BMP_MaskMap));
        BMP_DoMaskMapC(&(Map->s_Blue), HDR->s_BlueMask, 16);
        BMP_DoMaskMapC(&(Map->s_Green), HDR->s_GreenMask, 8);
        BMP_DoMaskMapC(&(Map->s_Red), HDR->s_RedMask, 0);
        if ((HDR->s_AlphaMask > 0) && (UseMasks > 1))
        {
            BMP_DoMaskMapC(&(Map->s_Alpha), HDR->s_AlphaMask, 24);
            DH->s_Flags |= _D_BMP_DH_Flag_Alpha;
        }

        return 0;
    }

    return -1;
}

static UINTN EFIAPI BMP_CopyPaletteV3(UINT32 * Output, UINT8 * Input, UINTN Max, UINTN Size)
{
    const UINTN    i_Size      = Size / 3; // Real space for palette in file?
    UINTN          i_Count     = (i_Size < Max) ? i_Size : Max; // More than we can have?

    if (i_Size == 0)
        return 0;

    const UINTN i_Ret = i_Count;

    Input--;
    while (i_Count > 0)
    {
        *Output = *((UINT32 *)Input) >> 8;
        Output++;
        Input += 3;
        i_Count--;
        Max--;
    }

    while (Max > 0)
    {
        *Output = 0;
        Output++;
        Max--;
    }

    return i_Ret;
}

static UINTN EFIAPI BMP_CopyPaletteV4(UINT32 * Output, UINT8 * Input, UINTN Max, UINTN Size)
{
    const UINTN    i_Size      = Size / 4; // Real space for palette in file?
    UINTN          i_Count     = (i_Size < Max) ? i_Size : Max; // More than we can have?

    if (i_Size == 0)
        return 0;

    const UINTN i_Ret = i_Count;

    while (i_Count > 0)
    {
        *Output = *((UINT32 *)Input) & 0xFFFFFF;
        Output++;
        Input += 4;
        i_Count--;
        Max--;
    }

    while (Max > 0)
    {
        *Output = 0;
        Output++;
        Max--;
    }

    return i_Ret;
}

//------------------------------------------------------------------------------
// BMP Decode 1-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode1P(_T_GFX_Image * Output, _T_BMP_DH * DH, UINT32 * Palette)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineSiz     = ((i_Width + 31) / 32) * 4;

    if ((i_ILineSiz * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;

    UINT8 *i_IBufE;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufE = DH->s_Data;
        i_IBuf = i_IBufE + (i_ILineSiz * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufE = i_IBuf + (i_ILineSiz * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINTN  i_IRem = i_Width;

        for (;;)
        {
            if (i_IRem >= 8)
            {
                i_IRem -= 8;
                ((UINT32 *)i_OBuf)[0] = Palette[(*i_ILine >> 7) & 1];
                ((UINT32 *)i_OBuf)[1] = Palette[(*i_ILine >> 6) & 1];
                ((UINT32 *)i_OBuf)[2] = Palette[(*i_ILine >> 5) & 1];
                ((UINT32 *)i_OBuf)[3] = Palette[(*i_ILine >> 4) & 1];
                ((UINT32 *)i_OBuf)[4] = Palette[(*i_ILine >> 3) & 1];
                ((UINT32 *)i_OBuf)[5] = Palette[(*i_ILine >> 2) & 1];
                ((UINT32 *)i_OBuf)[6] = Palette[(*i_ILine >> 1) & 1];
                ((UINT32 *)i_OBuf)[7] = Palette[(*i_ILine     ) & 1];
                i_OBuf += sizeof(_T_GFX_RGBA8) * 8;
                i_ILine++;
            }
            else if (i_IRem > 0)
            {
                UINTN i_IBits = (i_IRem >= 8) ? 8 : i_IRem;
                UINT8 i_ICur  = 7;
                i_IRem -= i_IBits;

                while (i_IBits > 0)
                {
                    *(UINT32 *)i_OBuf = Palette[(*i_ILine >> i_ICur) & 1];
                    i_IBits--;
                    i_ICur--;
                    i_OBuf += sizeof(_T_GFX_RGBA8);
                }
                break;
            }
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufE)
                i_IBuf -= i_ILineSiz;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufE)
                i_IBuf += i_ILineSiz;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode1_BCH1(_T_GFX_Image * Output, _T_BMP_BCH1 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[2];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (BMP_CopyPaletteV3((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 2, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_2;

    return BMP_Decode1P(Output, DH, i_Pal);
}

static EFI_STATUS EFIAPI BMP_Decode1_BCH2(_T_GFX_Image * Output, _T_BMP_BCH2L * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[2];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 2, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_2;

    return BMP_Decode1P(Output, DH, i_Pal);
}

static EFI_STATUS EFIAPI BMP_Decode1_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[2];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 2, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_2;

    return BMP_Decode1P(Output, DH, i_Pal);
}

//------------------------------------------------------------------------------
// BMP Decode 2-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode2P(_T_GFX_Image * Output, _T_BMP_DH * DH, UINT32 * Palette)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineSiz     = ((i_Width + 15) / 16) * 4;

    if ((i_ILineSiz * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;

    UINT8 *i_IBufE;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufE = DH->s_Data;
        i_IBuf = i_IBufE + (i_ILineSiz * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufE = i_IBuf + (i_ILineSiz * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINTN  i_IRem = i_Width;

        for (;;)
        {
            if (i_IRem >= 4)
            {
                i_IRem -= 4;
                ((UINT32 *)i_OBuf)[0] = Palette[(*i_ILine >> 6) & 0x3];
                ((UINT32 *)i_OBuf)[1] = Palette[(*i_ILine >> 4) & 0x3];
                ((UINT32 *)i_OBuf)[2] = Palette[(*i_ILine >> 2) & 0x3];
                ((UINT32 *)i_OBuf)[3] = Palette[(*i_ILine     ) & 0x3];
                i_OBuf += sizeof(_T_GFX_RGBA8) * 4;
                i_ILine++;
            }
            else if (i_IRem > 0)
            {
                UINTN i_IBits = (i_IRem >= 4) ? 4 : i_IRem;
                UINT8 i_ICur  = 3;
                i_IRem -= i_IBits;

                while (i_IBits > 0)
                {
                    *(UINT32 *)i_OBuf = Palette[(*i_ILine >> (i_ICur * 2)) & 0x3];
                    i_IBits--;
                    i_ICur--;
                    i_OBuf += sizeof(_T_GFX_RGBA8);
                }
                break;
            }
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufE)
                i_IBuf -= i_ILineSiz;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufE)
                i_IBuf += i_ILineSiz;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode2_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[4];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 4, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_2;

    return BMP_Decode2P(Output, DH, i_Pal);
}

//------------------------------------------------------------------------------
// BMP Decode 4-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode4P(_T_GFX_Image * Output, _T_BMP_DH * DH, UINT32 * Palette)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineSiz     = ((i_Width + 7) / 8) * 4;

    if ((i_ILineSiz * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;

    UINT8 *i_IBufE;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufE = DH->s_Data;
        i_IBuf = i_IBufE + (i_ILineSiz * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufE = i_IBuf + (i_ILineSiz * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINTN  i_IRem = i_Width;

        for (;;)
        {
            if (i_IRem >= 2)
            {
                i_IRem -= 2;
                ((UINT32 *)i_OBuf)[0] = Palette[(*i_ILine >> 4) & 0xF];
                ((UINT32 *)i_OBuf)[1] = Palette[(*i_ILine     ) & 0xF];
                i_OBuf += sizeof(_T_GFX_RGBA8) * 2;
                i_ILine++;
            }
            else if (i_IRem > 0)
            {
                i_IRem -= 1;
                *((UINT32 *)i_OBuf) = Palette[(*i_ILine >> 4) & 0xF];
                i_OBuf += sizeof(_T_GFX_RGBA8);
                break;
            }
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufE)
                i_IBuf -= i_ILineSiz;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufE)
                i_IBuf += i_ILineSiz;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode4_BCH1(_T_GFX_Image * Output, _T_BMP_BCH1 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[16];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (BMP_CopyPaletteV3((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 16, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_16;

    return BMP_Decode4P(Output, DH, i_Pal);
}

static EFI_STATUS EFIAPI BMP_Decode4_BCH2(_T_GFX_Image * Output, _T_BMP_BCH2L * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[16];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 16, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_16;

    return BMP_Decode4P(Output, DH, i_Pal);
}

static EFI_STATUS EFIAPI BMP_Decode4_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[16];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 16, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_16;

    return BMP_Decode4P(Output, DH, i_Pal);
}

//------------------------------------------------------------------------------
// BMP Decode 8-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode8P(_T_GFX_Image * Output, _T_BMP_DH * DH, UINT32 * Palette)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = (((i_Width * sizeof(UINT8)) + 3) / 4) * 4;

    if ((i_ILineLen * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;

    UINT8 *i_IBufE;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufE = DH->s_Data;
        i_IBuf = i_IBufE + (i_ILineLen * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufE = i_IBuf + (i_ILineLen * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_Width - sizeof(UINT8);

        for (;;)
        {
            *((UINT32 *)i_OBuf) = Palette[*i_ILine];
            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += sizeof(UINT8);
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufE)
                i_IBuf -= i_ILineLen;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufE)
                i_IBuf += i_ILineLen;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode8_BCH1(_T_GFX_Image * Output, _T_BMP_BCH1 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[256];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (BMP_CopyPaletteV3((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 256, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_256;

    return BMP_Decode8P(Output, DH, i_Pal);
}

static EFI_STATUS EFIAPI BMP_Decode8_BCH2(_T_GFX_Image * Output, _T_BMP_BCH2L * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[256];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 256, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_256;

    return BMP_Decode8P(Output, DH, i_Pal);
}

static EFI_STATUS EFIAPI BMP_Decode8_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH)
{
    UINT32         i_PalTmp[256];
    const UINTN    i_HTSize    = _D_BMP_HeadTotalSize(HDR);
    const UINTN    i_PalSpace  = HDR->s_DataOffset - i_HTSize;
    UINT32        *i_Pal       = NULL;

    if (HDR->s_Compression != 0)
        return EFI_UNSUPPORTED;

    if (BMP_CopyPaletteV4((UINT32 *)&i_PalTmp, (UINT8 *)HDR + i_HTSize, 256, i_PalSpace))
        i_Pal = (UINT32 *)&i_PalTmp;

    if (i_Pal == NULL) // No avail, we use our own palette
        i_Pal = (UINT32 *)&_I_BMP_CDEF_256;

    return BMP_Decode8P(Output, DH, i_Pal);
}

//------------------------------------------------------------------------------
// BMP Decode 16-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode16_MM(_T_GFX_Image * Output, _T_BMP_DH * DH, _T_BMP_MaskMap * MaskMap)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_Alpha        = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_Alpha);
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = i_Width * sizeof(UINT16);
    const UINTN         i_ILineSiz     = ((i_ILineLen + 3) / 4) * 4;

    if ((i_ILineSiz * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;
    if (i_Alpha)
        i_GFX->s_Flags |= _D_GFX_Flags_Alpha;

    UINT8 *i_IBufE;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufE = DH->s_Data;
        i_IBuf = i_IBufE + (i_ILineSiz * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufE = i_IBuf + (i_ILineSiz * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_ILineLen - sizeof(UINT16);

        for (;;)
        {
            const UINT32 i_IPix = *((UINT16 *)i_ILine);
            UINT32 i_OPix = (i_Alpha) ? BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Alpha), 24) : 0;
            i_OPix |= BMP_DoMaskColor(i_IPix, &(MaskMap->s_Blue));
            i_OPix |= BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Green), 8);
            i_OPix |= BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Red), 16);
            *(UINT32 *)i_OBuf = i_OPix;
                
            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += sizeof(UINT16);
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufE)
                i_IBuf -= i_ILineSiz;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufE)
                i_IBuf += i_ILineSiz;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode16_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH)
{
    UINTN          i_MaskSpace = HDR->s_DataOffset - _D_BMP_BIH1_BHSize;
    UINTN          i_UseMasks  = 0;
    _T_BMP_MaskMap i_MaskMap;

    if (HDR->s_Compression == _D_BMP_Compression_BITFIELDS)
    {
        if (i_MaskSpace >= (sizeof(UINT32) * 3))
        {
            if ((HDR->s_AlphaMask > 0) && (HDR->s_Size >= _D_BMP_BIH3_BHSize))
                i_UseMasks = 2;
            else
                i_UseMasks = 1;
        }
    }
    else if (HDR->s_Compression == _D_BMP_Compression_ALPHABIT)
        if (i_MaskSpace >= (sizeof(UINT32) * 4))
            i_UseMasks = 2;

    if (i_UseMasks > 0)
    {
        if (BMP_DoMaskMap(&i_MaskMap, HDR, DH, i_UseMasks) == 0)
            return BMP_Decode16_MM(Output, DH, &i_MaskMap);
    }

    if (BMP_MakeMaskMap(&i_MaskMap, 0x7c00, 0x03e0, 0x001f, 0, DH) == 0)
        return BMP_Decode16_MM(Output, DH, &i_MaskMap);

    return EFI_UNSUPPORTED;
}

//------------------------------------------------------------------------------
// BMP Decode 24-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode24_888(_T_GFX_Image * Output, _T_BMP_DH * DH)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = i_Width * 3;
    const UINTN         i_ILineSiz     = ((i_ILineLen + 3) / 4) * 4;

    if ((i_ILineSiz * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;

    UINT8 *i_IBufO;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufO = DH->s_Data;
        i_IBuf = i_IBufO + (i_ILineSiz * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufO = i_IBuf + (i_ILineSiz * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_ILineLen - 3;

        for (;;)
        {
            *((UINT32 *)i_OBuf) = *((UINT32 *)i_ILine) & 0xFFFFFF;
            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += 3;
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufO)
                i_IBuf -= i_ILineSiz;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufO)
                i_IBuf += i_ILineSiz;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode24_MM(_T_GFX_Image * Output, _T_BMP_DH * DH, _T_BMP_MaskMap * MaskMap)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_Alpha        = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_Alpha);
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = i_Width * 3;
    const UINTN         i_ILineSiz     = ((i_ILineLen + 3) / 4) * 4;

    if ((i_ILineSiz * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;
    if (i_Alpha)
        i_GFX->s_Flags |= _D_GFX_Flags_Alpha;

    UINT8 *i_IBufO;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufO = DH->s_Data;
        i_IBuf = i_IBufO + (i_ILineSiz * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufO = i_IBuf + (i_ILineSiz * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_ILineLen - 3;

        for (;;)
        {
            const UINT32 i_IPix = *((UINT32 *)i_ILine) & 0xFFFFFF;
            UINT32 i_OPix = (i_Alpha) ? BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Alpha), 24) : 0;
            i_OPix |= BMP_DoMaskColor(i_IPix, &(MaskMap->s_Blue));
            i_OPix |= BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Green), 8);
            i_OPix |= BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Red), 16);
            *(UINT32 *)i_OBuf = i_OPix;

            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += 3;
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufO)
                i_IBuf -= i_ILineSiz;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufO)
                i_IBuf += i_ILineSiz;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode24_BCH2(_T_GFX_Image * Output, _T_BMP_BCH2L * HDR, _T_BMP_DH * DH)
{
    return BMP_Decode24_888(Output, DH);
}

static EFI_STATUS EFIAPI BMP_Decode24_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 * HDR, _T_BMP_DH * DH)
{
    UINTN          i_MaskSpace = HDR->s_DataOffset - _D_BMP_BIH1_BHSize;
    UINTN          i_UseMasks  = 0;
    _T_BMP_MaskMap i_MaskMap;

    if (HDR->s_Compression == _D_BMP_Compression_BITFIELDS)
    {
        if (i_MaskSpace >= (sizeof(UINT32) * 3))
        {
            if ((HDR->s_AlphaMask > 0) && (HDR->s_Size >= _D_BMP_BIH3_BHSize))
                i_UseMasks = 2;
            else
                i_UseMasks = 1;
        }
    }
    else if (HDR->s_Compression == _D_BMP_Compression_ALPHABIT)
        if (i_MaskSpace >= (sizeof(UINT32) * 4))
            i_UseMasks = 2;

    if (i_UseMasks > 0)
    {
        if ((HDR->s_RedMask == 0xFF0000) && (HDR->s_GreenMask == 0xFF00) && (HDR->s_BlueMask == 0xFF) && (i_UseMasks == 1))
            return BMP_Decode24_888(Output, DH);
        else if (BMP_DoMaskMap(&i_MaskMap, HDR, DH, i_UseMasks) == 0)
            return BMP_Decode24_MM(Output, DH, &i_MaskMap);
    }

    return BMP_Decode24_888(Output, DH);
}

//------------------------------------------------------------------------------
// BMP Decode 32-bit
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_Decode32_8888(_T_GFX_Image * Output, _T_BMP_DH * DH)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = i_Width * sizeof(UINT32);

    if ((i_ILineLen * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;
    i_GFX->s_Flags |= _D_GFX_Flags_Alpha;

    UINT8 *i_IBufO;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufO = DH->s_Data;
        i_IBuf = i_IBufO + (i_ILineLen * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufO = i_IBuf + (i_ILineLen * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_ILineLen - sizeof(UINT32);

        for (;;)
        {
            *(UINT32 *)i_OBuf = *(UINT32 *)i_ILine;

            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += sizeof(UINT32);
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufO)
                i_IBuf -= i_ILineLen;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufO)
                i_IBuf += i_ILineLen;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode32_X888(_T_GFX_Image * Output, _T_BMP_DH * DH)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = i_Width * sizeof(UINT32);

    if ((i_ILineLen * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;

    UINT8 *i_IBufO;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufO = DH->s_Data;
        i_IBuf = i_IBufO + (i_ILineLen * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufO = i_IBuf + (i_ILineLen * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_ILineLen - sizeof(UINT32);

        for (;;)
        {
            *((UINT32 *)i_OBuf) = *((UINT32 *)i_ILine) & 0xFFFFFF;

            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += sizeof(UINT32);
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufO)
                i_IBuf -= i_ILineLen;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufO)
                i_IBuf += i_ILineLen;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode32_MM(_T_GFX_Image * Output, _T_BMP_DH * DH, _T_BMP_MaskMap * MaskMap)
{
    _T_GFX_Image      * i_GFX          = Output;
    const UINTN         i_Alpha        = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_Alpha);
    const UINTN         i_TopDown      = _M_IsBitSet(DH->s_Flags, _D_BMP_DH_Flag_TopDown);
    const UINTN         i_Width        = DH->s_Width;
    const UINTN         i_Height       = DH->s_Height;
    const UINTN         i_OSize        = i_Width * i_Height * sizeof(_T_GFX_RGBA8);
    const UINTN         i_ILineLen     = i_Width * sizeof(UINT32);

    if ((i_ILineLen * i_Height) > DH->s_DataSize)
        return EFI_VOLUME_CORRUPTED;

    i_GFX->s_Buffer = _F_AllocatePool(i_OSize);
    if (!i_GFX->s_Buffer)
        return EFI_OUT_OF_RESOURCES;

    i_GFX->s_Size = i_OSize;
    if (i_Alpha)
        i_GFX->s_Flags = _D_GFX_Flags_Alpha;

    UINT8 *i_IBufO;
    UINT8 *i_IBuf;
    if (!i_TopDown)
    {
        i_IBufO = DH->s_Data;
        i_IBuf = i_IBufO + (i_ILineLen * (i_Height - 1));
    }
    else
    {
        i_IBuf = DH->s_Data;
        i_IBufO = i_IBuf + (i_ILineLen * (i_Height - 1));
    }
    UINT8 *i_OBuf = (UINT8 *)i_GFX->s_Buffer;

    for (;;)
    {
        UINT8 *i_ILine = i_IBuf;
        UINT8 *i_ILineE = i_ILine + i_ILineLen - sizeof(UINT32);

        for (;;)
        {
            const UINT32 i_IPix = *((UINT32 *)i_ILine);
            UINT32 i_OPix = (i_Alpha) ? BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Alpha), 24) : 0;
            i_OPix |= BMP_DoMaskColor(i_IPix, &(MaskMap->s_Blue));
            i_OPix |= BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Green), 8);
            i_OPix |= BMP_DoMaskColorS(i_IPix, &(MaskMap->s_Red), 16);
            *(UINT32 *)i_OBuf = i_OPix;

            i_OBuf += sizeof(_T_GFX_RGBA8);
            if (i_ILine < i_ILineE)
                i_ILine += sizeof(UINT32);
            else
                break;
        }

        if (!i_TopDown)
        {
            if (i_IBuf > i_IBufO)
                i_IBuf -= i_ILineLen;
            else
                break;
        }
        else
        {
            if (i_IBuf < i_IBufO)
                i_IBuf += i_ILineLen;
            else
                break;
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI BMP_Decode32_BIH(_T_GFX_Image * Output, _T_BMP_BIH5 *HDR, _T_BMP_DH *DH)
{
    UINTN          i_MaskSpace = HDR->s_DataOffset - _D_BMP_BIH1_BHSize;
    UINTN          i_UseMasks  = 0;
    _T_BMP_MaskMap i_MaskMap;

    if (HDR->s_Compression == _D_BMP_Compression_BITFIELDS)
    {
        if (i_MaskSpace >= (sizeof(UINT32) * 3))
        {
            if ((HDR->s_AlphaMask > 0) && (HDR->s_Size >= _D_BMP_BIH3_BHSize))
                i_UseMasks = 2;
            else
                i_UseMasks = 1;
        }
    }
    else if (HDR->s_Compression == _D_BMP_Compression_ALPHABIT)
        if (i_MaskSpace >= (sizeof(UINT32) * 4))
            i_UseMasks = 2;

    if (i_UseMasks > 0)
    {
        if ((HDR->s_RedMask == 0xFF0000) && (HDR->s_GreenMask == 0xFF00) && (HDR->s_BlueMask == 0xFF))
            {
                if (i_UseMasks > 1)
                    return BMP_Decode32_8888(Output, DH);
                else
                    return BMP_Decode32_X888(Output, DH);
            }
        else if (BMP_DoMaskMap(&i_MaskMap, HDR, DH, i_UseMasks) == 0)
            return BMP_Decode32_MM(Output, DH, &i_MaskMap);
    }

    return BMP_Decode32_X888(Output, DH);
}

//------------------------------------------------------------------------------
// Main
//------------------------------------------------------------------------------

static EFI_STATUS EFIAPI BMP_DecodeBCH1(_T_GFX_Image * Output, void * Input, UINTN Size)
{
    _T_BMP_DH      i_DH;
    _T_BMP_BCH1   *i_HDR = (_T_BMP_BCH1 *)Input;

    memset(&i_DH, 0, sizeof(_T_BMP_DH));
    i_DH.s_Width = i_HDR->s_Width;
    i_DH.s_Height = i_HDR->s_Height;
    i_DH.s_Data = ((UINT8 *)Input) + i_HDR->s_DataOffset;
    i_DH.s_DataSize = Size - i_HDR->s_DataOffset;

    Output->s_Width = i_DH.s_Width;
    Output->s_Height = i_DH.s_Height;

    switch (i_HDR->s_BitCount)
    {
        case 1:
            return BMP_Decode1_BCH1(Output, i_HDR, &i_DH);
        case 4:
            return BMP_Decode4_BCH1(Output, i_HDR, &i_DH);
        case 8:
            return BMP_Decode8_BCH1(Output, i_HDR, &i_DH);
    }

    return EFI_UNSUPPORTED;
}

static EFI_STATUS EFIAPI BMP_DecodeBCH2(_T_GFX_Image * Output, void * Input, UINTN Size)
{
    _T_BMP_DH      i_DH;
    _T_BMP_BCH2L  *i_HDR = (_T_BMP_BCH2L *)Input;

    memset(&i_DH, 0, sizeof(_T_BMP_DH));
    i_DH.s_Width = i_HDR->s_Width;
    i_DH.s_Height = i_HDR->s_Height;
    i_DH.s_Data = ((UINT8 *)Input) + i_HDR->s_DataOffset;
    i_DH.s_DataSize = Size - i_HDR->s_DataOffset;

    Output->s_Width = i_DH.s_Width;
    Output->s_Height = i_DH.s_Height;

    switch (i_HDR->s_BitCount)
    {
        case 1:
            return BMP_Decode1_BCH2(Output, i_HDR, &i_DH);
        case 4:
            return BMP_Decode4_BCH2(Output, i_HDR, &i_DH);
        case 8:
            return BMP_Decode8_BCH2(Output, i_HDR, &i_DH);
        case 24:
            return BMP_Decode24_BCH2(Output, i_HDR, &i_DH);
    }

    return EFI_UNSUPPORTED;
}

static EFI_STATUS EFIAPI BMP_DecodeBIH(_T_GFX_Image * Output, void * Input, UINTN Size)
{
    _T_BMP_DH      i_DH;
    _T_BMP_BIH5   *i_HDR = (_T_BMP_BIH5 *)Input;

    memset(&i_DH, 0, sizeof(_T_BMP_DH));
    if (i_HDR->s_Height < 0)
        i_DH.s_Flags |= _D_BMP_DH_Flag_TopDown;
    i_DH.s_Width = ABS(i_HDR->s_Width);
    i_DH.s_Height = ABS(i_HDR->s_Height);
    i_DH.s_Data = ((UINT8 *)Input) + i_HDR->s_DataOffset;
    i_DH.s_DataSize = Size - i_HDR->s_DataOffset;

    Output->s_Width = i_DH.s_Width;
    Output->s_Height = i_DH.s_Height;

    switch (i_HDR->s_BitCount)
    {
        case 1:
            return BMP_Decode1_BIH(Output, i_HDR, &i_DH);
        case 2:
            return BMP_Decode2_BIH(Output, i_HDR, &i_DH);
        case 4:
            return BMP_Decode4_BIH(Output, i_HDR, &i_DH);
        case 8:
            return BMP_Decode8_BIH(Output, i_HDR, &i_DH);
        case 16:
            return BMP_Decode16_BIH(Output, i_HDR, &i_DH);
        case 24:
            return BMP_Decode24_BIH(Output, i_HDR, &i_DH);
        case 32:
            return BMP_Decode32_BIH(Output, i_HDR, &i_DH);
    }

    return EFI_UNSUPPORTED;
}

//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_GFX_BMP_Decode(_T_GFX_Image * Output, void * Input, UINTN Size)
{
    _T_BMP_FHC *i_HDR = (_T_BMP_FHC *)Input;

    memset(Output, 0, sizeof(_T_GFX_Image));

    if (Size < sizeof(_T_BMP_FHC))
        return EFI_UNSUPPORTED;

    if (i_HDR->s_Signature != 0x4D42)
        return EFI_UNSUPPORTED;

    if ((Size < _D_BMP_HeadTotalSize(i_HDR)) || (i_HDR->s_FileSize > Size) ||
        (i_HDR->s_DataOffset > Size))
        return EFI_VOLUME_CORRUPTED;

    if (i_HDR->s_Size == _D_BMP_BCH1_BHSize)
        return BMP_DecodeBCH1(Output, Input, Size);
    else if ((i_HDR->s_Size == _D_BMP_BCH2S_BHSize) || (i_HDR->s_Size == _D_BMP_BCH2L_BHSize))
        return BMP_DecodeBCH2(Output, Input, Size);

    return BMP_DecodeBIH(Output, Input, Size);
}

//------------------------------------------------------------------------------
// Encode
//------------------------------------------------------------------------------

EFI_STATUS EFIAPI _F_GFX_BMP_Encode(void ** Output, UINTN * Size, _T_GFX_Image * Input, _T_MemAlloc FnAlloc)
{
    const UINTN         i_Width    = Input->s_Width;
    const UINTN         i_Height   = Input->s_Height;
    const UINTN         i_OLineLen = i_Width * 3;
    const UINTN         i_OLineSiz = ((i_OLineLen + 3) / 4) * 4;
    const UINTN         i_BSize    = i_OLineSiz * i_Height;
    const UINTN         i_FSize    = i_BSize + sizeof(_T_BMP_BIH1);
    _T_BMP_BIH1        *i_HDR;

    i_HDR = (FnAlloc != NULL) ? FnAlloc(i_FSize) : _F_AllocatePool(i_FSize);
    if (i_HDR == NULL)
        return EFI_OUT_OF_RESOURCES;

    *Output = i_HDR;
    *Size = i_FSize;

    memset(i_HDR, 0, i_FSize);
    i_HDR->s_Signature = 0x4D42;
    i_HDR->s_FileSize = (UINT32)i_FSize;
    i_HDR->s_DataOffset = sizeof(_T_BMP_BIH1);
    i_HDR->s_Size = _D_BMP_BIH1_BHSize;
    i_HDR->s_Width = (UINT32)i_Width;
    i_HDR->s_Height = (SINT32)i_Height;
    i_HDR->s_Planes = 1;
    i_HDR->s_BitCount = 24; // 24bit
    i_HDR->s_Compression = 0;
    i_HDR->s_ImageSize = (UINT32)i_BSize;
    i_HDR->s_XPixM = 11811; // 300dpi
    i_HDR->s_YPixM = 11811; // 300dpi

    UINT8 *i_IBuf  = (UINT8 *)Input->s_Buffer;
    UINT8 *i_OBufO = ((UINT8 *)i_HDR) + i_HDR->s_DataOffset;
    UINT8 *i_OBuf  = i_OBufO + (i_OLineSiz * (i_Height - 1));

    for (;;)
    {
        UINT8 *i_OLine = i_OBuf;
        UINT8 *i_OLineE = i_OLine + i_OLineLen - 3;

        for (;;)
        {
            *((UINT32 *)i_OLine) = *((UINT32 *)i_IBuf) & 0xFFFFFF;
            i_IBuf += sizeof(_T_GFX_RGBA8);

            i_OLine += 3;
            if (i_OLine >= i_OLineE)
            {
                i_OLine[0] = i_IBuf[0];
                i_OLine[1] = i_IBuf[1];
                i_OLine[2] = i_IBuf[2];
                i_IBuf += sizeof(_T_GFX_RGBA8);
                break;
            }
        }

        if (i_OBuf > i_OBufO)
            i_OBuf -= i_OLineSiz;
        else
            break;
    }

    return EFI_SUCCESS;
}

//------------------------------------------------------------------------------
