//------------------------------------------------------------------------------
// @file
// EFI Hash 2 Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HASH2_PROTOCOL
#define _H_EFI_HASH2_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_hash_algorithm.h>
//------------------------------------------------------------------------------

#define EFI_HASH2_PROTOCOL_GUID                  { 0x55B1D734, 0xC5E1, 0x49DB, { 0x96, 0x47, 0xB1, 0x6A, 0xFB, 0x0E, 0x30, 0x5B } }

#define EFI_HASH2_SERVICE_BINDING_PROTOCOL_GUID  { 0xDA836F8D, 0x217F, 0x4CA0, { 0x99, 0xC2, 0x1C, 0xA4, 0xE1, 0x60, 0x77, 0xEA } }

//------------------------------------------------------------------------------

typedef UINT8 EFI_MD5_HASH2[16];
typedef UINT8 EFI_SHA1_HASH2[20];
typedef UINT8 EFI_SHA224_HASH2[28];
typedef UINT8 EFI_SHA256_HASH2[32];
typedef UINT8 EFI_SHA384_HASH2[48];
typedef UINT8 EFI_SHA512_HASH2[64];

typedef union _EFI_HASH2_OUTPUT {
    EFI_MD5_HASH2            Md5Hash;
    EFI_SHA1_HASH2           Sha1Hash;
    EFI_SHA224_HASH2         Sha224Hash;
    EFI_SHA256_HASH2         Sha256Hash;
    EFI_SHA384_HASH2         Sha384Hash;
    EFI_SHA512_HASH2         Sha512Hash;
} EFI_HASH2_OUTPUT;

struct _EFI_HASH2_PROTOCOL;
typedef struct _EFI_HASH2_PROTOCOL EFI_HASH2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HASH2_GET_HASH_SIZE)(IN CONST EFI_HASH2_PROTOCOL *This, IN CONST EFI_GUID *HashAlgorithm, OUT UINTN *HashSize);
typedef EFI_STATUS (EFIAPI *EFI_HASH2_HASH)(IN CONST EFI_HASH2_PROTOCOL *This, IN CONST EFI_GUID *HashAlgorithm, IN CONST UINT8 *Message, IN UINTN MessageSize, IN OUT EFI_HASH2_OUTPUT *Hash);
typedef EFI_STATUS (EFIAPI *EFI_HASH2_HASH_INIT)(IN CONST EFI_HASH2_PROTOCOL *This, IN CONST EFI_GUID *HashAlgorithm);
typedef EFI_STATUS (EFIAPI *EFI_HASH2_HASH_UPDATE)(IN CONST EFI_HASH2_PROTOCOL *This, IN CONST UINT8 *Message, IN UINTN MessageSize);
typedef EFI_STATUS (EFIAPI *EFI_HASH2_HASH_FINAL)(IN CONST EFI_HASH2_PROTOCOL *This, IN OUT EFI_HASH2_OUTPUT *Hash);

//------------------------------------------------------------------------------

struct _EFI_HASH2_PROTOCOL {
    EFI_HASH2_GET_HASH_SIZE       GetHashSize;
    EFI_HASH2_HASH                Hash;
    EFI_HASH2_HASH_INIT           HashInit;
    EFI_HASH2_HASH_UPDATE         HashUpdate;
    EFI_HASH2_HASH_FINAL          HashFinal;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HASH2_PROTOCOL
//------------------------------------------------------------------------------
