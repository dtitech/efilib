//------------------------------------------------------------------------------
// @file
// EFI Bluetooth IO Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BLUETOOTH_IO_PROTOCOL
#define _H_EFI_BLUETOOTH_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_BLUETOOTH_IO_PROTOCOL_GUID                     { 0x467313DE, 0x4E30, 0x43F1, { 0x94, 0x3E, 0x32, 0x3F, 0x89, 0x84, 0x5D, 0xB5 } }

#define EFI_BLUETOOTH_IO_SERVICE_BINDING_PROTOCOL_GUID     { 0x388278D3, 0x7B85, 0x42F0, { 0xAB, 0xA9, 0xFB, 0x4B, 0xFD, 0x69, 0xF5, 0xAB } }

//------------------------------------------------------------------------------

typedef struct _EFI_BLUETOOTH_DEVICE_INFO {
    UINT32                             Version;
    BLUETOOTH_ADDRESS                  BD_ADDR;
    UINT8                              PageScanRepetitionMode;
    BLUETOOTH_CLASS_OF_DEVICE          ClassOfDevice;
    UINT16                             ClockOffset;
    UINT8                              RSSI;
    UINT8                              ExtendedInquiryResponse[240];
} EFI_BLUETOOTH_DEVICE_INFO;

struct  _EFI_BLUETOOTH_IO_PROTOCOL;
typedef struct  _EFI_BLUETOOTH_IO_PROTOCOL EFI_BLUETOOTH_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_ASYNC_FUNC_CALLBACK)(IN UINT16 ChannelID, IN VOID *Data, IN UINTN DataLength, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK)(IN VOID *Data, IN UINTN DataLength, IN VOID *Context);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_GET_DEVICE_INFO)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, OUT UINTN *DeviceInfoSize, OUT VOID **DeviceInfo);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_GET_SDP_INFO)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, OUT UINTN *SdpInfoSize, OUT VOID **SdpInfo);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RAW_SEND)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN OUT UINTN *BufferSize, IN VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RAW_RECEIVE)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RAW_ASYNC_RECEIVE)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN BOOLEAN IsNewTransfer, IN UINTN PollingInterval, IN UINTN DataLength, IN EFI_BLUETOOTH_IO_ASYNC_FUNC_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_SEND)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN EFI_HANDLE Handle, IN OUT UINTN *BufferSize, IN VOID *Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_RECEIVE)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN EFI_HANDLE Handle, OUT UINTN *BufferSize, OUT VOID **Buffer, IN UINTN Timeout);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_ASYNC_RECEIVE)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN EFI_HANDLE Handle, IN EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_CONNECT)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, OUT EFI_HANDLE *Handle, IN UINT16 Psm, IN UINT16 Mtu, IN EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_DISCONNECT)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, IN EFI_HANDLE Handle);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_IO_L2CAP_REGISTER_SERVICE)(IN EFI_BLUETOOTH_IO_PROTOCOL *This, OUT EFI_HANDLE *Handle, IN UINT16 Psm, IN UINT16 Mtu, IN EFI_BLUETOOTH_IO_CHANNEL_SERVICE_CALLBACK Callback, IN VOID *Context);

//------------------------------------------------------------------------------

struct  _EFI_BLUETOOTH_IO_PROTOCOL {
    EFI_BLUETOOTH_IO_GET_DEVICE_INFO             GetDeviceInfo;
    EFI_BLUETOOTH_IO_GET_SDP_INFO                GetSdpInfo;
    EFI_BLUETOOTH_IO_L2CAP_RAW_SEND              L2CapRawSend;
    EFI_BLUETOOTH_IO_L2CAP_RAW_RECEIVE           L2CapRawReceive;
    EFI_BLUETOOTH_IO_L2CAP_RAW_ASYNC_RECEIVE     L2CapRawAsyncReceive;
    EFI_BLUETOOTH_IO_L2CAP_SEND                  L2CapSend;
    EFI_BLUETOOTH_IO_L2CAP_RECEIVE               L2CapReceive;
    EFI_BLUETOOTH_IO_L2CAP_ASYNC_RECEIVE         L2CapAsyncReceive;
    EFI_BLUETOOTH_IO_L2CAP_CONNECT               L2CapConnect;
    EFI_BLUETOOTH_IO_L2CAP_DISCONNECT            L2CapDisconnect;
    EFI_BLUETOOTH_IO_L2CAP_REGISTER_SERVICE      L2CapRegisterService;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BLUETOOTH_IO_PROTOCOL
//------------------------------------------------------------------------------
