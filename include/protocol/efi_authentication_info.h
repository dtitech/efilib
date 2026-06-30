//------------------------------------------------------------------------------
// @file
// EFI Authentication Info Protocol
// ADDED: UEFI 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_AUTHENTICATION_INFO_PROTOCOL
#define _H_EFI_AUTHENTICATION_INFO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_AUTHENTICATION_INFO_PROTOCOL_GUID    { 0x7671D9D0, 0x53DB, 0x4173, { 0xAA, 0x69, 0x23, 0x27, 0xF2, 0x1F, 0x0B, 0xC7 } }

#define EFI_AUTHENTICATION_CHAP_RADIUS_GUID      { 0xD6062B50, 0x15CA, 0x11DA, { 0x92, 0x19, 0x00, 0x10, 0x83, 0xFF, 0xCA, 0x4D } }
#define EFI_AUTHENTICATION_CHAP_LOCAL_GUID       { 0xC280C73E, 0x15CA, 0x11DA, { 0xB0, 0xCA, 0x00, 0x10, 0x83, 0xFF, 0xCA, 0x4D } }

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_AUTH_NODE_HEADER {
    EFI_GUID                 Guid;
    UINT16                   Length;
} EFI_AUTH_NODE_HEADER;

typedef struct _EFI_AUTH_CHAR8_NODE {
    UINT16                   Length;
    CHAR8                    String[];
} EFI_AUTH_CHAR8_NODE;

typedef struct _EFI_CHAP_RADIUS_AUTH_NODE {
    EFI_AUTH_NODE_HEADER     Header;
    EFI_IP_ADDRESS           RadiusIpAddr;
    UINT16                   Reserved;
    EFI_IP_ADDRESS           NasIpAddr;
    EFI_AUTH_CHAR8_NODE      NasSecret;
//  EFI_AUTH_CHAR8_NODE      ChapSecret;
//  EFI_AUTH_CHAR8_NODE      ChapName;
//  EFI_AUTH_CHAR8_NODE      ReverseChapName;
//  EFI_AUTH_CHAR8_NODE      ReverseChapSecret;
} EFI_CHAP_RADIUS_AUTH_NODE;

typedef struct _EFI_CHAP_LOCAL_AUTH_NODE {
    EFI_AUTH_NODE_HEADER     Header;
    UINT16                   Reserved;
    EFI_AUTH_CHAR8_NODE      UserSecret;
//  EFI_AUTH_CHAR8_NODE      UserName;
//  EFI_AUTH_CHAR8_NODE      ChapSecret;
//  EFI_AUTH_CHAR8_NODE      ChapName;
//  EFI_AUTH_CHAR8_NODE      ReverseChapName;
//  EFI_AUTH_CHAR8_NODE      ReverseChapSecret;
} EFI_CHAP_LOCAL_AUTH_NODE;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------

struct _EFI_AUTHENTICATION_INFO_PROTOCOL;
typedef struct _EFI_AUTHENTICATION_INFO_PROTOCOL EFI_AUTHENTICATION_INFO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_AUTHENTICATION_INFO_PROTOCOL_GET)(IN EFI_AUTHENTICATION_INFO_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, OUT VOID **Buffer);
typedef EFI_STATUS (EFIAPI *EFI_AUTHENTICATION_INFO_PROTOCOL_SET)(IN EFI_AUTHENTICATION_INFO_PROTOCOL **This, IN EFI_HANDLE *ControllerHandle, IN VOID **Buffer);

//------------------------------------------------------------------------------

struct _EFI_AUTHENTICATION_INFO_PROTOCOL {
    EFI_AUTHENTICATION_INFO_PROTOCOL_GET         Get;
    EFI_AUTHENTICATION_INFO_PROTOCOL_SET         Set;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_AUTHENTICATION_INFO_PROTOCOL
//------------------------------------------------------------------------------
