//------------------------------------------------------------------------------
// @file
// EFI Hash Protocol
// ADDED: UEFI 2.0
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HASH_PROTOCOL
#define _H_EFI_HASH_PROTOCOL
//------------------------------------------------------------------------------
#include <guid/efi_hash_algorithm.h>
//------------------------------------------------------------------------------

#define EFI_HASH_PROTOCOL_GUID                   { 0xC5184932, 0xDBA5, 0x46DB, { 0xA5, 0xBA, 0xCC, 0x0B, 0xDA, 0x9C, 0x14, 0x35 } }

#define EFI_HASH_SERVICE_BINDING_PROTOCOL_GUID   { 0x42881C98, 0xA4F3, 0x44B0, { 0xA3, 0x9D, 0xDF, 0xA1, 0x86, 0x67, 0xD8, 0xCD } }

//------------------------------------------------------------------------------

typedef UINT8 EFI_MD5_HASH[16];
typedef UINT8 EFI_SHA1_HASH[20];
typedef UINT8 EFI_SHA224_HASH[28];
typedef UINT8 EFI_SHA256_HASH[32];
typedef UINT8 EFI_SHA384_HASH[48];
typedef UINT8 EFI_SHA512_HASH[64];

typedef union _EFI_HASH_OUTPUT {
    EFI_MD5_HASH            *Md5Hash;
    EFI_SHA1_HASH           *Sha1Hash;
    EFI_SHA224_HASH         *Sha224Hash;
    EFI_SHA256_HASH         *Sha256Hash;
    EFI_SHA384_HASH         *Sha384Hash;
    EFI_SHA512_HASH         *Sha512Hash;
} EFI_HASH_OUTPUT;

struct _EFI_HASH_PROTOCOL;
typedef struct _EFI_HASH_PROTOCOL EFI_HASH_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_HASH_GET_HASH_SIZE)(IN CONST EFI_HASH_PROTOCOL *This, IN CONST EFI_GUID *HashAlgorithm, OUT UINTN *HashSize);
typedef EFI_STATUS (EFIAPI *EFI_HASH_HASH)(IN CONST EFI_HASH_PROTOCOL *This, IN CONST EFI_GUID *HashAlgorithm, IN BOOLEAN Extend, IN CONST UINT8 *Message, IN UINT64 MessageSize, IN OUT EFI_HASH_OUTPUT *Hash);

//------------------------------------------------------------------------------

struct _EFI_HASH_PROTOCOL {
    EFI_HASH_GET_HASH_SIZE        GetHashSize;
    EFI_HASH_HASH                 Hash;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HASH_PROTOCOL
//------------------------------------------------------------------------------
