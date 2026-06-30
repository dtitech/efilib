//------------------------------------------------------------------------------
// @file
// EFI Transport Layer Security Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_TLS_PROTOCOL
#define _H_EFI_TLS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_TLS_PROTOCOL_GUID                    { 0x00CA959F, 0x6CFA, 0x4DB1, { 0x95, 0xBC, 0xE4, 0x6C, 0x47, 0x51, 0x43, 0x90 } }

#define EFI_TLS_SERVICE_BINDING_PROTOCOL_GUID    { 0x952CB795, 0xFF36, 0x48CF, { 0xA2, 0x49, 0x4D, 0xF4, 0x86, 0xD6, 0xAB, 0x8D } }

#define EFI_TLS_VERIFY_NONE                           0x0
#define EFI_TLS_VERIFY_PEER                           0x1
#define EFI_TLS_VERIFY_FAIL_IF_NO_PEER_CERT           0x2
#define EFI_TLS_VERIFY_CLIENT_ONCE                    0x4

#define EFI_TLS_VERIFY_FLAG_NONE                      0x00
#define EFI_TLS_VERIFY_FLAG_ALWAYS_CHECK_SUBJECT      0x01
#define EFI_TLS_VERIFY_FLAG_NO_WILDCARDS              0x02
#define EFI_TLS_VERIFY_FLAG_NO_PARTIAL_WILDCARDS      0x04
#define EFI_TLS_VERIFY_FLAG_MULTI_LABEL_WILDCARDS     0x08
#define EFI_TLS_VERIFY_FLAG_SINGLE_LABEL_SUBDOMAINS   0x10
#define EFI_TLS_VERIFY_FLAG_NEVER_CHECK_SUBJECT       0x20

#define MAX_TLS_SESSION_ID_LENGTH                     32

//------------------------------------------------------------------------------

typedef UINT8  EFI_TLS_COMPRESSION;
typedef UINT32 EFI_TLS_VERIFY;
typedef UINT32 EFI_TLS_VERIFY_HOST_FLAG;

typedef enum _EFI_TLS_SESSION_DATA_TYPE {
    EfiTlsVersion,                     // EFI_TLS_VERSION
    EfiTlsConnectionEnd,               // EFI_TLS_CONNECTION_END
    EfiTlsCipherList,                  // Array of EFI_TLS_CIPHER
    EfiTlsCompressionMethod,           // EFI_TLS_COMPRESSION
    EfiTlsExtensionData,               // EFI_TLS_EXTENSION
    EfiTlsVerifyMethod,                // EFI_TLS_VERIFY
    EfiTlsSessionID,                   // EFI_TLS_SESSION_ID
    EfiTlsSessionState,                // EFI_TLS_SESSION_STATE
    EfiTlsClientRandom,                // EFI_TLS_RANDOM
    EfiTlsServerRandom,                // EFI_TLS_RANDOM
    EfiTlsKeyMaterial,                 // EFI_TLS_MASTER_SECRET
    EfiTlsVerifyHost,                  // EFI_TLS_VERIFY_HOST
    EfiTlsSessionDataTypeMaximum
} EFI_TLS_SESSION_DATA_TYPE;

typedef enum _EFI_TLS_CONNECTION_END {
    EfiTlsClient,
    EfiTlsServer,
} EFI_TLS_CONNECTION_END;

typedef enum _EFI_TLS_SESSION_STATE {
    EfiTlsSessionNotStarted,
    EfiTlsSessionHandShaking,
    EfiTlsSessionDataTransferring,
    EfiTlsSessionClosing,
    EfiTlsSessionError,
    EfiTlsSessionStateMaximum
} EFI_TLS_SESSION_STATE;

typedef enum _EFI_TLS_CRYPT_MODE {
    EfiTlsEncrypt,
    EfiTlsDecrypt,
} EFI_TLS_CRYPT_MODE;

typedef struct _EFI_TLS_VERSION {
    UINT8                              Major;
    UINT8                              Minor;
} EFI_TLS_VERSION;

typedef struct _EFI_TLS_CIPHER {
    UINT8                              Data1;
    UINT8                              Data2;
} EFI_TLS_CIPHER;

typedef struct _EFI_TLS_EXTENSION {
    UINT16                             ExtensionType;
    UINT16                             Length;
    UINT8                              Data[];
} EFI_TLS_EXTENSION;

typedef struct _EFI_TLS_VERIFY_HOST {
    EFI_TLS_VERIFY_HOST_FLAG           Flags;
    CHAR8                             *HostName;
} EFI_TLS_VERIFY_HOST;

typedef struct _EFI_TLS_RANDOM {
    UINT32                             GmtUnixTime;
    UINT8                              RandomBytes[28];
} EFI_TLS_RANDOM;

typedef struct _EFI_TLS_MASTER_SECRET {
    UINT8                             *Data[48];
} EFI_TLS_MASTER_SECRET;

typedef struct _EFI_TLS_SESSION_ID {
    UINT16                             Length;
    UINT8                              Data[MAX_TLS_SESSION_ID_LENGTH];
} EFI_TLS_SESSION_ID;

typedef struct _EFI_TLS_FRAGMENT_DATA {
    UINT32                             FragmentLength;
    VOID                              *FragmentBuffer;
} EFI_TLS_FRAGMENT_DATA;

struct _EFI_TLS_PROTOCOL;
typedef struct _EFI_TLS_PROTOCOL EFI_TLS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_TLS_SET_SESSION_DATA)(IN EFI_TLS_PROTOCOL *This, IN EFI_TLS_SESSION_DATA_TYPE DataType, IN VOID *Data, IN UINTN DataSize);
typedef EFI_STATUS (EFIAPI *EFI_TLS_GET_SESSION_DATA)(IN EFI_TLS_PROTOCOL *This, IN EFI_TLS_SESSION_DATA_TYPE DataType, IN OUT VOID *Data OPTIONAL, IN OUT UINTN *DataSize);
typedef EFI_STATUS (EFIAPI *EFI_TLS_BUILD_RESPONSE_PACKET)(IN EFI_TLS_PROTOCOL *This, IN UINT8 *RequestBuffer OPTIONAL, IN UINTN RequestSize OPTIONAL, OUT UINT8 *Buffer OPTIONAL, IN OUT UINTN *BufferSize);
typedef EFI_STATUS (EFIAPI *EFI_TLS_PROCESS_PACKET)(IN EFI_TLS_PROTOCOL *This, IN OUT EFI_TLS_FRAGMENT_DATA **FragmentTable, IN UINT32 *FragmentCount, IN EFI_TLS_CRYPT_MODE CryptMode);

//------------------------------------------------------------------------------

struct _EFI_TLS_PROTOCOL {
    EFI_TLS_SET_SESSION_DATA           SetSessionData;
    EFI_TLS_GET_SESSION_DATA           GetSessionData;
    EFI_TLS_BUILD_RESPONSE_PACKET      BuildResponsePacket;
    EFI_TLS_PROCESS_PACKET             ProcessPacket;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_TLS_PROTOCOL
//------------------------------------------------------------------------------
