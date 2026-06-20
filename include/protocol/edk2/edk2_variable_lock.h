//------------------------------------------------------------------------------
// @file
// EDK2 Variable Lock Protocol
//
// Copyright (c) 2013 - 2018, Intel Corporation. All rights reserved.
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EDK2_VARIABLE_LOCK_PROTOCOL
#define _H_EDK2_VARIABLE_LOCK_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EDKII_VARIABLE_LOCK_PROTOCOL_GUID   { 0xCD3D0A05, 0x9E24, 0x437C, { 0xA8, 0x91, 0x1E, 0xE0, 0x53, 0xDB, 0x76, 0x38 } }

//------------------------------------------------------------------------------

struct _EDKII_VARIABLE_LOCK_PROTOCOL;
typedef struct _EDKII_VARIABLE_LOCK_PROTOCOL EDKII_VARIABLE_LOCK_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EDKII_VARIABLE_LOCK_PROTOCOL_REQUEST_TO_LOCK)(IN CONST EDKII_VARIABLE_LOCK_PROTOCOL *This, IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid);

//------------------------------------------------------------------------------

struct _EDKII_VARIABLE_LOCK_PROTOCOL {
    EDKII_VARIABLE_LOCK_PROTOCOL_REQUEST_TO_LOCK      RequestToLock;
};

//------------------------------------------------------------------------------
#endif // _H_EDK2_VARIABLE_LOCK_PROTOCOL
//------------------------------------------------------------------------------
