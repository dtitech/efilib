//------------------------------------------------------------------------------
// @file
// EFI REST Ex Protocol
// ADDED: UEFI 2.8
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_REST_EX_PROTOCOL
#define _H_EFI_REST_EX_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_http.h>
//------------------------------------------------------------------------------

#define EFI_REST_EX_PROTOCOL_GUID                     { 0x55648B91, 0x0E7D, 0x40A3, { 0xA9, 0xB3, 0xA8, 0x15, 0xD7, 0xEA, 0xDF, 0x97 } }

#define EFI_REST_EX_SERVICE_BINDING_PROTOCOL_GUID     { 0x456BBE01, 0x99D0, 0x45EA, { 0xBB, 0x5F, 0x16, 0xD8, 0x4B, 0xED, 0xC5, 0x59 } }

//------------------------------------------------------------------------------

typedef UINT8 *EFI_REST_EX_CONFIG_DATA;

typedef enum _EFI_REST_EX_SERVICE_TYPE {
    EFI_REST_EX_SERVICE_UNSPECIFIC = 1,
    EFI_REST_EX_SERVICE_REDFISH,
    EFI_REST_EX_SERVICE_ODATA,
    EFI_REST_EX_SERVICE_VENDOR_SPECIFIC = 0xFF,
    EFI_REST_EX_SERVICE_TYPE_MAX
} EFI_REST_EX_SERVICE_TYPE;

typedef enum _EFI_REST_EX_SERVICE_ACCESS_MODE {
    EFI_REST_EX_SERVICE_IN_BAND_ACCESS = 1,
    EFI_REST_EX_SERVICE_OUT_OF_BAND_ACCESS = 2,
    EFI_REST_EX_SERVICE_ACCESS_MODE_MAX
} EFI_REST_EX_SERVICE_ACCESS_MODE;

typedef enum _EFI_REST_EX_CONFIG_TYPE {
    EFI_REST_EX_CONFIG_TYPE_HTTP,                // EFI_REST_EX_HTTP_CONFIG_DATA
    EFI_REST_EX_CONFIG_TYPE_UNSPECIFIC,
    EFI_REST_EX_CONFIG_TYPE_MAX
} EFI_REST_EX_CONFIG_TYPE;

typedef struct _EFI_REST_EX_SERVICE_INFO_VER {
    UINT8                              Major;
    UINT8                              Minor;
} EFI_REST_EX_SERVICE_INFO_VER;

typedef struct _EFI_REST_EX_SERVICE_INFO_HEADER {
    UINT32                             Length;
    EFI_REST_EX_SERVICE_INFO_VER       RestServiceInfoVer;
} EFI_REST_EX_SERVICE_INFO_HEADER;

typedef struct {
    EFI_REST_EX_SERVICE_INFO_HEADER    EfiRestExServiceInfoHeader;
    EFI_REST_EX_SERVICE_TYPE           RestExServiceType;
    EFI_REST_EX_SERVICE_ACCESS_MODE    RestServiceAccessMode;
    EFI_GUID                           VendorRestServiceName;
    UINT32                             VendorSpecificDataLength;
    UINT8                             *VendorSpecifcData;
    EFI_REST_EX_CONFIG_TYPE            RestExConfigType;
    UINT8                              RestExConfigDataLength;
} EFI_REST_EX_SERVICE_INFO_V_1_0;

typedef union _EFI_REST_EX_SERVICE_INFO {
    EFI_REST_EX_SERVICE_INFO_HEADER    EfiRestExServiceInfoHeader;
    EFI_REST_EX_SERVICE_INFO_V_1_0     EfiRestExServiceInfoV10;
} EFI_REST_EX_SERVICE_INFO;

typedef struct _EFI_REST_EX_TOKEN {
    EFI_EVENT                          Event;
    EFI_STATUS                         Status;
    EFI_HTTP_MESSAGE                  *ResponseMessage;
} EFI_REST_EX_TOKEN;

typedef struct _EFI_REST_EX_HTTP_CONFIG_DATA {
    EFI_HTTP_CONFIG_DATA               HttpConfigData;
    UINT32                             SendReceiveTimeout;
} EFI_REST_EX_HTTP_CONFIG_DATA;

struct _EFI_REST_EX_PROTOCOL;
typedef struct _EFI_REST_EX_PROTOCOL EFI_REST_EX_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_REST_EX_SEND_RECEIVE)(IN EFI_REST_EX_PROTOCOL *This, IN EFI_HTTP_MESSAGE *RequestMessage, OUT EFI_HTTP_MESSAGE *ResponseMessage);
typedef EFI_STATUS (EFIAPI *EFI_REST_EX_GET_TIME)(IN EFI_REST_EX_PROTOCOL *This, OUT EFI_TIME *Time);
typedef EFI_STATUS (EFIAPI *EFI_REST_EX_GET_SERVICE)(IN EFI_REST_EX_PROTOCOL *This, OUT EFI_REST_EX_SERVICE_INFO **RestExServiceInfo);
typedef EFI_STATUS (EFIAPI *EFI_REST_EX_GET_MODE_DATA)(IN EFI_REST_EX_PROTOCOL *This, OUT EFI_REST_EX_CONFIG_DATA *RestExConfigData);
typedef EFI_STATUS (EFIAPI *EFI_REST_EX_CONFIGURE)(IN EFI_REST_EX_PROTOCOL *This, IN EFI_REST_EX_CONFIG_DATA RestExConfigData);
typedef EFI_STATUS (EFIAPI *EFI_REST_EX_ASYNC_SEND_RECEIVE)(IN EFI_REST_EX_PROTOCOL *This, IN EFI_HTTP_MESSAGE *RequestMessage OPTIONAL, IN EFI_REST_EX_TOKEN *RestExToken, IN UINTN *TimeOutInMilliSeconds OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_REST_EX_EVENT_SERVICE)(IN EFI_REST_EX_PROTOCOL *This, IN EFI_HTTP_MESSAGE *RequestMessage OPTIONAL, IN EFI_REST_EX_TOKEN *RestExToken);

//------------------------------------------------------------------------------

struct _EFI_REST_EX_PROTOCOL {
    EFI_REST_EX_SEND_RECEIVE           SendReceive;
    EFI_REST_EX_GET_TIME               GetServiceTime;
    EFI_REST_EX_GET_SERVICE            GetService;
    EFI_REST_EX_GET_MODE_DATA          GetModeData;
    EFI_REST_EX_CONFIGURE              Configure;
    EFI_REST_EX_ASYNC_SEND_RECEIVE     AyncSendReceive;
    EFI_REST_EX_EVENT_SERVICE          EventService;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_REST_EX_PROTOCOL
//------------------------------------------------------------------------------
