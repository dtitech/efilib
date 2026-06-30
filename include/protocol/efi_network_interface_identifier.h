//------------------------------------------------------------------------------
// @file
// EFI Network Interface Identifier Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL
#define _H_EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

// New as of 2.1b
#define EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL_GUID_31  { 0x1ACED566, 0x76ED, 0x4218, { 0xBC, 0x81, 0x76, 0x7F, 0x1F, 0x97, 0x7A, 0x89 } }

// Deprecated as of 2.1b
#define EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL_GUID     { 0xE18541CD, 0xF755, 0x4F73, { 0x92, 0x8D, 0x64, 0x3C, 0x8A, 0x79, 0xB2, 0x29 } }

#define EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL_REVISION 0x00020000

//------------------------------------------------------------------------------

typedef enum _EFI_NETWORK_INTERFACE_TYPE {
    EfiNetworkInterfaceUndi = 1
} EFI_NETWORK_INTERFACE_TYPE;

//------------------------------------------------------------------------------

typedef struct {
    UINT64         Revision;
    UINT64         Id;
    UINT64         ImageAddr;
    UINT32         ImageSize;
    CHAR8          StringId[4];
    UINT8          Type;
    UINT8          MajorVer;
    UINT8          MinorVer;
    BOOLEAN        Ipv6Supported;
    UINT16         IfNum;
} EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_NETWORK_INTERFACE_IDENTIFIER_PROTOCOL
//------------------------------------------------------------------------------
