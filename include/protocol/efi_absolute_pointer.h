//------------------------------------------------------------------------------
// @file
// EFI Absolute Pointer Protocol
// ADDED: UEFI 2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ABSOLUTE_POINTER_PROTOCOL
#define _H_EFI_ABSOLUTE_POINTER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ABSOLUTE_POINTER_PROTOCOL_GUID  { 0x8D59D32B, 0xC655, 0x4AE9, { 0x9B, 0x15, 0xF2, 0x59, 0x04, 0x99, 0x2A, 0x43 } }

#define EFI_ABSP_SupportsAltActive          0x00000001 // If set, indicates this device supports an alternate button input.
#define EFI_ABSP_SupportsPressureAsZ        0x00000002 // If set, indicates this device returns pressure data in parameter CurrentZ.

#define EFI_ABSP_TouchActive                0x00000001 // This bit is set if the touch sensor is active
#define EFI_ABSP_AltActive                  0x00000002 // This bit is set if the alt sensor, such as pen-side button, is active.

//------------------------------------------------------------------------------

typedef struct _EFI_ABSOLUTE_POINTER_MODE {
    UINT64                                  AbsoluteMinX;
    UINT64                                  AbsoluteMinY;
    UINT64                                  AbsoluteMinZ;
    UINT64                                  AbsoluteMaxX;
    UINT64                                  AbsoluteMaxY;
    UINT64                                  AbsoluteMaxZ;
    UINT32                                  Attributes;
} EFI_ABSOLUTE_POINTER_MODE;

typedef struct _EFI_ABSOLUTE_POINTER_STATE {
    UINT64                                  CurrentX;
    UINT64                                  CurrentY;
    UINT64                                  CurrentZ;
    UINT32                                  ActiveButtons;
} EFI_ABSOLUTE_POINTER_STATE;

struct _EFI_ABSOLUTE_POINTER_PROTOCOL;
typedef struct _EFI_ABSOLUTE_POINTER_PROTOCOL EFI_ABSOLUTE_POINTER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ABSOLUTE_POINTER_RESET)(IN EFI_ABSOLUTE_POINTER_PROTOCOL *This, IN BOOLEAN ExtendedVerification);
typedef EFI_STATUS (EFIAPI *EFI_ABSOLUTE_POINTER_GET_STATE)(IN EFI_ABSOLUTE_POINTER_PROTOCOL *This, OUT EFI_ABSOLUTE_POINTER_STATE *State);

//------------------------------------------------------------------------------

struct _EFI_ABSOLUTE_POINTER_PROTOCOL {
    EFI_ABSOLUTE_POINTER_RESET              Reset;
    EFI_ABSOLUTE_POINTER_GET_STATE          GetState;
    EFI_EVENT                               WaitForInput;
    EFI_ABSOLUTE_POINTER_MODE              *Mode;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_ABSOLUTE_POINTER_PROTOCOL
//------------------------------------------------------------------------------
