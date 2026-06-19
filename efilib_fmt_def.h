//------------------------------------------------------------------------------
// @file
// EFILIB - Format basic definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFILIB_FMT_DEF
#define _H_EFILIB_FMT_DEF
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define _D_FMT_TypeChar                0x01
#define _D_FMT_TypeStrA                0x02
#define _D_FMT_TypeStr                 0x03
#define _D_FMT_TypeSDec                0x04
#define _D_FMT_TypeUDec                0x05
#define _D_FMT_TypePtr                 0x06
#define _D_FMT_TypeHex                 0x07
#define _D_FMT_TypeGUID                0x08
#define _D_FMT_TypeTime                0x09
#define _D_FMT_TypeStatus              0x0A
#define _D_FMT_TypeDevicePath          0x0B

#define _D_FMT_StrFlag_Sign            (1     )
#define _D_FMT_StrFlag_Comma           (1 << 1)
#define _D_FMT_StrFlag_Cross           (1 << 2)
#define _D_FMT_StrFlag_LeftJustify     (1 << 3)
#define _D_FMT_StrFlag_WidthInArg      (1 << 4)
#define _D_FMT_StrFlag_PrecisionInArg  (1 << 5)

typedef struct _S_FMT_Str
{
    UINTN          s_Flags;
    UINTN          s_Width;
    UINTN          s_Precision;
    UCHAR8         s_Fill;
    UINT8          s_Type;
} _S_FMT_Str;

//------------------------------------------------------------------------------
#endif // _H_EFILIB_FMT_DEF
//------------------------------------------------------------------------------
