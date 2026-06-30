//------------------------------------------------------------------------------
// @file
// EFI DHCPv6 Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DHCP6_PROTOCOL
#define _H_EFI_DHCP6_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DHCP6_PROTOCOL_GUID                  { 0x87C8BAD7, 0x0595, 0x4053, { 0x82, 0x97, 0xDE, 0xDE, 0x39, 0x5F, 0x5D, 0x5B } }

#define EFI_DHCP6_SERVICE_BINDING_PROTOCOL_GUID  { 0x9FB9A8A1, 0x2F4A, 0x43A6, { 0x88, 0x9C, 0xD0, 0xF7, 0xB6, 0xC4, 0x7A, 0xD5 } }

#define EFI_DHCP6_IA_TYPE_NA                     3
#define EFI_DHCP6_IA_TYPE_TA                     4

//------------------------------------------------------------------------------

typedef enum _EFI_DHCP6_STATE {
    Dhcp6Init = 0x0,
    Dhcp6Selecting = 0x1,
    Dhcp6Requesting = 0x2,
    Dhcp6Declining = 0x3,
    Dhcp6Confirming = 0x4,
    Dhcp6Releasing = 0x5,
    Dhcp6Bound = 0x6,
    Dhcp6Renewing = 0x7,
    Dhcp6Rebinding = 0x8
} EFI_DHCP6_STATE;

typedef enum _EFI_DHCP6_EVENT {
    Dhcp6SendSolicit = 0x0,
    Dhcp6RcvdAdvertise = 0x1,
    Dhcp6SelectAdvertise = 0x2,
    Dhcp6SendRequest = 0x3,
    Dhcp6RcvdReply = 0x4,
    Dhcp6RcvdReconfigure = 0x5,
    Dhcp6SendDecline = 0x6,
    Dhcp6SendConfirm = 0x7,
    Dhcp6SendRelease = 0x8,
    Dhcp6SendRenew = 0x9,
    Dhcp6SendRebind = 0xA
} EFI_DHCP6_EVENT;

#pragma pack(push,1)
typedef struct _EFI_DHCP6_HEADER {
    UINT32                        TransactionId:24;
    UINT32                        MessageType:8;
} EFI_DHCP6_HEADER;

typedef struct _EFI_DHCP6_PACKET {
    UINT32                        Size;
    UINT32                        Length;
    struct{
        EFI_DHCP6_HEADER          Header;
        UINT8                     Option[];
    } Dhcp6;
} EFI_DHCP6_PACKET;

typedef struct _EFI_DHCP6_PACKET_OPTION {
    UINT16                        OpCode;
    UINT16                        OpLen;
    UINT8                         Data[];
} EFI_DHCP6_PACKET_OPTION;
#pragma pack(pop)

typedef struct _EFI_DHCP6_RETRANSMISSION {
    UINT32                        Irt;
    UINT32                        Mrc;
    UINT32                        Mrt;
    UINT32                        Mrd;
} EFI_DHCP6_RETRANSMISSION;

typedef struct _EFI_DHCP6_DUID {
    UINT16                        Length;
    UINT8                         Duid[];
} EFI_DHCP6_DUID;

typedef struct _EFI_DHCP6_IA_DESCRIPTOR {
    UINT16                        Type;
    UINT32                        IaId;
} EFI_DHCP6_IA_DESCRIPTOR;

typedef struct _EFI_DHCP6_IA_ADDRESS {
    EFI_IPv6_ADDRESS              IpAddress;
    UINT32                        PreferredLifetime;
    UINT32                        ValidLifetime;
} EFI_DHCP6_IA_ADDRESS;

typedef struct _EFI_DHCP6_IA {
    EFI_DHCP6_IA_DESCRIPTOR       Descriptor;
    EFI_DHCP6_STATE               State;
    EFI_DHCP6_PACKET             *ReplyPacket;
    UINT32                        IaAddressCount;
    EFI_DHCP6_IA_ADDRESS          IaAddress[];
} EFI_DHCP6_IA;

typedef struct _EFI_DHCP6_MODE_DATA {
    EFI_DHCP6_DUID               *ClientId;
    EFI_DHCP6_IA                 *Ia;
} EFI_DHCP6_MODE_DATA;

struct _EFI_DHCP6_CONFIG_DATA;
typedef struct _EFI_DHCP6_CONFIG_DATA EFI_DHCP6_CONFIG_DATA;

struct _EFI_DHCP6_PROTOCOL;
typedef struct _EFI_DHCP6_PROTOCOL EFI_DHCP6_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DHCP6_CALLBACK)(IN EFI_DHCP6_PROTOCOL *This, IN VOID *Context, IN EFI_DHCP6_STATE CurrentState, IN EFI_DHCP6_EVENT Dhcp6Event, IN EFI_DHCP6_PACKET *Packet, OUT EFI_DHCP6_PACKET **NewPacket OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_INFO_CALLBACK)(IN EFI_DHCP6_PROTOCOL *This, IN VOID *Context, IN EFI_DHCP6_PACKET *Packet);

typedef EFI_STATUS (EFIAPI *EFI_DHCP6_GET_MODE_DATA)(IN EFI_DHCP6_PROTOCOL *This, OUT EFI_DHCP6_MODE_DATA *Dhcp6ModeData OPTIONAL, OUT EFI_DHCP6_CONFIG_DATA *Dhcp6ConfigData OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_CONFIGURE)(IN EFI_DHCP6_PROTOCOL *This, IN EFI_DHCP6_CONFIG_DATA *Dhcp6CfgData OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_START)(IN EFI_DHCP6_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_INFO_REQUEST)(IN EFI_DHCP6_PROTOCOL *This, IN BOOLEAN SendClientId, IN EFI_DHCP6_PACKET_OPTION *OptionRequest, IN UINT32 OptionCount, IN EFI_DHCP6_PACKET_OPTION *OptionList[] OPTIONAL, IN EFI_DHCP6_RETRANSMISSION *Retransmission, IN EFI_EVENT TimeoutEvent OPTIONAL, IN EFI_DHCP6_INFO_CALLBACK ReplyCallback, IN VOID *CallbackContext OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_RENEW_REBIND)(IN EFI_DHCP6_PROTOCOL *This, IN BOOLEAN RebindRequest);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_DECLINE)(IN EFI_DHCP6_PROTOCOL *This, IN UINT32 AddressCount, IN EFI_IPv6_ADDRESS *Addresses);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_RELEASE)(IN EFI_DHCP6_PROTOCOL *This, IN UINT32 AddressCount, IN EFI_IPv6_ADDRESS *Addresses);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_STOP)(IN EFI_DHCP6_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_DHCP6_PARSE)(IN EFI_DHCP6_PROTOCOL *This, IN EFI_DHCP6_PACKET *Packet, IN OUT UINT32 *OptionCount, IN EFI_DHCP6_PACKET_OPTION *PacketOptionList[] OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_DHCP6_CONFIG_DATA {
    EFI_DHCP6_CALLBACK            Dhcp6Callback;
    VOID                         *CallbackContext;
    UINT32                        OptionCount;
    EFI_DHCP6_PACKET_OPTION     **OptionList;
    EFI_DHCP6_IA_DESCRIPTOR       IaDescriptor;
    EFI_EVENT                     IaInfoEvent;
    BOOLEAN                       ReconfigureAccept;
    BOOLEAN                       RapidCommit;
    EFI_DHCP6_RETRANSMISSION     *SolicitRetransmission;
};

struct _EFI_DHCP6_PROTOCOL {
    EFI_DHCP6_GET_MODE_DATA       GetModeData;
    EFI_DHCP6_CONFIGURE           Configure;
    EFI_DHCP6_START               Start;
    EFI_DHCP6_INFO_REQUEST        InfoRequest;
    EFI_DHCP6_RENEW_REBIND        RenewRebind;
    EFI_DHCP6_DECLINE             Decline;
    EFI_DHCP6_RELEASE             Release;
    EFI_DHCP6_STOP                Stop;
    EFI_DHCP6_PARSE               Parse;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DHCP6_PROTOCOL
//------------------------------------------------------------------------------
