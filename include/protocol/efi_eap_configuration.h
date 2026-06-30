//------------------------------------------------------------------------------
// @file
// EFI EAP Configuration Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_EAP_CONFIGURATION_PROTOCOL
#define _H_EFI_EAP_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_EAP_CONFIGURATION_PROTOCOL_GUID { 0xE5B58DBB, 0x7688, 0x44B4, { 0x97, 0xBF, 0x5F, 0x1D, 0x4B, 0x7C, 0xC8, 0xDB } }

// Make sure it not conflict with any real EapTypeXXX
#define EFI_EAP_TYPE_ATTRIBUTE         0

// EFI_EAP_TYPE
#define EFI_EAP_TYPE_ATTRIBUTE         0
#define EFI_EAP_TYPE_IDENTITY          1
#define EFI_EAP_TYPE_NOTIFICATION      2
#define EFI_EAP_TYPE_NAK               3
#define EFI_EAP_TYPE_MD5CHALLENGE      4
#define EFI_EAP_TYPE_OTP               5
#define EFI_EAP_TYPE_GTC               6
#define EFI_EAP_TYPE_EAPTLS            13
#define EFI_EAP_TYPE_EAPSIM            18
#define EFI_EAP_TYPE_TTLS              21
#define EFI_EAP_TYPE_PEAP              25
#define EFI_EAP_TYPE_MSCHAPV2          26
#define EFI_EAP_TYPE_EAP_EXTENSION     33

//------------------------------------------------------------------------------

typedef UINT8 EFI_EAP_TYPE;

typedef enum {
    // EFI_EAP_TYPE_ATTRIBUTE
    EfiEapConfigEapAuthMethod,
    EfiEapConfigEapSupportedAuthMethod,
    // EapTypeIdentity
    EfiEapConfigIdentityString,
    // EapTypeEAPTLS/EapTypePEAP
    EfiEapConfigEapTlsCACert,
    EfiEapConfigEapTlsClientCert,
    EfiEapConfigEapTlsClientPrivateKeyFile,
    EfiEapConfigEapTlsClientPrivateKeyFilePassword,
    // ASCII format, Volatile
    EfiEapConfigEapTlsCipherSuite,
    EfiEapConfigEapTlsSupportedCipherSuite,
    // EapTypeMSChapV2
    EfiEapConfigEapMSChapV2Password,                  // UNICODE format, Volatile
    // EapTypePEAP
    EfiEapConfigEap2ndAuthMethod,
    // More...
} EFI_EAP_CONFIG_DATA_TYPE;

struct _EFI_EAP_CONFIGURATION_PROTOCOL;
typedef struct _EFI_EAP_CONFIGURATION_PROTOCOL EFI_EAP_CONFIGURATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_EAP_CONFIGURATION_SET_DATA)(IN EFI_EAP_CONFIGURATION_PROTOCOL *This, IN EFI_EAP_TYPE EapType, IN EFI_EAP_CONFIG_DATA_TYPE DataType, IN VOID *Data, IN UINTN DataSize);
typedef EFI_STATUS (EFIAPI *EFI_EAP_CONFIGURATION_GET_DATA)(IN EFI_EAP_CONFIGURATION_PROTOCOL *This, IN EFI_EAP_TYPE EapType, IN EFI_EAP_CONFIG_DATA_TYPE DataType, IN OUT VOID *Data, IN OUT UINTN *DataSize);

//------------------------------------------------------------------------------

typedef struct _EFI_EAP_CONFIGURATION_PROTOCOL {
    EFI_EAP_CONFIGURATION_SET_DATA          SetData;
    EFI_EAP_CONFIGURATION_GET_DATA          GetData;
} EFI_EAP_CONFIGURATION_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_EAP_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
