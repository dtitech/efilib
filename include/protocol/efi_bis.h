//------------------------------------------------------------------------------
// @file
// EFI Boot Integrity Services Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BIS_PROTOCOL
#define _H_EFI_BIS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_BIS_PROTOCOL_GUID                    { 0x0B64AAB0, 0x5429, 0x11D4, { 0x98, 0x16, 0x00, 0xA0, 0xC9, 0x1F, 0xAD, 0xCF } }

// X-Intel-BIS-ParameterSet
#define BOOT_OBJECT_AUTHORIZATION_PARMSET_GUID   { 0xEDD35E31, 0x07B9, 0x11D2, { 0x83, 0xA3, 0x00, 0xA0, 0xC9, 0x1F, 0xAD, 0xCF } }

#define BIS_VERSION_1                       1
#define BIS_CURRENT_VERSION_MAJOR           BIS_VERSION_1

#define BIS_GET_SIGINFO_COUNT(BisDataPtr)   ((BisDataPtr)->Length / sizeof(EFI_BIS_SIGNATURE_INFO))
#define BIS_GET_SIGINFO_ARRAY(BisDataPtr)   ((EFI_BIS_SIGNATURE_INFO*)(BisDataPtr)->Data)

#define BIS_ALG_DSA                         (41)             //CSSM_ALGID_DSA
#define BIS_ALG_RSA_MD5                     (42)             //CSSM_ALGID_MD5_WITH_RSA

#define BIS_CERT_ID_DSA                     BIS_ALG_DSA      //CSSM_ALGID_DSA
#define BIS_CERT_ID_RSA_MD5                 BIS_ALG_RSA_MD5  //CSSM_ALGID_MD5_WITH_RSA
#define BIS_CERT_ID_MASK                    (0xFF7F7FFF)

//------------------------------------------------------------------------------

typedef VOID *BIS_APPLICATION_HANDLE;
typedef UINT32 BIS_CERT_ID;
typedef UINT16 BIS_ALG_ID;

typedef struct _EFI_BIS_VERSION {
    UINT32                   Major;
    UINT32                   Minor;
} EFI_BIS_VERSION;

typedef struct _EFI_BIS_DATA {
    UINT32                   Length;
    UINT8                   *Data;
} EFI_BIS_DATA;

typedef struct _EFI_BIS_SIGNATURE_INFO {
    BIS_CERT_ID              CertificateID;
    BIS_ALG_ID               AlgorithmID;
    UINT16                   KeyLength;
} EFI_BIS_SIGNATURE_INFO;

struct _EFI_BIS_PROTOCOL;
typedef struct _EFI_BIS_PROTOCOL EFI_BIS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BIS_INITIALIZE)(IN EFI_BIS_PROTOCOL *This, OUT BIS_APPLICATION_HANDLE *AppHandle, IN OUT EFI_BIS_VERSION *InterfaceVersion, IN EFI_BIS_DATA *TargetAddress);
typedef EFI_STATUS (EFIAPI *EFI_BIS_SHUTDOWN)(IN BIS_APPLICATION_HANDLE AppHandle);
typedef EFI_STATUS (EFIAPI *EFI_BIS_FREE)(IN BIS_APPLICATION_HANDLE AppHandle, IN EFI_BIS_DATA *ToFree);
typedef EFI_STATUS (EFIAPI *EFI_BIS_GET_BOOT_OBJECT_AUTHORIZATION_CERTIFICATE)(IN BIS_APPLICATION_HANDLE AppHandle, OUT EFI_BIS_DATA **Certificate);
typedef EFI_STATUS (EFIAPI *EFI_BIS_GET_BOOT_OBJECT_AUTHORIZATION_CHECKFLAG)(IN BIS_APPLICATION_HANDLE AppHandle, OUT BOOLEAN *CheckIsRequired);
typedef EFI_STATUS (EFIAPI *EFI_BIS_GET_BOOT_OBJECT_AUTHORIZATION_UPDATE_TOKEN)(IN BIS_APPLICATION_HANDLE AppHandle, OUT EFI_BIS_DATA **UpdateToken);
typedef EFI_STATUS (EFIAPI *EFI_BIS_GET_SIGNATURE_INFO)(IN BIS_APPLICATION_HANDLE AppHandle, OUT EFI_BIS_DATA **SignatureInfo);
typedef EFI_STATUS (EFIAPI *EFI_BIS_UPDATE_BOOT_OBJECT_AUTHORIZATION)(IN BIS_APPLICATION_HANDLE AppHandle, IN EFI_BIS_DATA *RequestCredential, OUT EFI_BIS_DATA **NewUpdateToken);
typedef EFI_STATUS (EFIAPI *EFI_BIS_VERIFY_BOOT_OBJECT)(IN BIS_APPLICATION_HANDLE AppHandle, IN EFI_BIS_DATA *Credentials, IN EFI_BIS_DATA *DataObject, OUT BOOLEAN *IsVerified);
typedef EFI_STATUS (EFIAPI *EFI_BIS_VERIFY_OBJECT_WITH_CREDENTIAL)(IN BIS_APPLICATION_HANDLE AppHandle, IN EFI_BIS_DATA *Credentials, IN EFI_BIS_DATA *DataObject, IN EFI_BIS_DATA *SectionName, IN EFI_BIS_DATA *AuthorityCertificate, OUT BOOLEAN *IsVerified);

//------------------------------------------------------------------------------

struct _EFI_BIS_PROTOCOL {
    EFI_BIS_INITIALIZE                                     Initialize;
    EFI_BIS_SHUTDOWN                                       Shutdown;
    EFI_BIS_FREE                                           Free;
    EFI_BIS_GET_BOOT_OBJECT_AUTHORIZATION_CERTIFICATE      GetBootObjectAuthorizationCertificate;
    EFI_BIS_GET_BOOT_OBJECT_AUTHORIZATION_CHECKFLAG        GetBootObjectAuthorizationCheckFlag;
    EFI_BIS_GET_BOOT_OBJECT_AUTHORIZATION_UPDATE_TOKEN     GetBootObjectAuthorizationUpdateToken;
    EFI_BIS_GET_SIGNATURE_INFO                             GetSignatureInfo;
    EFI_BIS_UPDATE_BOOT_OBJECT_AUTHORIZATION               UpdateBootObjectAuthorization;
    EFI_BIS_VERIFY_BOOT_OBJECT                             VerifyBootObject;
    EFI_BIS_VERIFY_OBJECT_WITH_CREDENTIAL                  VerifyObjectWithCredential;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BIS_PROTOCOL
//------------------------------------------------------------------------------
