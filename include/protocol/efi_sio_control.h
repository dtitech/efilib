//------------------------------------------------------------------------------
// @file
// EFI Super IO Control Protocol
// ADDED: PI 1.3
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SIO_CONTROL_PROTOCOL
#define _H_EFI_SIO_CONTROL_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SIO_CONTROL_PROTOCOL_GUID  { 0xB91978DF, 0x9FC1, 0x427D, { 0xBB, 0x05, 0x4C, 0x82, 0x84, 0x55, 0xCA, 0x27 } }

//------------------------------------------------------------------------------

struct _EFI_SIO_CONTROL_PROTOCOL;
typedef struct _EFI_SIO_CONTROL_PROTOCOL EFI_SIO_CONTROL_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SIO_CONTROL_ENABLE)(IN CONST EFI_SIO_CONTROL_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_SIO_CONTROL_DISABLE)(IN CONST EFI_SIO_CONTROL_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_SIO_CONTROL_PROTOCOL {
    UINT32                        Version;
    EFI_SIO_CONTROL_ENABLE        EnableDevice;
    EFI_SIO_CONTROL_DISABLE       DisableDevice;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SIO_CONTROL_PROTOCOL
//------------------------------------------------------------------------------
