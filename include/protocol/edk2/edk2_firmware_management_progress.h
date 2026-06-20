//------------------------------------------------------------------------------
// @file
// EDK2 Firmware Management Progress Protocol
//
// Copyright (c) 2018, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL
#define _H_EDK2_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_graphics_output.h>
//------------------------------------------------------------------------------

#define EDKII_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL_GUID   { 0x1849BDA2, 0x6952, 0x4E86, { 0xA1, 0xDB, 0x55, 0x9A, 0x3C, 0x47, 0x9D, 0xF1 } }

#define EDKII_FIRMWARE_MANAGEMENT_PROGRESS_STRUCT_VERSION  0x00000001

//------------------------------------------------------------------------------

struct _EDKII_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL;
typedef struct _EDKII_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL EDKII_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL;

//------------------------------------------------------------------------------

struct _EDKII_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL {
  UINT32                               Version;
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL_UNION  ProgressBarForegroundColor;
  UINTN                                WatchdogSeconds;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL
//------------------------------------------------------------------------------
