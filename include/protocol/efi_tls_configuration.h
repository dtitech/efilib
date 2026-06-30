//------------------------------------------------------------------------------
// @file
// EFI Transport Layer Security Configuration Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TLS_CONFIGURATION_PROTOCOL
#define _H_EFI_TLS_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_TLS_CONFIGURATION_PROTOCOL_GUID { 0x1682FE44, 0xBD7A, 0x4407, { 0xB7, 0xC7, 0xDC, 0xA3, 0x7C, 0xA3, 0x92, 0x2D } }

//------------------------------------------------------------------------------

typedef enum _EFI_TLS_CONFIG_DATA_TYPE {
    EfiTlsConfigDataTypeHostPublicCert,          // DER/PEM binary X.509
    EfiTlsConfigDataTypeHostPrivateKey,          // PEM/PKCS#8 private key
    EfiTlsConfigDataTypeCACertificate,           // DER/PEM binary X.509
    EfiTlsConfigDataTypeCertRevocationList,      // DER CRL
    EfiTlsConfigDataTypeMaximum
} EFI_TLS_CONFIG_DATA_TYPE;

struct _EFI_TLS_CONFIGURATION_PROTOCOL;
typedef struct _EFI_TLS_CONFIGURATION_PROTOCOL EFI_TLS_CONFIGURATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_TLS_CONFIGURATION_SET_DATA)(IN EFI_TLS_CONFIGURATION_PROTOCOL *This, IN EFI_TLS_CONFIG_DATA_TYPE DataType, IN VOID *Data, IN UINTN DataSize);
typedef EFI_STATUS (EFIAPI *EFI_TLS_CONFIGURATION_GET_DATA)(IN EFI_TLS_CONFIGURATION_PROTOCOL *This, IN EFI_TLS_CONFIG_DATA_TYPE DataType, IN OUT VOID *Data OPTIONAL, IN OUT UINTN *DataSize);

//------------------------------------------------------------------------------

struct _EFI_TLS_CONFIGURATION_PROTOCOL {
    EFI_TLS_CONFIGURATION_SET_DATA          SetData;
    EFI_TLS_CONFIGURATION_GET_DATA          GetData;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_TLS_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
