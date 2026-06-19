//------------------------------------------------------------------------------
// @file
// EDID Definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_STD_EDID
#define _H_STD_EDID
//------------------------------------------------------------------------------
#include <efi_platform.h>
//------------------------------------------------------------------------------

#define EDID_DescType_SerialNum     0xFF // Monitor serial number
#define EDID_DescType_UnspecText    0xFE // Unspecified text
#define EDID_DescType_MonRangeLim   0xFD // Monitor range limits
#define EDID_DescType_Name          0xFC // Monitor name
#define EDID_DescType_AddWPData     0xFB // Additional white point data
#define EDID_DescType_AddStdTim     0xFA // Additional standard timing identifiers
#define EDID_DescType_DCM           0xF9 // Display Color Management
#define EDID_DescType_CVT           0xF8 // CVT 3-Byte Timing Codes
#define EDID_DescType_AddStdTim3    0xF7 // Additional standard timing 3
#define EDID_DescType_Dummy         0x10 // Dummy

//------------------------------------------------------------------------------

#pragma pack(push,1)
// Basic Display - Video In - Analog
typedef struct _EDID_VideoInAn // 1 byte
{
    UINT8          VSyncSerrated:1;    // VSync pulse must be serrated when composite or sync-on-green is used
    UINT8          SyncToGreen:1;      // Sync on green supported
    UINT8          CompSync:1;         // Composite sync (on HSync) supported
    UINT8          SepSync:1;          // Separate sync supported
    UINT8          BlankToBlack:1;     // Blank-to-black setup (pedestal) expected
    UINT8          WSLevels:2;         // Video white and sync levels, relative to blank
    UINT8          Digital:1;          // 0 = Analog
} EDID_VideoInAn;

// Basic Display - Video In - Digital
typedef struct _EDID_VideoInDi // 1 byte
{
    UINT8          Interface:4;        // Video interface
    UINT8          BitDepth:3;         // Bit depth
    UINT8          Digital:1;          // 1 = Digital
} EDID_VideoInDi;

// Basic display parameters
typedef struct _EDID_BasicDisplay // 5 bytes
{
    union {
        EDID_VideoInAn  Analog;
        EDID_VideoInDi  Digital;
    };
    UINT8          HScreenSize;        // Horizontal screen size, in centimetres (range 1–255)
    UINT8          VScreenSize;        // Vertical screen size, in centimetres
    UINT8          Gamma;              // Display gamma, factory default
    UINT8          FB_ContTimings:1;   // Continuous timings with GTF or CVT
    UINT8          FB_PrefTiming:1;    // Preferred timing mode specified in descriptor block 1
    UINT8          FB_StdsRGB:1;       // Standard sRGB colour space
    UINT8          FB_DisplayType:2;   // Display type
    UINT8          FB_DPMS_ActOff:1;   // DPMS active-off supported
    UINT8          FB_DPMS_Suspend:1;  // DPMS suspend supported
    UINT8          FB_DPMS_Standby:1;  // DPMS standby supported
} EDID_BasicDisplay;

// Chromaticity coordinates
typedef struct _EDID_ChromaCoords // 10 bytes
{
    UINT16         WhiteYLs:2;         // White y value least-significant 2 bits
    UINT16         WhiteXLs:2;         // White x value least-significant 2 bits
    UINT16         BlueYLs:2;          // Blue y value least-significant 2 bits
    UINT16         BlueXLs:2;          // Blue x value least-significant 2 bits
    UINT16         GreenYLs:2;         // Green y value least-significant 2 bits
    UINT16         GreenXLs:2;         // Green x value least-significant 2 bits
    UINT16         RedYLs:2;           // Red y value least-significant 2 bits
    UINT16         RedXLs:2;           // Red x value least-significant 2 bits
    UINT8          RedXMs;             // Red x value most significant 8 bits
    UINT8          RedYMs;             // Red y value most significant 8 bits
    UINT8          GreenXMs;           // Green x value most significant 8 bits
    UINT8          GreenYMs;           // Green y value most significant 8 bits
    UINT8          BlueXMs;            // Blue x value most significant 8 bits
    UINT8          BlueYMs;            // Blue y value most significant 8 bits
    UINT8          WhitePointX;        // Default white point x value most significant 8 bits
    UINT8          WhitePointY;        // Default white point y value most significant 8 bits
} EDID_ChromaCoords;

// Standard timing information
typedef struct _EDID_StdTiming // 2 bytes
{
    UINT8          XRes;               // X resolution, 00 = reserved; otherwise, (datavalue + 31) × 8 (256–2288 pixels)
    UINT8          VFreq:4;            // Vertical frequency, datavalue + 60 (60–123 Hz)
    UINT8          AspectRatio:4;      // Image aspect ratio (1:1/16:10, 4:3, 5:4, 16:9)
} EDID_StdTiming;

// Descriptor Header
typedef struct _EDID_DescData
{
    UINT16         Prefix;
    UINT8          Reserved0;
    UINT8          Type;
    UINT8          Reserved1;
    UINT8          Data[13];
} EDID_DescData;

// Detailed Timing Descriptor (when s_PixelClock is non zero)
typedef struct _EDID_DescDetTiming // 18 bytes
{
    UINT16         PixelClock;              // Pixel clock in 10 kHz units (0.01–655.35 MHz, little-endian)
    UINT8          HActPixLs;               // Horizontal active pixels 8 lsbits (0–255)
    UINT8          HBlankPixLs;             // Horizontal blanking pixels 8 lsbits (0–255) End of active to start of next active.
    UINT8          HBlankPixMs:4;           // Horizontal blanking pixels 4 msbits (0–15)
    UINT8          HActPixMs:4;             // Horizontal active pixels 4 msbits (0–15)
    UINT8          VActLnLs;                // Vertical active lines 8 lsbits (0–255)
    UINT8          VBlankLnNs;              // Vertical blanking lines 8 lsbits (0–255)
    UINT8          VBlankPixMs:4;           // Vertical blanking lines 4 msbits (0–15)
    UINT8          VActPixMs:4;             // Vertical active lines 4 msbits (0–15)
    UINT8          HFrontPorchLs;           // Horizontal front porch (sync offset) pixels 8 lsbits (0–255) From blanking start
    UINT8          HSyncPWPixLs;            // Horizontal sync pulse width pixels 8 lsbits (0–255)
    UINT8          VSyncPWLnLs:4;           // Vertical sync pulse width lines 4 lsbits (0–15)
    UINT8          VFrontPorchLnLs:4;       // Vertical front porch (sync offset) lines 4 lsbits (0–15)
    UINT8          VSyncPWLnMs:2;           // Vertical sync pulse width lines 2 msbits (0–3)
    UINT8          VFrontPorchLnMs:2;       // Vertical front porch (sync offset) lines 2 msbits (0–3)
    UINT8          HSyncPWPixMs:2;          // Horizontal sync pulse width pixels 2 msbits (0–3)
    UINT8          HFrontPorchMs:2;         // Horizontal front porch (sync offset) pixels 2 msbits (0–3)
    UINT8          HImageSizeLs;            // Horizontal image size, mm, 8 lsbits (0–255 mm, 161 in)
    UINT8          VImageSizeLs;            // Vertical image size, mm, 8 lsbits (0–255 mm, 161 in)
    UINT8          VImageSizeMs:4;          // Horizontal image size, mm, 4 msbits (0–15)
    UINT8          HImageSizeMs:4;          // Vertical image size, mm, 4 msbits (0–15)
    UINT8          HBorderPix;              // Horizontal border pixels (one side; total is twice this) (0–255)
    UINT8          VBorderPix;              // Vertical border lines (one side; total is twice this) (0–255)
    UINT8          FB_StereoM0:1;           // Stereo mode (combines with bits 6–5)
    UINT8          FB_Bit1:1;
    UINT8          FB_Bit2:1;
    UINT8          FB_Sync:2;               // Analog/Digital sync
    UINT8          FB_StereoM1:2;           // Stereo mode (combine bits 6–5 with bit 0)
    UINT8          FB_SiIntfT:1;            // Signal Interface Type (1 = interlaced)
} EDID_DescDetTiming;

// Descriptor Union
typedef union _EDID_Desc
{
    EDID_DescData       Data;
    EDID_DescDetTiming  DetTiming;
} EDID_Desc;

// EDID Structure, version 1.4
typedef struct _EDID_Header // 128 bytes
{
    UINT64              Signature;          // Fixed header pattern: 00 FF FF FF FF FF FF 00
    UINT16              ManufID;            // Manufacturer ID
    UINT16              ProductCode;        // Manufacturer product code
    UINT32              SerialNo;           // Serial number
    UINT8               ManufWeek;          // Week of manufacture
    UINT8               ManufYear;          // Year of manufacture
    UINT8               Version[2];         // EDID version
    EDID_BasicDisplay   BasicDisplay;       // Basic display parameters
    EDID_ChromaCoords   ChromaCoords;       // Chromaticity coordinates
    UINT8               EstTimings[3];      // Established timing bitmap
    EDID_StdTiming      StdTiming[8];       // Standard timings
    EDID_Desc           Desc[4];            // Descriptors
    UINT8               ExtBlocksCount;     // Extension flag
    UINT8               CheckSum;           // Checksum
} EDID_Header;
#pragma pack(pop)

//------------------------------------------------------------------------------
#endif // _H_STD_EDID
//------------------------------------------------------------------------------
