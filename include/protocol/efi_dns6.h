//------------------------------------------------------------------------------
// @file
// EFI DNSv6 Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DNS6_PROTOCOL
#define _H_EFI_DNS6_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DNS6_PROTOCOL_GUID                   { 0xCA37BC1F, 0xA327, 0x4AE9, { 0x82, 0x8A, 0x8C, 0x40, 0xD8, 0x50, 0x6A, 0x17 } }

#define EFI_DNS6_SERVICE_BINDING_PROTOCOL_GUID   { 0x7F1647C8, 0xB76E, 0x44B2, { 0xA5, 0x65, 0xF7, 0x0F, 0xF1, 0x9C, 0xD1, 0x9E } }

//------------------------------------------------------------------------------

typedef struct _EFI_DNS6_CONFIG_DATA {
    BOOLEAN                       EnableDnsCache;
    UINT8                         Protocol;
    EFI_IPv6_ADDRESS              StationIp;
    UINT16                        LocalPort;
    UINT32                        DnsServerCount;
    EFI_IPv6_ADDRESS             *DnsServerList;
    UINT32                        RetryCount;
    UINT32                        RetryInterval;
} EFI_DNS6_CONFIG_DATA;

typedef struct _EFI_DNS6_CACHE_ENTRY {
    CHAR16                       *HostName;
    EFI_IPv6_ADDRESS             *IpAddress;
    UINT32                        Timeout;
} EFI_DNS6_CACHE_ENTRY;

typedef struct _EFI_DNS6_MODE_DATA {
    EFI_DNS6_CONFIG_DATA          DnsConfigData;
    UINT32                        DnsServerCount;
    EFI_IPv6_ADDRESS             *DnsServerList;
    UINT32                        DnsCacheCount;
    EFI_DNS6_CACHE_ENTRY         *DnsCacheList;
} EFI_DNS6_MODE_DATA;

typedef struct _DNS6_HOST_TO_ADDR_DATA {
    UINT32                        IpCount;
    EFI_IPv6_ADDRESS             *IpList;
} DNS6_HOST_TO_ADDR_DATA;

typedef struct _DNS6_ADDR_TO_HOST_DATA {
    CHAR16                       *HostName;
} DNS6_ADDR_TO_HOST_DATA;

typedef struct _DNS6_RESOURCE_RECORD {
    CHAR8                        *QName;
    UINT16                        QType;
    UINT16                        QClass;
    UINT32                        TTL;
    UINT16                        DataLength;
    CHAR8                        *RData;
} DNS6_RESOURCE_RECORD;

typedef struct _DNS6_GENERAL_LOOKUP_DATA {
    UINTN                         RRCount;
    DNS6_RESOURCE_RECORD         *RRList;
} DNS6_GENERAL_LOOKUP_DATA;

typedef struct _EFI_DNS6_COMPLETION_TOKEN {
    EFI_EVENT                     Event;
    EFI_STATUS                    Status;
    UINT32                        RetryCount;
    UINT32                        RetryInterval;
    union {
        DNS6_HOST_TO_ADDR_DATA   *H2AData;
        DNS6_ADDR_TO_HOST_DATA   *A2HData;
        DNS6_GENERAL_LOOKUP_DATA *GLookupData;
    } RspData;
} EFI_DNS6_COMPLETION_TOKEN;

struct _EFI_DNS6_PROTOCOL;
typedef struct _EFI_DNS6_PROTOCOL EFI_DNS6_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DNS6_GET_MODE_DATA)(IN EFI_DNS6_PROTOCOL *This, OUT EFI_DNS6_MODE_DATA *DnsModeData);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_CONFIGURE)(IN EFI_DNS6_PROTOCOL *This, IN EFI_DNS6_CONFIG_DATA *DnsConfigData);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_HOST_NAME_TO_IP)(IN EFI_DNS6_PROTOCOL *This, IN CHAR16 *HostName, IN EFI_DNS6_COMPLETION_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_IP_TO_HOST_NAME)(IN EFI_DNS6_PROTOCOL *This, IN EFI_IPv6_ADDRESS IpAddress, IN EFI_DNS6_COMPLETION_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_GENERAL_LOOKUP)(IN EFI_DNS6_PROTOCOL *This, IN CHAR8 *QName, IN UINT16 QType, IN UINT16 QClass, IN EFI_DNS6_COMPLETION_TOKEN *Token);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_UPDATE_DNS_CACHE)(IN EFI_DNS6_PROTOCOL *This, IN BOOLEAN DeleteFlag, IN BOOLEAN Override, IN EFI_DNS6_CACHE_ENTRY DnsCacheEntry);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_POLL)(IN EFI_DNS6_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_DNS6_CANCEL)(IN EFI_DNS6_PROTOCOL *This, IN EFI_DNS6_COMPLETION_TOKEN *Token);

//------------------------------------------------------------------------------

struct _EFI_DNS6_PROTOCOL {
    EFI_DNS6_GET_MODE_DATA        GetModeData;
    EFI_DNS6_CONFIGURE            Configure;
    EFI_DNS6_HOST_NAME_TO_IP      HostNameToIp;
    EFI_DNS6_IP_TO_HOST_NAME      IpToHostName;
    EFI_DNS6_GENERAL_LOOKUP       GeneralLookUp;
    EFI_DNS6_UPDATE_DNS_CACHE     UpdateDnsCache;
    EFI_DNS6_POLL                 Poll;
    EFI_DNS6_CANCEL               Cancel;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DNS6_PROTOCOL
//------------------------------------------------------------------------------
