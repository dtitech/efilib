//------------------------------------------------------------------------------
// @file
// EFI IPv4 Config 2 Protocol
// ADDED: UEFI 2.5
// Replaces EFI_IP4_CONFIG_PROTOCOL
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IP4_CONFIG2_PROTOCOL
#define _H_EFI_IP4_CONFIG2_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_ip4.h>
//------------------------------------------------------------------------------

#define EFI_IP4_CONFIG2_PROTOCOL_GUID  { 0x5B446ED1, 0xE30B, 0x4FAA, { 0x87, 0x1A, 0x36, 0x54, 0xEC, 0xA3, 0x60, 0x80 } }

#define EFI_IP4_CONFIG2_INTERFACE_INFO_NAME_SIZE 32

//------------------------------------------------------------------------------

typedef enum _EFI_IP4_CONFIG2_DATA_TYPE {
    Ip4Config2DataTypeInterfaceInfo,
    Ip4Config2DataTypePolicy,
    Ip4Config2DataTypeManualAddress,
    Ip4Config2DataTypeGateway,
    Ip4Config2DataTypeDnsServer,
    Ip4Config2DataTypeMaximum
} EFI_IP4_CONFIG2_DATA_TYPE;

typedef enum _EFI_IP4_CONFIG2_POLICY {
    Ip4Config2PolicyStatic,
    Ip4Config2PolicyDhcp,
    Ip4Config2PolicyMax
} EFI_IP4_CONFIG2_POLICY;

typedef struct _EFI_IP4_CONFIG2_INTERFACE_INFO {
    CHAR16                             Name[EFI_IP4_CONFIG2_INTERFACE_INFO_NAME_SIZE];
    UINT8                              IfType;
    UINT32                             HwAddressSize;
    EFI_MAC_ADDRESS                    HwAddress;
    EFI_IPv4_ADDRESS                   StationAddress;
    EFI_IPv4_ADDRESS                   SubnetMask;
    UINT32                             RouteTableSize;
    EFI_IP4_ROUTE_TABLE               *RouteTable OPTIONAL;
} EFI_IP4_CONFIG2_INTERFACE_INFO;

typedef struct _EFI_IP4_CONFIG2_MANUAL_ADDRESS {
    EFI_IPv4_ADDRESS                   Address;
    EFI_IPv4_ADDRESS                   SubnetMask;
} EFI_IP4_CONFIG2_MANUAL_ADDRESS;

struct _EFI_IP4_CONFIG2_PROTOCOL;
typedef struct _EFI_IP4_CONFIG2_PROTOCOL EFI_IP4_CONFIG2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG2_SET_DATA)(IN EFI_IP4_CONFIG2_PROTOCOL *This, IN EFI_IP4_CONFIG2_DATA_TYPE DataType, IN UINTN DataSize, IN VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG2_GET_DATA)(IN EFI_IP4_CONFIG2_PROTOCOL *This, IN EFI_IP4_CONFIG2_DATA_TYPE DataType, IN OUT UINTN *DataSize, IN VOID *Data OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG2_REGISTER_NOTIFY)(IN EFI_IP4_CONFIG2_PROTOCOL *This, IN EFI_IP4_CONFIG2_DATA_TYPE DataType, IN EFI_EVENT Event);
typedef EFI_STATUS (EFIAPI *EFI_IP4_CONFIG2_UNREGISTER_NOTIFY)(IN EFI_IP4_CONFIG2_PROTOCOL *This, IN EFI_IP4_CONFIG2_DATA_TYPE DataType, IN EFI_EVENT Event);

//------------------------------------------------------------------------------

struct _EFI_IP4_CONFIG2_PROTOCOL {
    EFI_IP4_CONFIG2_SET_DATA           SetData;
    EFI_IP4_CONFIG2_GET_DATA           GetData;
    EFI_IP4_CONFIG2_REGISTER_NOTIFY    RegisterDataNotify;
    EFI_IP4_CONFIG2_UNREGISTER_NOTIFY  UnregisterDataNotify;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_IP4_CONFIG2_PROTOCOL
//------------------------------------------------------------------------------
