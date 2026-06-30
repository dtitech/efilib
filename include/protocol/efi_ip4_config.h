//------------------------------------------------------------------------------
// @file
// EFI IPv4 Config Protocol
// ADDED: UEFI 2.0
// DEPRECATED: UEFI 2.5
// Replaced with EFI_IP4_CONFIG2_PROTOCOL
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IP4_CONFIG_PROTOCOL
#define _H_EFI_IP4_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_ip4.h>
//------------------------------------------------------------------------------

#define EFI_IP4_CONFIG_PROTOCOL_GUID   { 0x3B95AA31, 0x3793, 0x434B, { 0x86, 0x67, 0xC8, 0x07, 0x08, 0x92, 0xE0, 0x5E } }

//------------------------------------------------------------------------------

typedef struct _EFI_IP4_IPCONFIG_DATA {
    EFI_IPv4_ADDRESS         StationAddress;
    EFI_IPv4_ADDRESS         SubnetMask;
    UINT32                   RouteTableSize;
    EFI_IP4_ROUTE_TABLE     *RouteTable OPTIONAL;
} EFI_IP4_IPCONFIG_DATA;

struct _EFI_IP4_CONFIG_PROTOCOL;
typedef struct _EFI_IP4_CONFIG_PROTOCOL EFI_IP4_CONFIG_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG_START)(IN EFI_IP4_CONFIG_PROTOCOL *This, IN EFI_EVENT DoneEvent, IN EFI_EVENT ReconfigEvent);
typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG_STOP)(IN EFI_IP4_CONFIG_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG_GET_DATA)(IN EFI_IP4_CONFIG_PROTOCOL *This, IN OUT UINTN *IpConfigDataSize, OUT EFI_IP4_IPCONFIG_DATA *IpConfigData OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_IP4_CONFIG_PROTOCOL {
    EFI_IP4_CONFIG_START               Start;
    EFI_IP4_CONFIG_STOP                Stop;
    EFI_IP4_CONFIG_GET_DATA            GetData;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_IP4_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
