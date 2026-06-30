//------------------------------------------------------------------------------
// @file
// EFI Wireless MAC Connection 2 Protocol
// ADDED: UEFI 2.6
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_WIRELESS_MAC_CONNECTION2_PROTOCOL
#define _H_EFI_WIRELESS_MAC_CONNECTION2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_wireless_mac_connection.h>
//------------------------------------------------------------------------------

#define EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL_GUID  { 0x1B0FB9BF, 0x699D, 0x4FDD, { 0xA7, 0xC3, 0x25, 0x46, 0x68, 0x1B, 0xF6, 0x3B } }

#define EFI_MAX_SSID_LEN                    32

//------------------------------------------------------------------------------

typedef enum _EFI_80211_CONNECT_NETWORK_RESULT_CODE {
    ConnectSuccess,
    ConnectRefused,
    ConnectFailed,
    ConnectFailureTimeout,
    ConnectFailedReasonUnspecified
} EFI_80211_CONNECT_NETWORK_RESULT_CODE;

typedef struct _EFI_80211_SSID {
    UINT8                                   SSIdLen;
    UINT8                                   SSId[EFI_MAX_SSID_LEN];
} EFI_80211_SSID;

typedef struct _EFI_80211_SUITE_SELECTOR {
     UINT8                                  Oui[3];
     UINT8                                  SuiteType;
} EFI_80211_SUITE_SELECTOR;

typedef struct _EFI_80211_AKM_SUITE_SELECTOR {
    UINT16                                  AKMSuiteCount;
    EFI_80211_SUITE_SELECTOR                AKMSuiteList[];
} EFI_80211_AKM_SUITE_SELECTOR;

typedef struct EFI_80211_CIPHER_SUITE_SELECTOR {
    UINT16                                  CipherSuiteCount;
    EFI_80211_SUITE_SELECTOR                CipherSuiteList[];
} EFI_80211_CIPHER_SUITE_SELECTOR;

typedef struct {
    EFI_80211_BSS_TYPE                      BSSType;
    EFI_80211_SSID                          SSId;
    EFI_80211_AKM_SUITE_SELECTOR           *AKMSuite;
    EFI_80211_CIPHER_SUITE_SELECTOR        *CipherSuite;
} EFI_80211_NETWORK;

typedef struct {
    EFI_80211_NETWORK                       Network;
    UINT8                                   NetworkQuality;
} EFI_80211_NETWORK_DESCRIPTION;

typedef struct _EFI_80211_GET_NETWORKS_DATA {
    UINT32                                  NumOfSSID;
    EFI_80211_SSID                          SSIDList[];
} EFI_80211_GET_NETWORKS_DATA;

typedef struct _EFI_80211_GET_NETWORKS_RESULT {
    UINT8                                   NumOfNetworkDesc;
    EFI_80211_NETWORK_DESCRIPTION           NetworkDesc[];
} EFI_80211_GET_NETWORKS_RESULT;

typedef struct _EFI_80211_GET_NETWORKS_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_GET_NETWORKS_DATA            *Data;
    EFI_80211_GET_NETWORKS_RESULT          *Result;
} EFI_80211_GET_NETWORKS_TOKEN;

typedef struct _EFI_80211_CONNECT_NETWORK_DATA {
    EFI_80211_NETWORK                      *Network;
    UINT32                                  FailureTimeout;
} EFI_80211_CONNECT_NETWORK_DATA;

typedef struct _EFI_80211_CONNECT_NETWORK_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_CONNECT_NETWORK_DATA         *Data;
    EFI_80211_CONNECT_NETWORK_RESULT_CODE   ResultCode;
} EFI_80211_CONNECT_NETWORK_TOKEN;

typedef struct {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
} EFI_80211_DISCONNECT_NETWORK_TOKEN;

struct _EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL;
typedef struct _EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_II_GET_NETWORKS)(IN EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL *This, IN EFI_80211_GET_NETWORKS_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_II_CONNECT_NETWORK)(IN EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL *This, IN EFI_80211_CONNECT_NETWORK_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_II_DISCONNECT_NETWORK)(IN EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL *This, IN EFI_80211_DISCONNECT_NETWORK_TOKEN *Token);

//------------------------------------------------------------------------------

struct _EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL {
    EFI_WIRELESS_MAC_CONNECTION_II_GET_NETWORKS       GetNetworks;
    EFI_WIRELESS_MAC_CONNECTION_II_CONNECT_NETWORK    ConnectNetwork;
    EFI_WIRELESS_MAC_CONNECTION_II_DISCONNECT_NETWORK DisconnectNetwork;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_WIRELESS_MAC_CONNECTION2_PROTOCOL
//------------------------------------------------------------------------------
