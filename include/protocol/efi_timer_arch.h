//------------------------------------------------------------------------------
// @file
// EFI Timer Arch Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TIMER_ARCH_PROTOCOL
#define _H_EFI_TIMER_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_TIMER_ARCH_PROTOCOL_GUID   { 0x26BACCB3, 0x6F42, 0x11D4, { 0xBC, 0xE7, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 } }

//------------------------------------------------------------------------------

struct _EFI_TIMER_ARCH_PROTOCOL;
typedef struct _EFI_TIMER_ARCH_PROTOCOL EFI_TIMER_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_TIMER_NOTIFY)(IN UINT64 Time);

typedef EFI_STATUS (EFIAPI *EFI_TIMER_REGISTER_HANDLER)(IN CONST EFI_TIMER_ARCH_PROTOCOL *This, IN EFI_TIMER_NOTIFY NotifyFunction);
typedef EFI_STATUS (EFIAPI *EFI_TIMER_SET_TIMER_PERIOD)(IN CONST EFI_TIMER_ARCH_PROTOCOL *This, IN UINT64 TimerPeriod);
typedef EFI_STATUS (EFIAPI *EFI_TIMER_GET_TIMER_PERIOD)(IN CONST EFI_TIMER_ARCH_PROTOCOL *This, OUT UINT64 *TimerPeriod);
typedef EFI_STATUS (EFIAPI *EFI_TIMER_GENERATE_SOFT_INTERRUPT)(IN CONST EFI_TIMER_ARCH_PROTOCOL *This);

//------------------------------------------------------------------------------

struct _EFI_TIMER_ARCH_PROTOCOL {
    EFI_TIMER_REGISTER_HANDLER         RegisterHandler;
    EFI_TIMER_SET_TIMER_PERIOD         SetTimerPeriod;
    EFI_TIMER_GET_TIMER_PERIOD         GetTimerPeriod;
    EFI_TIMER_GENERATE_SOFT_INTERRUPT  GenerateSoftInterrupt;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_TIMER_ARCH_PROTOCOL
//------------------------------------------------------------------------------
