//------------------------------------------------------------------------------
// @file
// EFI PKCS7 Verify Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PKCS7_VERIFY_PROTOCOL
#define _H_EFI_PKCS7_VERIFY_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_win_certificate.h>
//------------------------------------------------------------------------------

#define EFI_PKCS7_VERIFY_PROTOCOL_GUID { 0x47889FB2, 0xD671, 0x4FAB, { 0xA0, 0xCA, 0xDF, 0x0E, 0x44, 0xDF, 0x70, 0xD6 } }

//------------------------------------------------------------------------------

struct _EFI_PKCS7_VERIFY_PROTOCOL;
typedef struct _EFI_PKCS7_VERIFY_PROTOCOL EFI_PKCS7_VERIFY_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_PKCS7_VERIFY_BUFFER)(IN EFI_PKCS7_VERIFY_PROTOCOL *This, IN VOID *SignedData, IN UINTN SignedDataSize, IN VOID *InData OPTIONAL, IN UINTN InDataSize, IN EFI_SIGNATURE_LIST **AllowedDb, IN EFI_SIGNATURE_LIST **RevokedDb OPTIONAL, IN EFI_SIGNATURE_LIST **TimeStampDb OPTIONAL, OUT VOID *Content OPTIONAL, IN OUT UINTN *ContentSize);
typedef EFI_STATUS (EFIAPI *EFI_PKCS7_VERIFY_SIGNATURE)(IN EFI_PKCS7_VERIFY_PROTOCOL *This, IN VOID *Signature, IN UINTN SignatureSize, IN VOID *InHash, IN UINTN InHashSize, IN EFI_SIGNATURE_LIST **AllowedDb, IN EFI_SIGNATURE_LIST **RevokedDb OPTIONAL, IN EFI_SIGNATURE_LIST **TimeStampDb OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_PKCS7_VERIFY_PROTOCOL {
    EFI_PKCS7_VERIFY_BUFFER           *VerifyBuffer;
    EFI_PKCS7_VERIFY_SIGNATURE        *VerifySignature;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PKCS7_VERIFY_PROTOCOL
//------------------------------------------------------------------------------
