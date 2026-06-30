//------------------------------------------------------------------------------
// @file
// EFI Wireless MAC Connection Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_WIRELESS_MAC_CONNECTION_PROTOCOL
#define _H_EFI_WIRELESS_MAC_CONNECTION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_WIRELESS_MAC_CONNECTION_PROTOCOL_GUID     { 0xDA55BC9, 0x45F8, 0x4BB4, { 0x87, 0x19, 0x52, 0x24, 0xF1, 0x8A, 0x4D, 0x45 } }

//------------------------------------------------------------------------------

typedef enum _EFI_80211_BSS_TYPE {
    IeeeInfrastructureBSS,
    IeeeIndependentBSS,
    IeeeMeshBSS,
    IeeeAnyBss
} EFI_80211_BSS_TYPE;

typedef enum _EFI_80211_ACC_NET_TYPE {
    IeeePrivate = 0,
    IeeePrivatewithGuest = 1,
    IeeeChargeablePublic = 2,
    IeeeFreePublic = 3,
    IeeePersonal = 4,
    IeeeEmergencyServOnly = 5,
    IeeeTestOrExp = 14,
    IeeeWildcard = 15
} EFI_80211_ACC_NET_TYPE;

typedef enum _EFI_80211_SCAN_RESULT_CODE {
    ScanSuccess,
    ScanNotSupported
} EFI_80211_SCAN_RESULT_CODE;

typedef enum _EFI_80211_ASSOCIATE_RESULT_CODE {
    AssociateSuccess,
    AssociateRefusedReasonUnspecified,
    AssociateRefusedCapsMismatch,
    AssociateRefusedExtReason,
    AssociateRefusedAPOutOfMemory,
    AssociateRefusedBasicRatesMismatch,
    AssociateRejectedEmergencyServicesNotSupported,
    AssociateRefusedTemporarily
} EFI_80211_ASSOCIATE_RESULT_CODE;

typedef enum _EFI_80211_REASON_CODE {
    Ieee80211UnspecifiedReason = 1,
    Ieee80211PreviousAuthenticateInvalid = 2,
    Ieee80211DeauthenticatedSinceLeaving = 3,
    Ieee80211DisassociatedDueToInactive = 4,
    Ieee80211DisassociatedSinceApUnable = 5,
    Ieee80211Class2FrameNonauthenticated = 6,
    Ieee80211Class3FrameNonassociated = 7,
    Ieee80211DisassociatedSinceLeaving = 8,
    // ...
} EFI_80211_REASON_CODE;

typedef enum _EFI_80211_DISASSOCIATE_RESULT_CODE {
    DisassociateSuccess,
    DisassociateInvalidParameters
} EFI_80211_DISASSOCIATE_RESULT_CODE;

typedef enum _EFI_80211_AUTHENTICATION_TYPE {
    OpenSystem,
    SharedKey,
    FastBSSTransition,
    SAE
} EFI_80211_AUTHENTICATION_TYPE;

typedef enum _EFI_80211_AUTHENTICATE_RESULT_CODE {
    AuthenticateSuccess,
    AuthenticateRefused,
    AuthenticateAnticLoggingTokenRequired,
    AuthenticateFiniteCyclicGroupNotSupported,
    AuthenticationRejected,
    AuthenticateInvalidParameter
} EFI_80211_AUTHENTICATE_RESULT_CODE;

typedef struct _EFI_80211_MAC_ADDRESS {
    UINT8 Addr[6];
} EFI_80211_MAC_ADDRESS;

typedef struct _EFI_80211_ELEMENT_HEADER {
    UINT8                                   ElementID;
    UINT8                                   Length;
} EFI_80211_ELEMENT_HEADER;

typedef struct _EFI_80211_ELEMENT_REQ {
    EFI_80211_ELEMENT_HEADER                Hdr;
    UINT8                                   RequestIDs[];
} EFI_80211_ELEMENT_REQ;

typedef struct _EFI_80211_ELEMENT_SSID {
  EFI_80211_ELEMENT_HEADER                  Hdr;
  UINT8                                     SSId[32];
} EFI_80211_ELEMENT_SSID;

typedef struct _EFI_80211_SCAN_DATA {
    EFI_80211_BSS_TYPE                      BSSType;
    EFI_80211_MAC_ADDRESS                   BSSId;
    UINT8                                   SSIdLen;
    UINT8                                  *SSId;
    BOOLEAN                                 PassiveMode;
    UINT32                                  ProbeDelay;
    UINT32                                 *ChannelList;
    UINT32                                  MinChannelTime;
    UINT32                                  MaxChannelTime;
    EFI_80211_ELEMENT_REQ                  *RequestInformation;
    EFI_80211_ELEMENT_SSID                 *SSIDList;
    EFI_80211_ACC_NET_TYPE                  AccessNetworkType;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_SCAN_DATA;

typedef struct _EFI_80211_COUNTRY_TRIPLET_SUBBAND {
    UINT8                                   FirstChannelNum;
    UINT8                                   NumOfChannels;
    UINT8                                   MaxTxPowerLevel;
} EFI_80211_COUNTRY_TRIPLET_SUBBAND;

typedef struct _EFI_80211_COUNTRY_TRIPLET_OPERATE {
    UINT8                                   OperatingExtId;
    UINT8                                   OperatingClass;
    UINT8                                   CoverageClass;
} EFI_80211_COUNTRY_TRIPLET_OPERATE;

typedef union _EFI_80211_COUNTRY_TRIPLET {
    EFI_80211_COUNTRY_TRIPLET_SUBBAND       Subband;
    EFI_80211_COUNTRY_TRIPLET_OPERATE       Operating;
} EFI_80211_COUNTRY_TRIPLET;

typedef struct _EFI_80211_ELEMENT_COUNTRY {
    EFI_80211_ELEMENT_HEADER                Hdr;
    UINT8                                   CountryStr[3];
    EFI_80211_COUNTRY_TRIPLET               CountryTriplet[];
} EFI_80211_ELEMENT_COUNTRY;

typedef struct _EFI_80211_ELEMENT_DATA_RSN {
    UINT16                                  Version;
    UINT32                                  GroupDataCipherSuite;
//  UINT16                                  PairwiseCipherSuiteCount;
//  UINT32                                  PairwiseCipherSuiteList[PairwiseCipherSuiteCount];
//  UINT16                                  AKMSuiteCount;
//  UINT32                                  AKMSuiteList[AKMSuiteCount];
//  UINT16                                  RSNCapabilities;
//  UINT16                                  PMKIDCount;
//  UINT8                                   PMKIDList [PMKIDCount][16];
//  UINT32                                  GroupManagementCipherSuite;
} EFI_80211_ELEMENT_DATA_RSN;

typedef struct _EFI_80211_ELEMENT_RSN {
    EFI_80211_ELEMENT_HEADER                Hdr;
    EFI_80211_ELEMENT_DATA_RSN             *Data;
} EFI_80211_ELEMENT_RSN;

typedef struct _EFI_80211_ELEMENT_EXT_CAP {
    EFI_80211_ELEMENT_HEADER                Hdr;
    UINT8                                   Capabilities[1];
} EFI_80211_ELEMENT_EXT_CAP;

typedef struct _EFI_80211_BSS_DESCRIPTION {
    EFI_80211_MAC_ADDRESS                  *BSSId;
    UINT8                                  *SSId;
    UINT8                                   SSIdLen;
    EFI_80211_BSS_TYPE                      BSSType;
    UINT16                                  BeaconPeriod;
    UINT64                                  Timestamp;
    UINT16                                  CapabilityInfo;
    UINT8                                  *BSSBasicRateSet;
    UINT8                                  *OperationalRateSet;
    EFI_80211_ELEMENT_COUNTRY              *Country;
    EFI_80211_ELEMENT_RSN                   RSN;
    UINT8                                   RSSI;
    UINT8                                   RCPIMeasurement;
    UINT8                                   RSNIMeasurement;
    UINT8                                  *RequestedElements;
    UINT8                                  *BSSMembershipSelectorSet;
    EFI_80211_ELEMENT_EXT_CAP              *ExtCapElement;
} EFI_80211_BSS_DESCRIPTION;

typedef struct _EFI_80211_SUBELEMENT_INFO {
    UINT8                                   SubElementID;
    UINT8                                   Length;
    UINT8                                   Data[1];
} EFI_80211_SUBELEMENT_INFO;

typedef struct _EFI_80211_MULTIPLE_BSSID {
    EFI_80211_ELEMENT_HEADER                Hdr;
    UINT8                                   Indicator;
    EFI_80211_SUBELEMENT_INFO               SubElement[];
} EFI_80211_MULTIPLE_BSSID;

typedef struct _EFI_80211_BSS_DESP_PILOT {
    EFI_80211_MAC_ADDRESS                   BSSId;
    EFI_80211_BSS_TYPE                      BSSType;
    UINT8                                   ConCapInfo;
    UINT8                                   ConCountryStr[2];
    UINT8                                   OperatingClass;
    UINT8                                   Channel;
    UINT8                                   Interval;
    EFI_80211_MULTIPLE_BSSID               *MultipleBSSID;
    UINT8                                   RCPIMeasurement;
    UINT8                                   RSNIMeasurement;
} EFI_80211_BSS_DESP_PILOT;

typedef struct _EFI_80211_ELEMENT_SUPP_CHANNEL_TUPLE {
    UINT8                                   FirstChannelNumber;
    UINT8                                   NumberOfChannels;
} EFI_80211_ELEMENT_SUPP_CHANNEL_TUPLE;

typedef struct _EFI_80211_ELEMENT_SUPP_CHANNEL {
    EFI_80211_ELEMENT_HEADER                Hdr;
    EFI_80211_ELEMENT_SUPP_CHANNEL_TUPLE    Subband[];
} EFI_80211_ELEMENT_SUPP_CHANNEL;

typedef struct _EFI_80211_ELEMENT_TIMEOUT_VAL {
    EFI_80211_ELEMENT_HEADER                Hdr;
    UINT8                                   Type;
    UINT32                                  Value;
} EFI_80211_ELEMENT_TIMEOUT_VAL;

typedef struct _EFI_80211_SCAN_RESULT {
    UINTN                                   NumOfBSSDesp;
    EFI_80211_BSS_DESCRIPTION             **BSSDespSet;
    UINTN                                   NumofBSSDespFromPilot;
    EFI_80211_BSS_DESP_PILOT              **BSSDespFromPilotSet;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_SCAN_RESULT;

typedef struct _EFI_80211_SCAN_DATA_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_SCAN_DATA                    *Data;
    EFI_80211_SCAN_RESULT_CODE              ResultCode;
    EFI_80211_SCAN_RESULT                  *Result;
} EFI_80211_SCAN_DATA_TOKEN;

typedef struct _EFI_80211_ASSOCIATE_DATA {
    EFI_80211_MAC_ADDRESS                   BSSId;
    UINT16                                  CapabilityInfo;
    UINT32                                  FailureTimeout;
    UINT32                                  ListenInterval;
    EFI_80211_ELEMENT_SUPP_CHANNEL         *Channels;
    EFI_80211_ELEMENT_RSN                   RSN;
    EFI_80211_ELEMENT_EXT_CAP               ExtCapElement;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_ASSOCIATE_DATA;

typedef struct _EFI_80211_ASSOCIATE_RESULT {
    EFI_80211_MAC_ADDRESS                   BSSId;
    UINT16                                  CapabilityInfo;
    UINT16                                  AssociationID;
    UINT8                                   RCPIValue;
    UINT8                                   RSNIValue;
    EFI_80211_ELEMENT_EXT_CAP              *ExtCapElement;
    EFI_80211_ELEMENT_TIMEOUT_VAL           TimeoutInterval;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_ASSOCIATE_RESULT;

typedef struct _EFI_80211_ASSOCIATE_DATA_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_ASSOCIATE_DATA                Data;
    EFI_80211_ASSOCIATE_RESULT_CODE         ResultCode;
    EFI_80211_ASSOCIATE_RESULT              Result;
} EFI_80211_ASSOCIATE_DATA_TOKEN;

typedef struct _EFI_80211_DISASSOCIATE_DATA {
    EFI_80211_MAC_ADDRESS                   BSSId;
    EFI_80211_REASON_CODE                   ReasonCode;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_DISASSOCIATE_DATA;

typedef struct _EFI_80211_DISASSOCIATE_DATA_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_DISASSOCIATE_DATA            *Data;
    EFI_80211_DISASSOCIATE_RESULT_CODE      ResultCode;
} EFI_80211_DISASSOCIATE_DATA_TOKEN;

typedef struct _EFI_80211_AUTHENTICATE_DATA {
    EFI_80211_MAC_ADDRESS                   BSSId;
    EFI_80211_AUTHENTICATION_TYPE           AuthType;
    UINT32                                  FailureTimeout;
    UINT8                                  *FTContent;
    UINT8                                  *SAEContent;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_AUTHENTICATE_DATA;

typedef struct _EFI_80211_AUTHENTICATE_RESULT {
    EFI_80211_MAC_ADDRESS                   BSSId;
    UINT8                                  *FTContent;
    UINT8                                  *SAEContent;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_AUTHENTICATE_RESULT;

typedef struct _EFI_80211_AUTHENTICATE_DATA_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_AUTHENTICATE_DATA            *Data;
    EFI_80211_AUTHENTICATE_RESULT_CODE      ResultCode;
    EFI_80211_AUTHENTICATE_RESULT           Result;
} EFI_80211_AUTHENTICATE_DATA_TOKEN;

typedef struct _EFI_80211_DEAUTHENTICATE_DATA {
    EFI_80211_MAC_ADDRESS                   BSSId;
    EFI_80211_REASON_CODE                   ReasonCode;
    UINT8                                  *VendorSpecificInfo;
} EFI_80211_DEAUTHENTICATE_DATA;

typedef struct _EFI_80211_DEAUTHENTICATE_DATA_TOKEN {
    EFI_EVENT                               Event;
    EFI_STATUS                              Status;
    EFI_80211_DEAUTHENTICATE_DATA          *Data;
} EFI_80211_DEAUTHENTICATE_DATA_TOKEN;

struct _EFI_WIRELESS_MAC_CONNECTION_PROTOCOL;
typedef struct _EFI_WIRELESS_MAC_CONNECTION_PROTOCOL EFI_WIRELESS_MAC_CONNECTION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_SCAN)(IN EFI_WIRELESS_MAC_CONNECTION_PROTOCOL *This, IN EFI_80211_SCAN_DATA_TOKEN *Data);
typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_ASSOCIATE)(IN EFI_WIRELESS_MAC_CONNECTION_PROTOCOL *This, IN EFI_80211_ASSOCIATE_DATA_TOKEN *Data);
typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_DISASSOCIATE)(IN EFI_WIRELESS_MAC_CONNECTION_PROTOCOL *This, IN EFI_80211_DISASSOCIATE_DATA_TOKEN *Data);
typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_AUTHENTICATE)(IN EFI_WIRELESS_MAC_CONNECTION_PROTOCOL *This, IN EFI_80211_AUTHENTICATE_DATA_TOKEN *Data);
typedef EFI_STATUS (EFIAPI *EFI_WIRELESS_MAC_CONNECTION_DEAUTHENTICATE)(IN EFI_WIRELESS_MAC_CONNECTION_PROTOCOL *This, IN EFI_80211_DEAUTHENTICATE_DATA_TOKEN *Data);

//------------------------------------------------------------------------------

struct _EFI_WIRELESS_MAC_CONNECTION_PROTOCOL {
    EFI_WIRELESS_MAC_CONNECTION_SCAN             Scan;
    EFI_WIRELESS_MAC_CONNECTION_ASSOCIATE        Associate;
    EFI_WIRELESS_MAC_CONNECTION_DISASSOCIATE     Disassociate;
    EFI_WIRELESS_MAC_CONNECTION_AUTHENTICATE     Authenticate;
    EFI_WIRELESS_MAC_CONNECTION_DEAUTHENTICATE   Deauthenticate;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_WIRELESS_MAC_CONNECTION_PROTOCOL
//------------------------------------------------------------------------------
