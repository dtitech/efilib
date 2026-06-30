//------------------------------------------------------------------------------
// @file
// EFI Watchdog Timer Arch Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_WATCHDOG_TIMER_ARCH_PROTOCOL
#define _H_EFI_WATCHDOG_TIMER_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_WATCHDOG_TIMER_ARCH_PROTOCOL_GUID    { 0x665E3FF5, 0x46CC, 0x11D4, { 0x9A, 0x38, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }

//------------------------------------------------------------------------------

struct _EFI_WATCHDOG_TIMER_ARCH_PROTOCOL;
typedef struct _EFI_WATCHDOG_TIMER_ARCH_PROTOCOL EFI_WATCHDOG_TIMER_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *EFI_WATCHDOG_TIMER_NOTIFY)(IN UINT64 Time);

typedef EFI_STATUS (EFIAPI *EFI_WATCHDOG_TIMER_REGISTER_HANDLER)(IN CONST EFI_WATCHDOG_TIMER_ARCH_PROTOCOL *This, IN EFI_WATCHDOG_TIMER_NOTIFY NotifyFunction);
typedef EFI_STATUS (EFIAPI *EFI_WATCHDOG_TIMER_SET_TIMER_PERIOD)(IN CONST EFI_WATCHDOG_TIMER_ARCH_PROTOCOL *This, IN UINT64 TimerPeriod);
typedef EFI_STATUS (EFIAPI *EFI_WATCHDOG_TIMER_GET_TIMER_PERIOD)(IN CONST EFI_WATCHDOG_TIMER_ARCH_PROTOCOL *This, OUT UINT64 *TimerPeriod);

//------------------------------------------------------------------------------

struct _EFI_WATCHDOG_TIMER_ARCH_PROTOCOL {
    EFI_WATCHDOG_TIMER_REGISTER_HANDLER   RegisterHandler;
    EFI_WATCHDOG_TIMER_SET_TIMER_PERIOD   SetTimerPeriod;
    EFI_WATCHDOG_TIMER_GET_TIMER_PERIOD   GetTimerPeriod;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_WATCHDOG_TIMER_ARCH_PROTOCOL
//------------------------------------------------------------------------------
