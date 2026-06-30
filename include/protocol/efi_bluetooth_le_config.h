//------------------------------------------------------------------------------
// @file
// EFI Bluetooth LE Configuration Protocol
// ADDED: UEFI 2.7
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BLUETOOTH_LE_CONFIG_PROTOCOL
#define _H_EFI_BLUETOOTH_LE_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_bluetooth_config.h>
//------------------------------------------------------------------------------

#define EFI_BLUETOOTH_LE_CONFIG_PROTOCOL_GUID    { 0x8F76DA58, 0x1F99, 0x4275, { 0xA4, 0xEC, 0x47, 0x56, 0x51, 0x5B, 0x1C, 0xE8 } }

//------------------------------------------------------------------------------

typedef enum _EFI_BLUETOOTH_LE_SMP_EVENT_DATA_TYPE {
    EfiBlutoothSmpAuthorizationRequestEvent,
    EfiBlutoothSmpPasskeyReadyEvent,
    EfiBlutoothSmpPasskeyRequestEvent,
    EfiBlutoothSmpOOBDataRequestEvent,
    EfiBlutoothSmpNumericComparisonEvent,
} EFI_BLUETOOTH_LE_SMP_EVENT_DATA_TYPE;

typedef enum _EFI_BLUETOOTH_LE_SMP_DATA_TYPE {
    // For local device only
    EfiBluetoothSmpLocalIR,                 // If Key hierarchy is supported
    EfiBluetoothSmpLocalER,                 // If Key hierarchy is supported
    EfiBluetoothSmpLocalDHK,                // If Key hierarchy is supported. OPTIONAL
    // For peer specific
    EfiBluetoothSmpKeysDistributed = 0x1000,
    EfiBluetoothSmpKeySize,
    EfiBluetoothSmpKeyType,
    EfiBluetoothSmpPeerLTK,
    EfiBluetoothSmpPeerIRK,
    EfiBluetoothSmpPeerCSRK,
    EfiBluetoothSmpPeerRand,
    EfiBluetoothSmpPeerEDIV,
    EfiBluetoothSmpPeerSignCounter,
    EfiBluetoothSmpLocalLTK,                // If Key hierarchy not supported
    EfiBluetoothSmpLocalIRK,                // If Key hierarchy not supported
    EfiBluetoothSmpLocalCSRK,               // If Key hierarchy not supported
    EfiBluetoothSmpLocalSignCounter,
    EfiBluetoothSmpLocalDIV,
    EfiBluetoothSmpPeerAddressList,
    EfiBluetoothSmpMax,
} EFI_BLUETOOTH_LE_SMP_DATA_TYPE;

typedef struct _EFI_BLUETOOTH_LE_CONFIG_SCAN_PARAMETER {
    // Scan parameter
    UINT32                             Version;
    UINT8                              ScanType;
    UINT16                             ScanInterval;
    UINT16                             ScanWindow;
    UINT8                              ScanningFilterPolicy;
    // Scan result filter
    UINT8                              AdvertisementFlagFilter;
} EFI_BLUETOOTH_LE_CONFIG_SCAN_PARAMETER;

typedef struct _EFI_BLUETOOTH_LE_SCAN_CALLBACK_INFORMATION {
    BLUETOOTH_LE_ADDRESS               BDAddr;
    BLUETOOTH_LE_ADDRESS               DirectAddress;
    UINT8                              RemoteDeviceState;
    INT8                               RSSI;
    UINTN                              AdvertisementDataSize;
    VOID                              *AdvertisementData;
} EFI_BLUETOOTH_LE_SCAN_CALLBACK_INFORMATION;

typedef struct _EFI_BLUETOOTH_LE_CONFIG_CONNECT_PARAMETER {
    UINT32                             Version;
    UINT16                             ScanInterval;
    UINT16                             ScanWindow;
    UINT16                             ConnIntervalMin;
    UINT16                             ConnIntervalMax;
    UINT16                             ConnLatency;
    UINT16                             SupervisionTimeout;
} EFI_BLUETOOTH_LE_CONFIG_CONNECT_PARAMETER;

struct _EFI_BLUETOOTH_LE_CONFIG_PROTOCOL;
typedef struct _EFI_BLUETOOTH_LE_CONFIG_PROTOCOL EFI_BLUETOOTH_LE_CONFIG_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_SCAN_CALLBACK_FUNCTION)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN VOID *Context, IN EFI_BLUETOOTH_LE_SCAN_CALLBACK_INFORMATION *CallbackInfo);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_SMP_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN VOID *Context, IN BLUETOOTH_LE_ADDRESS *BDAddr, IN EFI_BLUETOOTH_LE_SMP_EVENT_DATA_TYPE EventDataType, IN UINTN DataSize, IN VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_SMP_GET_DATA_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN VOID *Context, IN BLUETOOTH_LE_ADDRESS *BDAddr, IN EFI_BLUETOOTH_LE_SMP_DATA_TYPE DataType, IN OUT UINTN *DataSize, OUT VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_SMP_SET_DATA_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN VOID *Context, IN BLUETOOTH_LE_ADDRESS *BDAddr, IN EFI_BLUETOOTH_LE_SMP_DATA_TYPE Type, IN UINTN DataSize, IN VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_CONNECT_COMPLETE_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN VOID *Context, IN EFI_BLUETOOTH_CONNECT_COMPLETE_CALLBACK_TYPE CallbackType, IN BLUETOOTH_LE_ADDRESS *BDAddr, IN VOID *InputBuffer, IN UINTN InputBufferSize);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_INIT)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_SCAN)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN BOOLEAN ReScan, IN UINT32 Timeout, IN EFI_BLUETOOTH_LE_CONFIG_SCAN_PARAMETER *ScanParameter OPTIONAL, IN EFI_BLUETOOTH_LE_CONFIG_SCAN_CALLBACK_FUNCTION Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_CONNECT)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN BOOLEAN AutoReconnect, IN BOOLEAN DoBonding, IN EFI_BLUETOOTH_LE_CONFIG_CONNECT_PARAMETER *ConnectParameter OPTIONAL, IN BLUETOOTH_LE_ADDRESS *BD_ADDR);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_DISCONNECT)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN BLUETOOTH_LE_ADDRESS *BD_ADDR, IN UINT8 Reason);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_GET_DATA)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_CONFIG_DATA_TYPE DataType, IN OUT UINTN *DataSize, IN OUT VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_SET_DATA)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_CONFIG_DATA_TYPE DataType, IN UINTN DataSize, IN VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_GET_REMOTE_DATA)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_CONFIG_DATA_TYPE DataType, IN BLUETOOTH_LE_ADDRESS *BDAddr, IN OUT UINTN *DataSize, IN OUT VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_REGISTER_SMP_AUTH_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_LE_SMP_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_SEND_SMP_AUTH_DATA)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN BLUETOOTH_LE_ADDRESS *BDAddr, IN EFI_BLUETOOTH_LE_SMP_EVENT_DATA_TYPE EventDataType, IN UINTN DataSize, IN VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_REGISTER_SMP_GET_DATA_CALLBACK )(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_LE_CONFIG_SMP_GET_DATA_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_REGISTER_SMP_SET_DATA_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_LE_CONFIG_SMP_SET_DATA_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_LE_CONFIG_REGISTER_CONNECT_COMPLETE_CALLBACK)(IN EFI_BLUETOOTH_LE_CONFIG_PROTOCOL *This, IN EFI_BLUETOOTH_LE_CONFIG_CONNECT_COMPLETE_CALLBACK Callback, IN VOID *Context);

//------------------------------------------------------------------------------

struct _EFI_BLUETOOTH_LE_CONFIG_PROTOCOL {
    EFI_BLUETOOTH_LE_CONFIG_INIT                                Init;
    EFI_BLUETOOTH_LE_CONFIG_SCAN                                Scan;
    EFI_BLUETOOTH_LE_CONFIG_CONNECT                             Connect;
    EFI_BLUETOOTH_LE_CONFIG_DISCONNECT                          Disconnect;
    EFI_BLUETOOTH_LE_CONFIG_GET_DATA                            GetData;
    EFI_BLUETOOTH_LE_CONFIG_SET_DATA                            SetData;
    EFI_BLUETOOTH_LE_CONFIG_GET_REMOTE_DATA                     GetRemoteData;
    EFI_BLUETOOTH_LE_CONFIG_REGISTER_SMP_AUTH_CALLBACK          RegisterSmpAuthCallback;
    EFI_BLUETOOTH_LE_CONFIG_SEND_SMP_AUTH_DATA                  SendSmpAuthData;
    EFI_BLUETOOTH_LE_CONFIG_REGISTER_SMP_GET_DATA_CALLBACK      RegisterSmpGetDataCallback;
    EFI_BLUETOOTH_LE_CONFIG_REGISTER_SMP_SET_DATA_CALLBACK      RegisterSmpSetDataCallback;
    EFI_BLUETOOTH_LE_CONFIG_REGISTER_CONNECT_COMPLETE_CALLBACK  RegisterLinkConnectCompleteCallback;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BLUETOOTH_LE_CONFIG_PROTOCOL
//------------------------------------------------------------------------------
