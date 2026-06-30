//------------------------------------------------------------------------------
// @file
// EFI IPSec Config Protocol
// ADDED: UEFI 2.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_IPSEC_CONFIG_PROTOCOL
#define _H_EFI_IPSEC_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_IPSEC_CONFIG_PROTOCOL_GUID { 0xCE5E5929, 0xC7A3, 0x4602, { 0xAD, 0x9E, 0xC9, 0xDA, 0xF9, 0x4E, 0xBF, 0xCF } }

#define MAX_PEERID_LEN                 128

//------------------------------------------------------------------------------

typedef enum _EFI_IPSEC_CONFIG_DATA_TYPE {
    IPsecConfigDataTypeSpd,
    IPsecConfigDataTypeSad,
    IPsecConfigDataTypePad,
    IPsecConfigDataTypeMaximum
} EFI_IPSEC_CONFIG_DATA_TYPE;

typedef enum _EFI_IPSEC_TRAFFIC_DIR {
    EfiIPsecInBound,
    EfiIPsecOutBound
} EFI_IPSEC_TRAFFIC_DIR;

typedef enum _EFI_IPSEC_ACTION {
    EfiIPsecActionDiscard,
    EfiIPsecActionBypass,
    EfiIPsecActionProtect
} EFI_IPSEC_ACTION;

typedef enum _EFI_IPSEC_MODE {
    EfiIPsecTransport,
    EfiIPsecTunnel
} EFI_IPSEC_MODE;

typedef enum _EFI_IPSEC_TUNNEL_DF_OPTION {
    EfiIPsecTunnelClearDf,
    EfiIPsecTunnelSetDf,
    EfiIPsecTunnelCopyDf
} EFI_IPSEC_TUNNEL_DF_OPTION;

typedef enum _EFI_IPSEC_PROTOCOL_TYPE {
    EfiIPsecAH,
    EfiIPsecESP
} EFI_IPSEC_PROTOCOL_TYPE;

typedef enum _EFI_IPSEC_AUTH_PROTOCOL_TYPE {
    EfiIPsecAuthProtocolIKEv1,
    EfiIPsecAuthProtocolIKEv2,
    EfiIPsecAuthProtocolMaximum
} EFI_IPSEC_AUTH_PROTOCOL_TYPE;

typedef enum _EFI_IPSEC_AUTH_METHOD {
    EfiIPsecAuthMethodPreSharedSecret,
    EfiIPsecAuthMethodCertificates,
    EfiIPsecAuthMethodMaximum
} EFI_IPSEC_AUTH_METHOD;

typedef struct _EFI_IP_ADDRESS_INFO {
    EFI_IP_ADDRESS                     Address;
    UINT8                              PrefixLength;
} EFI_IP_ADDRESS_INFO;

typedef struct _EFI_IPSEC_AH_ALGO_INFO {
    UINT8                              AuthAlgoId;
    UINTN                              KeyLength;
    VOID                              *Key;
} EFI_IPSEC_AH_ALGO_INFO;

typedef struct _EFI_IPSEC_ESP_ALGO_INFO {
    UINT8                              EncAlgoId;
    UINTN                              EncKeyLength;
    VOID                              *EncKey;
    UINT8                              AuthAlgoId;
    UINTN                              AuthKeyLength;
    VOID                              *AuthKey;
}   EFI_IPSEC_ESP_ALGO_INFO;

typedef union _EFI_IPSEC_ALGO_INFO {
    EFI_IPSEC_AH_ALGO_INFO             AhAlgoInfo;
    EFI_IPSEC_ESP_ALGO_INFO            EspAlgoInfo;
} EFI_IPSEC_ALGO_INFO;

typedef struct _EFI_IPSEC_SA_LIFETIME {
    UINT64                             ByteCount;
    UINT64                             SoftLifetime;
    UINT64                             HardLifetime;
} EFI_IPSEC_SA_LIFETIME;

typedef struct _EFI_IPSEC_SA_ID {
    UINT32                             Spi;
    EFI_IPSEC_PROTOCOL_TYPE            Proto;
    EFI_IP_ADDRESS                     DestAddress;
} EFI_IPSEC_SA_ID;

typedef struct _EFI_IPSEC_PAD_ID {
    BOOLEAN                            PeerIdValid;
    union {
        EFI_IP_ADDRESS_INFO            IpAddress;
        UINT8                          PeerId[MAX_PEERID_LEN];
    } Id;
} EFI_IPSEC_PAD_ID;

typedef struct _EFI_IPSEC_TUNNEL_OPTION {
    EFI_IP_ADDRESS                     LocalTunnelAddress;
    EFI_IP_ADDRESS                     RemoteTunnelAddress;
    EFI_IPSEC_TUNNEL_DF_OPTION         DF;
} EFI_IPSEC_TUNNEL_OPTION;

typedef struct _EFI_IPSEC_PROCESS_POLICY {
    BOOLEAN                            ExtSeqNum;
    BOOLEAN                            SeqOverflow;
    BOOLEAN                            FragCheck;
    EFI_IPSEC_SA_LIFETIME              SaLifetime;
    EFI_IPSEC_MODE                     Mode;
    EFI_IPSEC_TUNNEL_OPTION           *TunnelOption;
    EFI_IPSEC_PROTOCOL_TYPE            Proto;
    UINT8                              AuthAlgoId;
    UINT8                              EncAlgoId;
} EFI_IPSEC_PROCESS_POLICY;

typedef struct _EFI_IPSEC_SPD_SELECTOR {
    UINT32                             LocalAddressCount;
    EFI_IP_ADDRESS_INFO               *LocalAddress;
    UINT32                             RemoteAddressCount;
    EFI_IP_ADDRESS_INFO               *RemoteAddress;
    UINT16                             NextLayerProtocol;
    // Several additional selectors depend on the ProtoFamily
    UINT16                             LocalPort;
    UINT16                             LocalPortRange;
    UINT16                             RemotePort;
    UINT16                             RemotePortRange;
} EFI_IPSEC_SPD_SELECTOR;

typedef struct _EFI_IPSEC_SA_DATA {
    EFI_IPSEC_MODE                     Mode;
    UINT64                             SNCount;
    UINT8                              AntiReplayWindows;
    EFI_IPSEC_ALGO_INFO                AlgoInfo;
    EFI_IPSEC_SA_LIFETIME              SaLifetime;
    UINT32                             PathMTU;
    EFI_IPSEC_SPD_SELECTOR            *SpdSelector;
    BOOLEAN                            ManualSet;
} EFI_IPSEC_SA_DATA;

typedef struct _EFI_IPSEC_SA_DATA2 {
    EFI_IPSEC_MODE                     Mode;
    UINT64                             SNCount;
    UINT8                              AntiReplayWindows;
    EFI_IPSEC_ALGO_INFO                AlgoInfo;
    EFI_IPSEC_SA_LIFETIME              SaLifetime;
    UINT32                             PathMTU;
    EFI_IPSEC_SPD_SELECTOR            *SpdSelector;
    BOOLEAN                            ManualSet;
    EFI_IP_ADDRESS                     TunnelSourceAddress;
    EFI_IP_ADDRESS                     TunnelDestinationAddress;
} EFI_IPSEC_SA_DATA2;

typedef struct _EFI_IPSEC_SPD_DATA {
    UINT8                             *Name[MAX_PEERID_LEN];
    UINT32                             PackageFlag;
    EFI_IPSEC_TRAFFIC_DIR              TrafficDirection;
    EFI_IPSEC_ACTION                   Action;
    EFI_IPSEC_PROCESS_POLICY          *ProcessingPolicy;
    UINTN                              SaIdCount;
    EFI_IPSEC_SA_ID                   *SaId[];
} EFI_IPSEC_SPD_DATA;

typedef struct _EFI_IPSEC_PAD_DATA {
    EFI_IPSEC_AUTH_PROTOCOL_TYPE       AuthProtocol;
    EFI_IPSEC_AUTH_METHOD              AuthMethod;
    BOOLEAN                            IkeIdFlag;
    UINTN                              AuthDataSize;
    VOID                              *AuthData;
    UINTN                              RevocationDataSize;
    VOID                              *RevocationData;
} EFI_IPSEC_PAD_DATA;

typedef union {
    EFI_IPSEC_SPD_SELECTOR             SpdSelector;
    EFI_IPSEC_SA_ID                    SaId;
    EFI_IPSEC_PAD_ID                   PadId;
} EFI_IPSEC_CONFIG_SELECTOR;

struct _EFI_IPSEC_CONFIG_PROTOCOL;
typedef struct _EFI_IPSEC_CONFIG_PROTOCOL EFI_IPSEC_CONFIG_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_IPSEC_CONFIG_SET_DATA)(IN EFI_IPSEC_CONFIG_PROTOCOL *This, IN EFI_IPSEC_CONFIG_DATA_TYPE DataType, IN EFI_IPSEC_CONFIG_SELECTOR *Selector, IN VOID *Data, IN EFI_IPSEC_CONFIG_SELECTOR *InsertBefore OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_IPSEC_CONFIG_GET_DATA)(IN EFI_IPSEC_CONFIG_PROTOCOL *This, IN EFI_IPSEC_CONFIG_DATA_TYPE DataType, IN EFI_IPSEC_CONFIG_SELECTOR *Selector, IN OUT UINTN *DataSize, OUT VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_IPSEC_CONFIG_GET_NEXT_SELECTOR)(IN EFI_IPSEC_CONFIG_PROTOCOL *This, IN EFI_IPSEC_CONFIG_DATA_TYPE DataType, IN OUT UINTN *SelectorSize, IN OUT EFI_IPSEC_CONFIG_SELECTOR *Selector);
typedef EFI_STATUS (EFIAPI *EFI_IPSEC_CONFIG_REGISTER_NOTIFY)(IN EFI_IPSEC_CONFIG_PROTOCOL *This, IN EFI_IPSEC_CONFIG_DATA_TYPE DataType, IN EFI_EVENT Event);
typedef EFI_STATUS (EFIAPI *EFI_IPSEC_CONFIG_UNREGISTER_NOTIFY)(IN EFI_IPSEC_CONFIG_PROTOCOL *This, IN EFI_IPSEC_CONFIG_DATA_TYPE DataType, IN EFI_EVENT Event);

//------------------------------------------------------------------------------

struct _EFI_IPSEC_CONFIG_PROTOCOL {
    EFI_IPSEC_CONFIG_SET_DATA               SetData;
    EFI_IPSEC_CONFIG_GET_DATA               GetData;
    EFI_IPSEC_CONFIG_GET_NEXT_SELECTOR      GetNextSelector;
    EFI_IPSEC_CONFIG_REGISTER_NOTIFY        RegisterDataNotify;
    EFI_IPSEC_CONFIG_UNREGISTER_NOTIFY      UnregisterDataNotify;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_IPSEC_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
