//------------------------------------------------------------------------------
// @file
// EFI Legacy Interrupt Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_INTERRUPT_PROTOCOL
#define _H_EFI_LEGACY_INTERRUPT_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_INTERRUPT_PROTOCOL_GUID  { 0x31CE593D, 0x108A, 0x485D, { 0xAD, 0xB2, 0x78, 0xF2, 0x1F, 0x29, 0x66, 0xBE } }

//------------------------------------------------------------------------------

struct _EFI_LEGACY_INTERRUPT_PROTOCOL;
typedef struct _EFI_LEGACY_INTERRUPT_PROTOCOL EFI_LEGACY_INTERRUPT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_LEGACY_INTERRUPT_GET_NUMBER_PIRQS)(IN EFI_LEGACY_INTERRUPT_PROTOCOL *This, OUT UINT8 *NumberPirqs);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_INTERRUPT_GET_LOCATION)(IN EFI_LEGACY_INTERRUPT_PROTOCOL *This, OUT UINT8 *Bus, OUT UINT8 *Device, OUT UINT8 *Function);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_INTERRUPT_READ_PIRQ)(IN EFI_LEGACY_INTERRUPT_PROTOCOL *This, IN UINT8 PirqNumber, OUT UINT8 *PirqData);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_INTERRUPT_WRITE_PIRQ)(IN EFI_LEGACY_INTERRUPT_PROTOCOL *This, IN UINT8 PirqNumber, IN UINT8 PirqData);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_INTERRUPT_PROTOCOL {
    EFI_LEGACY_INTERRUPT_GET_NUMBER_PIRQS   GetNumberPirqs;
    EFI_LEGACY_INTERRUPT_GET_LOCATION       GetLocation;
    EFI_LEGACY_INTERRUPT_READ_PIRQ          ReadPirq;
    EFI_LEGACY_INTERRUPT_WRITE_PIRQ         WritePirq;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_INTERRUPT_PROTOCOL
//------------------------------------------------------------------------------
