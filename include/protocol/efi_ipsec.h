//------------------------------------------------------------------------------
// @file
// EFI IPSec Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IPSEC_PROTOCOL
#define _H_EFI_IPSEC_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_ipsec_config.h>
//------------------------------------------------------------------------------

#define EFI_IPSEC_PROTOCOL_GUID        { 0xDFB386F7, 0xE100, 0x43AD, { 0x9C, 0x9A, 0xED, 0x90, 0xD0, 0x8A, 0x5E, 0x12 } }

//------------------------------------------------------------------------------

typedef struct _EFI_IPSEC_FRAGMENT_DATA {
    UINT32                   FragmentLength;
    VOID                    *FragmentBuffer;
} EFI_IPSEC_FRAGMENT_DATA;

struct _EFI_IPSEC_PROTOCOL;
typedef struct _EFI_IPSEC_PROTOCOL EFI_IPSEC_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IPSEC_PROCESS)(IN EFI_IPSEC_PROTOCOL *This, IN EFI_HANDLE NicHandle, IN UINT8 IpVer, IN OUT VOID *IpHead, IN UINT8 *LastHead, IN VOID *OptionsBuffer, IN UINT32 OptionsLength, IN OUT EFI_IPSEC_FRAGMENT_DATA **FragmentTable, IN UINT32 *FragmentCount, IN EFI_IPSEC_TRAFFIC_DIR TrafficDirection, OUT EFI_EVENT *RecycleSignal);

//------------------------------------------------------------------------------

struct _EFI_IPSEC_PROTOCOL {
    EFI_IPSEC_PROCESS        Process;
    EFI_EVENT                DisabledEvent;
    BOOLEAN                  DisabledFlag;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_IPSEC_PROTOCOL
//------------------------------------------------------------------------------
