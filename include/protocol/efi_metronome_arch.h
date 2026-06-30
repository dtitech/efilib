//------------------------------------------------------------------------------
// @file
// EFI Metronome Arch Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_METRONOME_ARCH_PROTOCOL
#define _H_EFI_METRONOME_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_METRONOME_ARCH_PROTOCOL_GUID { 0x26BACCB2, 0x6F42, 0x11D4, { 0xBC, 0xE7, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81} }

//------------------------------------------------------------------------------

struct _EFI_METRONOME_ARCH_PROTOCOL;
typedef struct _EFI_METRONOME_ARCH_PROTOCOL EFI_METRONOME_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_METRONOME_WAIT_FOR_TICK)(IN CONST EFI_METRONOME_ARCH_PROTOCOL *This, IN UINT32 TickNumber);

//------------------------------------------------------------------------------

struct _EFI_METRONOME_ARCH_PROTOCOL {
    EFI_METRONOME_WAIT_FOR_TICK   WaitForTick;
    UINT32                        TickPeriod;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_METRONOME_ARCH_PROTOCOL
//------------------------------------------------------------------------------
