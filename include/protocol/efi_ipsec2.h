//------------------------------------------------------------------------------
// @file
// EFI IPSec2 Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IPSEC2_PROTOCOL
#define _H_EFI_IPSEC2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_ipsec.h>
//------------------------------------------------------------------------------

#define EFI_IPSEC2_PROTOCOL_GUID       { 0xA3979E64, 0xACE8, 0x4DDC, { 0xBC, 0x07, 0x4D, 0x66, 0xB8, 0xFD, 0x09, 0x77 } }

//------------------------------------------------------------------------------

struct _EFI_IPSEC2_PROTOCOL;
typedef struct _EFI_IPSEC2_PROTOCOL EFI_IPSEC2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IPSEC_PROCESSEXT)(IN EFI_IPSEC2_PROTOCOL *This, IN EFI_HANDLE NicHandle, IN UINT8 IpVer, IN OUT VOID *IpHead, IN OUT UINT8 *LastHead, IN OUT VOID **OptionsBuffer, IN OUT UINT32 *OptionsLength, IN OUT EFI_IPSEC_FRAGMENT_DATA **FragmentTable, IN OUT UINT32 *FragmentCount, IN EFI_IPSEC_TRAFFIC_DIR TrafficDirection, OUT EFI_EVENT *RecycleSignal);

//------------------------------------------------------------------------------

struct _EFI_IPSEC2_PROTOCOL {
    EFI_IPSEC_PROCESSEXT     ProcessExt;
    EFI_EVENT                DisabledEvent;
    BOOLEAN                  DisabledFlag;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_IPSEC2_PROTOCOL
//------------------------------------------------------------------------------
