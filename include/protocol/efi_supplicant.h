//------------------------------------------------------------------------------
// @file
// EFI Supplicant Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SUPPLICANT_PROTOCOL
#define _H_EFI_SUPPLICANT_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_wireless_mac_connection2.h>
//------------------------------------------------------------------------------

#define EFI_SUPPLICANT_PROTOCOL_GUID                  { 0x54FCC43E, 0xAA89, 0x4333, { 0x9A, 0x85, 0xCD, 0xEA, 0x24, 0x5, 0x1E, 0x9E } }

#define EFI_SUPPLICANT_SERVICE_BINDING_PROTOCOL_GUID  { 0x45BCD98E, 0x59AD, 0x4174, { 0x95, 0x46, 0x34, 0x4A, 0x7, 0x48, 0x58, 0x98 } }

#define EFI_MAX_KEY_LEN                64

//------------------------------------------------------------------------------

typedef enum _EFI_SUPPLICANT_CRYPT_MODE {
    EfiSupplicantEncrypt,
    EfiSupplicantDecrypt,
} EFI_SUPPLICANT_CRYPT_MODE;

typedef enum _EFI_SUPPLICANT_DATA_TYPE {
    // Session Configuration
    EfiSupplicant80211AKMSuite,
    EfiSupplicant80211GroupDataCipherSuite,
    EfiSupplicant80211PairwiseCipherSuite,
    EfiSupplicant80211PskPassword,
    EfiSupplicant80211TargetSSIDName,
    EfiSupplicant80211StationMac,
    EfiSupplicant80211TargetSSIDMac,
    // Session Information
    EfiSupplicant80211PTK,
    EfiSupplicant80211GTK,
    EfiSupplicantState,
    EfiSupplicant80211LinkState,
    EfiSupplicantKeyRefresh,

    // Session Configuration
    EfiSupplicant80211SupportedAKMSuites,
    EfiSupplicant80211SupportedSoftwareCipherSuites,
    EfiSupplicant80211SupportedHardwareCipherSuites,
    // Session Information
    EfiSupplicant80211IGTK,
    EfiSupplicant80211PMK,
    EfiSupplicantDataTypeMaximum
} EFI_SUPPLICANT_DATA_TYPE;

typedef enum _EFI_80211_LINK_STATE {
    Ieee80211UnauthenticatedUnassociated,
    Ieee80211AuthenticatedUnassociated,
    Ieee80211PendingRSNAuthentication,
    Ieee80211AuthenticatedAssociated
} EFI_80211_LINK_STATE;

typedef enum _EFI_SUPPLICANT_KEY_TYPE {
    Group,
    Pairwise,
    PeerKey,
    IGTK
} EFI_SUPPLICANT_KEY_TYPE;

typedef enum _EFI_SUPPLICANT_KEY_DIRECTION {
    Receive,
    Transmit,
    Both
} EFI_SUPPLICANT_KEY_DIRECTION;

typedef struct _EFI_SUPPLICANT_KEY_REFRESH {
    BOOLEAN                            GTKRefresh;
} EFI_SUPPLICANT_KEY_REFRESH;

typedef struct _EFI_SUPPLICANT_KEY {
    UINT8                              Key[EFI_MAX_KEY_LEN];
    UINT8                              KeyLen;
    UINT8                              KeyId;
    EFI_SUPPLICANT_KEY_TYPE            KeyType;
    EFI_80211_MAC_ADDRESS              Addr;
    UINT8                              Rsc[8];
    UINT8                              RscLen;
    BOOLEAN                            IsAuthenticator;
    EFI_80211_SUITE_SELECTOR           CipherSuite;
    EFI_SUPPLICANT_KEY_DIRECTION       Direction;
} EFI_SUPPLICANT_KEY;

typedef struct _EFI_SUPPLICANT_FRAGMENT_DATA {
    UINT32                             FragmentLength;
    VOID                              *FragmentBuffer;
} EFI_SUPPLICANT_FRAGMENT_DATA;

typedef struct _EFI_SUPPLICANT_GTK_LIST {
   UINT8                               GTKCount;
   EFI_SUPPLICANT_KEY                  GTKList[];
} EFI_SUPPLICANT_GTK_LIST;

struct _EFI_SUPPLICANT_PROTOCOL;
typedef struct _EFI_SUPPLICANT_PROTOCOL EFI_SUPPLICANT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SUPPLICANT_BUILD_RESPONSE_PACKET)(IN EFI_SUPPLICANT_PROTOCOL *This, IN UINT8 *RequestBuffer OPTIONAL, IN UINTN RequestBufferSize OPTIONAL, OUT UINT8 *Buffer, IN OUT UINTN *BufferSize);
typedef EFI_STATUS (EFIAPI *EFI_SUPPLICANT_PROCESS_PACKET)(IN EFI_SUPPLICANT_PROTOCOL *This, IN OUT EFI_SUPPLICANT_FRAGMENT_DATA **FragmentTable, IN UINT32 *FragmentCount, IN EFI_SUPPLICANT_CRYPT_MODE CryptMode);
typedef EFI_STATUS (EFIAPI *EFI_SUPPLICANT_SET_DATA)(IN EFI_SUPPLICANT_PROTOCOL *This, IN EFI_SUPPLICANT_DATA_TYPE DataType, IN VOID *Data, IN UINTN DataSize);
typedef EFI_STATUS (EFIAPI *EFI_SUPPLICANT_GET_DATA)(IN EFI_SUPPLICANT_PROTOCOL *This, IN EFI_SUPPLICANT_DATA_TYPE DataType, OUT UINT8 *Data OPTIONAL, IN OUT UINTN *DataSize);

//------------------------------------------------------------------------------

struct _EFI_SUPPLICANT_PROTOCOL {
    EFI_SUPPLICANT_BUILD_RESPONSE_PACKET    BuildResponsePacket;
    EFI_SUPPLICANT_PROCESS_PACKET           ProcessPacket;
    EFI_SUPPLICANT_SET_DATA                 SetData;
    EFI_SUPPLICANT_GET_DATA                 GetData;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SUPPLICANT_PROTOCOL
//------------------------------------------------------------------------------
