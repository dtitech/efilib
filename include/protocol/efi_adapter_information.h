//------------------------------------------------------------------------------
// @file
// EFI Adapter Information Protocol
// ADDED: UEFI 2.4
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_ADAPTER_INFORMATION_PROTOCOL
#define _H_EFI_ADAPTER_INFORMATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_ADAPTER_INFORMATION_PROTOCOL_GUID    { 0xE5DD1403, 0xD622, 0xC24E, { 0x84, 0x88, 0xC7, 0x1B, 0x17, 0xF5, 0xE8, 0x02 } }

#define EFI_ADAPTER_INFO_MEDIA_STATE_GUID        { 0xD7C74207, 0xA831, 0x4A26, { 0xB1, 0xF5, 0xD1, 0x93, 0x06, 0x5C, 0xE8, 0xB6 } }
#define EFI_ADAPTER_INFO_NETWORK_BOOT_GUID       { 0x1FBD2960, 0x4130, 0x41E5, { 0x94, 0xAC, 0xD2, 0xCF, 0x03, 0x7F, 0xB3, 0x7C } }
#define EFI_ADAPTER_INFO_SAN_MAC_ADDRESS_GUID    { 0x114DA5EF, 0x2CF1, 0x4E12, { 0x9B, 0xBB, 0xC4, 0x70, 0xB5, 0x52, 0x05, 0xD9 } }
#define EFI_ADAPTER_INFO_UNDI_IPV6_SUPPORT_GUID  { 0x4BD56BE3, 0x4975, 0x4D8A, { 0xA0, 0xAD, 0xC4, 0x91, 0x20, 0x4B, 0x5D, 0x4D } }
#define EFI_ADAPTER_INFO_MEDIA_TYPE_GUID         { 0x8484472F, 0x71EC, 0x411A, { 0xB3, 0x9C, 0x62, 0xCD, 0x94, 0xD9, 0x91, 0x6E } }
#define EFI_ADAPTER_INFO_CDAT_TYPE_GUID          { 0x77AF24D1, 0xB6F0, 0x42B9, { 0x83, 0xF5, 0x8F, 0xE6, 0xE8, 0x3E, 0xB6, 0xF0 } }

//------------------------------------------------------------------------------

typedef struct _EFI_ADAPTER_INFO_MEDIA_STATE {
    EFI_STATUS                    MediaState;
} EFI_ADAPTER_INFO_MEDIA_STATE;

typedef struct _EFI_ADAPTER_INFO_NETWORK_BOOT {
    BOOLEAN                       iSsciIpv4BootCapablity;
    BOOLEAN                       iScsiIpv6BootCapablity;
    BOOLEAN                       FCoeBootCapablity;
    BOOLEAN                       OffloadCapability;
    BOOLEAN                       iScsiMpioCapability;
    BOOLEAN                       iScsiIpv4Boot;
    BOOLEAN                       iScsiIpv6Boot;
    BOOLEAN                       FCoeBoot;
} EFI_ADAPTER_INFO_NETWORK_BOOT;

typedef struct _EFI_ADAPTER_INFO_SAN_MAC_ADDRESS {
    EFI_MAC_ADDRESS               SanMacAddress;
} EFI_ADAPTER_INFO_SAN_MAC_ADDRESS;

typedef struct _EFI_ADAPTER_INFO_UNDI_IPV6_SUPPORT {
    BOOLEAN                       Ipv6Support;
} EFI_ADAPTER_INFO_UNDI_IPV6_SUPPORT;

typedef struct _EFI_ADAPTER_INFO_MEDIA_TYPE {
    UINT8                         MediaType;
} EFI_ADAPTER_INFO_MEDIA_TYPE;

typedef struct _EFI_ADAPTER_INFO_CDAT_TYPE_TYPE {
    UINTN                         CdatSize;
    UINT8                         Cdat[];
} EFI_ADAPTER_INFO_CDAT_TYPE_TYPE;

struct _EFI_ADAPTER_INFORMATION_PROTOCOL;
typedef struct _EFI_ADAPTER_INFORMATION_PROTOCOL EFI_ADAPTER_INFORMATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_ADAPTER_INFO_GET_INFO)(IN EFI_ADAPTER_INFORMATION_PROTOCOL *This, IN EFI_GUID *InformationType, OUT VOID **InformationBlock, OUT UINTN *InformationBlockSize);
typedef EFI_STATUS (EFIAPI *EFI_ADAPTER_INFO_SET_INFO)(IN EFI_ADAPTER_INFORMATION_PROTOCOL *This, IN EFI_GUID *InformationType, IN VOID *InformationBlock, IN UINTN InformationBlockSize);
typedef EFI_STATUS (EFIAPI *EFI_ADAPTER_INFO_GET_SUPPORTED_TYPES)(IN EFI_ADAPTER_INFORMATION_PROTOCOL *This, OUT EFI_GUID **InfoTypesBuffer, OUT UINTN *InfoTypesBufferCount);

//------------------------------------------------------------------------------

struct _EFI_ADAPTER_INFORMATION_PROTOCOL {
    EFI_ADAPTER_INFO_GET_INFO                    GetInformation;
    EFI_ADAPTER_INFO_SET_INFO                    SetInformation;
    EFI_ADAPTER_INFO_GET_SUPPORTED_TYPES         GetSupportedTypes;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_ADAPTER_INFORMATION_PROTOCOL
//------------------------------------------------------------------------------
