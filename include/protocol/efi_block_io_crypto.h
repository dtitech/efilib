//------------------------------------------------------------------------------
// @file
// EFI Block IO Crypto Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BLOCK_IO_CRYPTO_PROTOCOL
#define _H_EFI_BLOCK_IO_CRYPTO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//#include <protocol/efi_block_io.h>
//------------------------------------------------------------------------------

#define EFI_BLOCK_IO_CRYPTO_PROTOCOL_GUID        { 0xA00490BA, 0x3F1A, 0x4B4C, { 0xAB, 0x90, 0x4F, 0xA9, 0x97, 0x26, 0xA1, 0xE8 } }

#define EFI_BLOCK_IO_CRYPTO_ALGO_GUID_AES_XTS    { 0x2F87BA6A, 0x5C04, 0x4385, { 0xA7, 0x80, 0xF3, 0xBF, 0x78, 0xA9, 0x7B, 0xEC } }
#define EFI_BLOCK_IO_CRYPTO_ALGO_GUID_AES_CBC_MICROSOFT_BITLOCKER {0x689E4C62, 0x70BF, 0x4CF3, { 0x88, 0xBB, 0x33, 0xB3, 0x18, 0x26, 0x86, 0x70 } }

#define EFI_BLOCK_IO_CRYPTO_INDEX_ANY  0xFFFFFFFFFFFFFFFF

//------------------------------------------------------------------------------

typedef struct _EFI_BLOCK_IO_CRYPTO_CAPABILITY {
    EFI_GUID                           Algorithm;
    UINT64                             KeySize;
    UINT64                             CryptoBlockSizeBitMask;
} EFI_BLOCK_IO_CRYPTO_CAPABILITY;

typedef struct _EFI_BLOCK_IO_CRYPTO_IV_INPUT {
  UINT64                               InputSize;
} EFI_BLOCK_IO_CRYPTO_IV_INPUT;

typedef struct _EFI_BLOCK_IO_CRYPTO_IV_INPUT_AES_XTS {
    EFI_BLOCK_IO_CRYPTO_IV_INPUT       Header;
    UINT64                             CryptoBlockNumber;
    UINT64                             CryptoBlockByteSize;
} EFI_BLOCK_IO_CRYPTO_IV_INPUT_AES_XTS;

typedef struct _EFI_BLOCK_IO_CRYPTO_IV_INPUT_AES_CBC_MICROSOFT_BITLOCKER {
    EFI_BLOCK_IO_CRYPTO_IV_INPUT       Header;
    UINT64                             CryptoBlockByteOffset;
    UINT64                             CryptoBlockByteSize;
} EFI_BLOCK_IO_CRYPTO_IV_INPUT_AES_CBC_MICROSOFT_BITLOCKER;

typedef struct _EFI_BLOCK_IO_CRYPTO_CAPABILITIES {
    BOOLEAN                            Supported;
    UINT64                             KeyCount;
    UINT64                             CapabilityCount;
    EFI_BLOCK_IO_CRYPTO_CAPABILITY     Capabilities[0];
} EFI_BLOCK_IO_CRYPTO_CAPABILITIES;

typedef struct _EFI_BLOCK_IO_CRYPTO_CONFIGURATION_TABLE_ENTRY {
    UINT64                             Index;
    EFI_GUID                           KeyOwnerGuid;
    EFI_BLOCK_IO_CRYPTO_CAPABILITY     Capability;
    VOID                              *CryptoKey;
} EFI_BLOCK_IO_CRYPTO_CONFIGURATION_TABLE_ENTRY;

typedef struct _EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY {
    UINT64                             Index;
    EFI_GUID                           KeyOwnerGuid;
    EFI_BLOCK_IO_CRYPTO_CAPABILITY     Capability;
} EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY;

typedef struct {
    EFI_EVENT                          Event;
    EFI_STATUS                         TransactionStatus;
} EFI_BLOCK_IO_CRYPTO_TOKEN;

//------------------------------------------------------------------------------

struct _EFI_BLOCK_IO_CRYPTO_PROTOCOL;
typedef struct _EFI_BLOCK_IO_CRYPTO_PROTOCOL EFI_BLOCK_IO_CRYPTO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_RESET)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, IN BOOLEAN ExtendedVerification);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_GET_CAPABILITIES)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, OUT EFI_BLOCK_IO_CRYPTO_CAPABILITIES *Capabilities);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_SET_CONFIGURATION)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, IN UINT64 ConfigurationCount, IN EFI_BLOCK_IO_CRYPTO_CONFIGURATION_TABLE_ENTRY *ConfigurationTable, OUT EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY *ResultingTable OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_GET_CONFIGURATION)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, IN UINT64 StartIndex, IN UINT64 ConfigurationCount, IN EFI_GUID *KeyOwnerGuid OPTIONAL, OUT EFI_BLOCK_IO_CRYPTO_RESPONSE_CONFIGURATION_ENTRY *ConfigurationTable);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_READ_DEVICE_EXTENDED)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, IN UINT32 MediaId, IN EFI_LBA LBA, IN OUT EFI_BLOCK_IO_CRYPTO_TOKEN *Token, IN UINT64 BufferSize, OUT VOID *Buffer, IN UINT64 *Index OPTIONAL, IN VOID *CryptoIvInput OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_WRITE_DEVICE_EXTENDED)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, IN UINT32 MediaId, IN EFI_LBA LBA, IN OUT EFI_BLOCK_IO_CRYPTO_TOKEN *Token, IN UINT64 BufferSize, IN VOID *Buffer, IN UINT64 *Index OPTIONAL, IN VOID *CryptoIvInput OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_BLOCK_IO_CRYPTO_FLUSH)(IN EFI_BLOCK_IO_CRYPTO_PROTOCOL *This, IN OUT EFI_BLOCK_IO_CRYPTO_TOKEN *Token);

//------------------------------------------------------------------------------

struct _EFI_BLOCK_IO_CRYPTO_PROTOCOL {
    EFI_BLOCK_IO_MEDIA                          *Media;
    EFI_BLOCK_IO_CRYPTO_RESET                    Reset;
    EFI_BLOCK_IO_CRYPTO_GET_CAPABILITIES         GetCapabilities;
    EFI_BLOCK_IO_CRYPTO_SET_CONFIGURATION        SetConfiguration;
    EFI_BLOCK_IO_CRYPTO_GET_CONFIGURATION        GetConfiguration;
    EFI_BLOCK_IO_CRYPTO_READ_DEVICE_EXTENDED     ReadExtended;
    EFI_BLOCK_IO_CRYPTO_WRITE_DEVICE_EXTENDED    WriteExtended;
    EFI_BLOCK_IO_CRYPTO_FLUSH                    FlushBlocks;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BLOCK_IO_CRYPTO_PROTOCOL
//------------------------------------------------------------------------------
