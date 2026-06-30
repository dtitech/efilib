//------------------------------------------------------------------------------
// @file
// EFI Smart Card Edge Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMART_CARD_EDGE_PROTOCOL
#define _H_EFI_SMART_CARD_EDGE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMART_CARD_EDGE_PROTOCOL_GUID   { 0xD317F29B, 0xA325, 0x4712, { 0x9B, 0xF1, 0xC6, 0x19, 0x54, 0xDC, 0x19, 0x8C } }

// RSASSA- PKCS#1-V1.5 padding method, for signature
#define EFI_PADDING_RSASSA_PKCS1V1P5_GUID   { 0x9317EC24, 0x7CB0, 0x4D0E, { 0x8B, 0x32, 0x2E, 0xD9, 0x20, 0x9C, 0xD8, 0xAF } }

// RSASSA-PSS padding method, for signature
#define EFI_PADDING_RSASSA_PSS_GUID         { 0x7B2349E0, 0x522D, 0x4F8E, { 0xB9, 0x27, 0x69, 0xD9, 0x7C, 0x9E, 0x79, 0x5F } }

// No padding, for decryption
#define EFI_PADDING_NONE_GUID               { 0x3629DDB1, 0x228C, 0x452E, { 0xB6, 0x16, 0x09, 0xED, 0x31, 0x6A, 0x97, 0x00 } }

// RSAES-PKCS#1-V1.5 padding, for decryption
#define EFI_PADDING_RSAES_PKCS1V1P5_GUID    { 0xE1C1D0A9, 0x40B1, 0x4632, { 0xBD, 0xCC, 0xD9, 0xD6, 0xE5, 0x29, 0x56, 0x31 } }

// RSAES-OAEP padding, for decryption
#define EFI_PADDING_RSAES_OAEP_GUID         { 0xC1E63AC4, 0xD0CF, 0x4CE6, { 0x83, 0x5B, 0xEE, 0xD0, 0xE6, 0xA8, 0xA4, 0x5B } }

// Maximum size for a Smart Card AID (Application IDentifier)
#define SCARD_AID_MAXSIZE                   0x0010

// Size of CSN (Card Serial Number)
#define SCARD_CSN_SIZE                      0x0010

//Current specification version 1.00
#define SMART_CARD_EDGE_PROTOCOL_VERSION_1  0x00000100

//Type of data elements in credentials list
#define SC_EDGE_TAG_HEADER                  0x0000 // value of tag field for header, the number of containers
#define SC_EDGE_TAG_CERT                    0x0001 // value of tag field for certificate
#define SC_EDGE_TAG_KEY_ID                  0x0002 // value of tag field for key index associated with certificate
#define SC_EDGE_TAG_KEY_TYPE                0x0003 // value of tag field for key type
#define SC_EDGE_TAG_KEY_SIZE                0x0004 // value of tag field for key size

//Length of L fields of TLV items
#define SC_EDGE_L_SIZE_HEADER               1 // size of L field for header
#define SC_EDGE_L_SIZE_CERT                 2 // size of L field for certificate (big endian)
#define SC_EDGE_L_SIZE_KEY_ID               1 // size of L field for key index
#define SC_EDGE_L_SIZE_KEY_TYPE             1 // size of L field for key type
#define SC_EDGE_L_SIZE_KEY_SIZE             2 // size of L field for key size (big endian)

//Some TLV items have a fixed value for L field
#define SC_EDGE_L_VALUE_HEADER              1 // value of L field for header
#define SC_EDGE_L_VALUE_KEY_ID              1 // value of L field for key index
#define SC_EDGE_L_VALUE_KEY_TYPE            1 // value of L field for key type
#define SC_EDGE_L_VALUE_KEY_SIZE            2 // value of L field for key size

//Possible values for key type
#define SC_EDGE_RSA_EXCHANGE                0x01 //RSA decryption
#define SC_EDGE_RSA_SIGNATURE               0x02 //RSA signature
#define SC_EDGE_ECDSA_256                   0x03 //ECDSA signature
#define SC_EDGE_ECDSA_384                   0x04 //ECDSA signature
#define SC_EDGE_ECDSA_521                   0x05 //ECDSA signature
#define SC_EDGE_ECDH_256                    0x06 //ECDH agreement
#define SC_EDGE_ECDH_384                    0x07 //ECDH agreement
#define SC_EDGE_ECDH_521                    0x08 //ECDH agreement

//------------------------------------------------------------------------------

typedef UINT8 SMART_CARD_AID[SCARD_AID_MAXSIZE];
typedef UINT8 SMART_CARD_CSN[SCARD_CSN_SIZE];

struct _EFI_SMART_CARD_EDGE_PROTOCOL;
typedef struct _EFI_SMART_CARD_EDGE_PROTOCOL EFI_SMART_CARD_EDGE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_GET_CONTEXT)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, OUT UINTN *NumberAidSupported, IN OUT UINTN *AidTableSize OPTIONAL, OUT SMART_CARD_AID *AidTable OPTIONAL, OUT UINTN *NumberSCPresent, IN OUT UINTN *CsnTableSize OPTIONAL, OUT SMART_CARD_CSN *CsnTable OPTIONAL, OUT UINT32 *VersionScEdgeProtocol OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_CONNECT)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, OUT EFI_HANDLE *SCardHandle, IN UINT8 *ScardCsn OPTIONAL, OUT UINT8 *ScardAid OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_DISCONNECT)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_GET_CSN)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, OUT UINT8 Csn[SCARD_CSN_SIZE]);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_GET_READER_NAME)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN OUT UINTN *ReaderNameLength, OUT CHAR16 *ReaderName OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_VERIFY_PIN)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN INT32 PinSize, IN UINT8 *PinCode, OUT BOOLEAN *PinResult, OUT UINT32 *RemainingAttempts OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_GET_PIN_REMAINING)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, OUT UINT32 *RemainingAttempts);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_GET_DATA)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN EFI_GUID *DataId, IN OUT UINTN *DataSize, OUT VOID *Data OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_GET_CREDENTIAL)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN OUT UINTN *CredentialSize, OUT UINT8 *CredentialList OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_SIGN_DATA)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN UINTN KeyId, IN UINTN KeyType, IN EFI_GUID *HashAlgorithm, IN EFI_GUID *PaddingMethod, IN UINT8 *HashedData, OUT UINT8 *SignatureData);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_DECRYPT_DATA)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN UINTN KeyId, IN EFI_GUID *HashAlgorithm, IN EFI_GUID *PaddingMethod, IN UINTN EncryptedSize, IN UINT8 *EncryptedData, IN OUT UINTN *PlaintextSize, OUT UINT8 *PlaintextData);
typedef EFI_STATUS (EFIAPI *EFI_SMART_CARD_EDGE_BUILD_DH_AGREEMENT)(IN EFI_SMART_CARD_EDGE_PROTOCOL *This, IN EFI_HANDLE SCardHandle, IN UINTN KeyId, IN UINT8 *dataQx, IN UINT8 *dataQy, OUT UINT8 *DHAgreement);

//------------------------------------------------------------------------------

struct _EFI_SMART_CARD_EDGE_PROTOCOL {
    EFI_SMART_CARD_EDGE_GET_CONTEXT         GetContext;
    EFI_SMART_CARD_EDGE_CONNECT             Connect;
    EFI_SMART_CARD_EDGE_DISCONNECT          Disconnect;
    EFI_SMART_CARD_EDGE_GET_CSN             GetCsn;
    EFI_SMART_CARD_EDGE_GET_READER_NAME     GetReaderName;
    EFI_SMART_CARD_EDGE_VERIFY_PIN          VerifyPin;
    EFI_SMART_CARD_EDGE_GET_PIN_REMAINING   GetPinRemaining;
    EFI_SMART_CARD_EDGE_GET_DATA            GetData;
    EFI_SMART_CARD_EDGE_GET_CREDENTIAL      GetCredential;
    EFI_SMART_CARD_EDGE_SIGN_DATA           SignData;
    EFI_SMART_CARD_EDGE_DECRYPT_DATA        DecryptData;
    EFI_SMART_CARD_EDGE_BUILD_DH_AGREEMENT  BuildDHAgreement;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMART_CARD_EDGE_PROTOCOL
//------------------------------------------------------------------------------
