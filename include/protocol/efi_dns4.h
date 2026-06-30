//------------------------------------------------------------------------------
// @file
// EFI DNSv4 Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DNS4_PROTOCOL
#define _H_EFI_DNS4_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DNS4_PROTOCOL_GUID                   { 0xAE3D28CC, 0xE05B, 0x4FA1, {0xA0, 0x11, 0x7E, 0xB5, 0x5A, 0x3F, 0x14, 0x01 } }

#define EFI_DNS4_SERVICE_BINDING_PROTOCOL_GUID   { 0xB625B186, 0xE063, 0x44F7, { 0x89, 0x5, 0x6A, 0x74, 0xDC, 0x6F, 0x52, 0xB4 } }

//------------------------------------------------------------------------------

typedef struct _EFI_DNS4_CONFIG_DATA {
    UINTN                         DnsServerListCount;
    EFI_IPv4_ADDRESS             *DnsServerList;
    BOOLEAN                       UseDefaultSetting;
    BOOLEAN                       EnableDnsCache;
    UINT8                         Protocol;
    EFI_IPv4_ADDRESS              StationIp;
    EFI_IPv4_ADDRESS              SubnetMask;
    UINT16                        LocalPort;
    UINT32                        RetryCount;
    UINT32                        RetryInterval;
} EFI_DNS4_CONFIG_DATA;

typedef struct _EFI_DNS4_CACHE_ENTRY {
    CHAR16                       *HostName;
    EFI_IPv4_ADDRESS             *IpAddress;
    UINT32                        Timeout;
} EFI_DNS4_CACHE_ENTRY;

typedef struct _EFI_DNS4_MODE_DATA {
    EFI_DNS4_CONFIG_DATA          DnsConfigData;
    UINT32                        DnsServerCount;
    EFI_IPv4_ADDRESS             *DnsServerList;
    UINT32                        DnsCacheCount;
    EFI_DNS4_CACHE_ENTRY         *DnsCacheList;
} EFI_DNS4_MODE_DATA;

typedef struct _DNS_HOST_TO_ADDR_DATA {
    UINT32                        IpCount;
    EFI_IPv4_ADDRESS             *IpList;
} DNS_HOST_TO_ADDR_DATA;

typedef struct _DNS_ADDR_TO_HOST_DATA {
    CHAR16                       *HostName;
} DNS_ADDR_TO_HOST_DATA;

typedef struct _DNS_RESOURCE_RECORD {
    CHAR8                        *QName;
    UINT16                        QType;
    UINT16                        QClass;
    UINT32                        TTL;
    UINT16                        DataLength;
    CHAR8                        *RData;
} DNS_RESOURCE_RECORD;

typedef struct _DNS_GENERAL_LOOKUP_DATA {
    UINTN                         RRCount;
    DNS_RESOURCE_RECORD          *RRList;
} DNS_GENERAL_LOOKUP_DATA;

typedef struct _EFI_DNS4_COMPLETION_TOKEN {
    EFI_EVENT                     Event;
    EFI_STATUS                    Status;
    UINT32                        RetryCount;
    UINT32                        RetryInterval;
    union {
        DNS_HOST_TO_ADDR_DATA    *H2AData;
        DNS_ADDR_TO_HOST_DATA    *A2HData;
        DNS_GENERAL_LOOKUP_DATA  *GLookupData;
    }  RspData;
} EFI_DNS4_COMPLETION_TOKEN;

struct _EFI_DNS4_PROTOCOL;
typedef struct _EFI_DNS4_PROTOCOL EFI_DNS4_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DNS4_GET_MODE_DATA)(IN EFI_DNS4_PROTOCOL *This, OUT EFI_DNS4_MODE_DATA *DnsModeData);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_CONFIGURE)(IN EFI_DNS4_PROTOCOL *This, IN EFI_DNS4_CONFIG_DATA *DnsConfigData);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_HOST_NAME_TO_IP)(IN EFI_DNS4_PROTOCOL *This, IN CHAR16 *HostName, IN EFI_DNS4_COMPLETION_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_IP_TO_HOST_NAME)(IN EFI_DNS4_PROTOCOL *This, IN EFI_IPv4_ADDRESS IpAddress, IN EFI_DNS4_COMPLETION_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_GENERAL_LOOKUP)(IN EFI_DNS4_PROTOCOL *This, IN CHAR8 *QName, IN UINT16 QType, IN UINT16 QClass, IN EFI_DNS4_COMPLETION_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_UPDATE_DNS_CACHE)(IN EFI_DNS4_PROTOCOL *This, IN BOOLEAN DeleteFlag, IN BOOLEAN Override, IN EFI_DNS4_CACHE_ENTRY DnsCacheEntry);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_POLL)(IN EFI_DNS4_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_DNS4_CANCEL)(IN EFI_DNS4_PROTOCOL *This, IN EFI_DNS4_COMPLETION_TOKEN *Token);

//------------------------------------------------------------------------------

struct _EFI_DNS4_PROTOCOL {
    EFI_DNS4_GET_MODE_DATA        GetModeData;
    EFI_DNS4_CONFIGURE            Configure;
    EFI_DNS4_HOST_NAME_TO_IP      HostNameToIp;
    EFI_DNS4_IP_TO_HOST_NAME      IpToHostName;
    EFI_DNS4_GENERAL_LOOKUP       GeneralLookUp;
    EFI_DNS4_UPDATE_DNS_CACHE     UpdateDnsCache;
    EFI_DNS4_POLL                 Poll;
    EFI_DNS4_CANCEL               Cancel;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DNS4_PROTOCOL
//------------------------------------------------------------------------------
