//------------------------------------------------------------------------------
// @file
// EFI ISA HC Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ISA_HC_PROTOCOL
#define _H_EFI_ISA_HC_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ISA_HC_PROTOCOL_GUID       { 0xBCDAF080, 0x1BDE, 0x4E22, { 0xAE, 0x6A, 0x43, 0x54, 0x1E, 0x12, 0x8E, 0xC4 } }

//------------------------------------------------------------------------------

struct _EFI_ISA_HC_PROTOCOL;
typedef struct _EFI_ISA_HC_PROTOCOL EFI_ISA_HC_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ISA_HC_OPEN_IO)(IN CONST EFI_ISA_HC_PROTOCOL *This, IN UINT16 IoAddress, IN UINT16 IoLength, OUT UINT64 *IoApertureHandle);
typedef EFI_STATUS (EFIAPI *EFI_ISA_HC_CLOSE_IO)(IN CONST EFI_ISA_HC_PROTOCOL *This, IN UINT64 IoApertureHandle);

//------------------------------------------------------------------------------

struct _EFI_ISA_HC_PROTOCOL {
    UINT32                   Version;
    EFI_ISA_HC_OPEN_IO       OpenIoAperture;
    EFI_ISA_HC_CLOSE_IO      CloseIoAperture;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_ISA_HC_PROTOCOL
//------------------------------------------------------------------------------
