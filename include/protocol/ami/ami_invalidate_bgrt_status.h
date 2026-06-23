//------------------------------------------------------------------------------
// @file
// AMI Invalidate BGRT Status Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_AMI_INVALIDATE_BGRT_STATUS_PROTOCOL
#define _H_AMI_INVALIDATE_BGRT_STATUS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define AMI_INVALIDATE_BGRT_STATUS_PROTOCOL_GUID { 0x73905351, 0xEB4D, 0x4637, { 0xA8, 0x3B, 0xD1, 0xBF, 0x6C, 0x1C, 0x48, 0xEB } }

//------------------------------------------------------------------------------

struct _AMI_INVALIDATE_BGRT_STATUS_PROTOCOL;
typedef struct _AMI_INVALIDATE_BGRT_STATUS_PROTOCOL AMI_INVALIDATE_BGRT_STATUS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *AMI_INVALIDATE_BGRT_STATUS)(VOID);

//------------------------------------------------------------------------------
 
struct _AMI_INVALIDATE_BGRT_STATUS_PROTOCOL {
    AMI_INVALIDATE_BGRT_STATUS              InvalidateBgrtStatus;
};
 
//------------------------------------------------------------------------------
#endif // _H_AMI_INVALIDATE_BGRT_STATUS_PROTOCOL
//------------------------------------------------------------------------------
