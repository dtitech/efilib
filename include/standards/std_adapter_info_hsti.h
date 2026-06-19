//------------------------------------------------------------------------------
// @file
// Adapter Info Platform Security
// Support for HSTI 1.1a specification, defined at
// Microsoft Hardware Security Testability Specification
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_STD_ADAPTER_INFO_PLATFORM_SECURITY
#define _H_STD_ADAPTER_INFO_PLATFORM_SECURITY
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define ADAPTER_INFO_PLATFORM_SECURITY_GUID { 0x6BE272C7, 0x1320, 0x4CCD, { 0x90, 0x17, 0xD4, 0x61, 0x2C, 0x01, 0x2B, 0x25 } }

#define PLATFORM_SECURITY_VERSION_VNEXTCS             0x00000003

#define PLATFORM_SECURITY_ROLE_PLATFORM_REFERENCE     0x00000001  // IHV
#define PLATFORM_SECURITY_ROLE_PLATFORM_IBV           0x00000002
#define PLATFORM_SECURITY_ROLE_IMPLEMENTOR_OEM        0x00000003 
#define PLATFORM_SECURITY_ROLE_IMPLEMENTOR_ODM        0x00000004 

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _ADAPTER_INFO_PLATFORM_SECURITY {
    UINT32    Version;
    UINT32    Role;
    CHAR16    ImplementationID[256];
    UINT32    SecurityFeaturesSize;
    // UINT8     SecurityFeaturesRequired[];     //Ignored for non-IHV
    // UINT8     SecurityFeaturesImplemented[];
    // UINT8     SecurityFeaturesVerified[];
    // CHAR16    ErrorString[];
} ADAPTER_INFO_PLATFORM_SECURITY;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------
#endif // _H_STD_ADAPTER_INFO_PLATFORM_SECURITY
//------------------------------------------------------------------------------
