//------------------------------------------------------------------------------
// @file
// EFI USBFN IO Protocol
// ADDED: UEFI 2.5
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_USBFN_IO_PROTOCOL
#define _H_EFI_USBFN_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_usb_io.h>
//------------------------------------------------------------------------------

#define EFI_USBFN_IO_PROTOCOL_GUID     { 0x32D2963A, 0xFE5D, 0x4F30, { 0xB6, 0x33, 0x6E, 0x5D, 0xC5, 0x58, 0x03, 0xCC } }

#define EFI_USBFN_IO_PROTOCOL_REVISION 0x00010001

//------------------------------------------------------------------------------

typedef enum _EFI_USBFN_PORT_TYPE {
    EfiUsbUnknownPort                  = 0,
    EfiUsbStandardDownstreamPort,
    EfiUsbChargingDownstreamPort,
    EfiUsbDedicatedChargingPort,
    EfiUsbInvalidDedicatedChargingPort
} EFI_USBFN_PORT_TYPE;

typedef enum _EFI_USB_ENDPOINT_TYPE
{
    UsbEndpointControl                 = 0x00,
    // UsbEndpointIsochronous          = 0x01,
    UsbEndpointBulk                    = 0x02,
    // UsbEndpointInterrupt            = 0x03
} EFI_USB_ENDPOINT_TYPE;

typedef enum _EFI_USBFN_DEVICE_INFO_ID
{
    EfiUsbDeviceInfoUnknown            = 0,
    EfiUsbDeviceInfoSerialNumber,
    EfiUsbDeviceInfoManufacturerName,
    EfiUsbDeviceInfoProductName
} EFI_USBFN_DEVICE_INFO_ID;

typedef enum _EFI_USBFN_ENDPOINT_DIRECTION
{
    EfiUsbEndpointDirectionHostOut     = 0,
    EfiUsbEndpointDirectionHostIn,
    EfiUsbEndpointDirectionDeviceTx    = EfiUsbEndpointDirectionHostIn,
    EfiUsbEndpointDirectionDeviceRx    = EfiUsbEndpointDirectionHostOut
} EFI_USBFN_ENDPOINT_DIRECTION;

typedef enum _EFI_USBFN_MESSAGE {
    // Nothing
    EfiUsbMsgNone = 0,
    // SETUP packet is received, returned Buffer contains EFI_USB_DEVICE_REQUEST struct
    EfiUsbMsgSetupPacket,
    // Indicates that some of the requested data has been received from the host. It is the responsibility of the
    // class driver to determine if it needs to wait for any remaining data. Returned Buffer contains
    // EFI_USBFN_TRANSFER_RESULT struct containing endpoint number, transfer status and count of bytes received.
    EfiUsbMsgEndpointStatusChangedRx,
    // Indicates that some of the requested data has been transmitted to the host. It is the responsibility of the
    // class driver to determine if anyremaining data needs to be resent. Returned Buffer contains
    // EFI_USBFN_TRANSFER_RESULT struct containing endpoint number, transferstatus andcount of bytes sent.
    EfiUsbMsgEndpointStatusChangedTx,
    // DETACH bus event signaled
    EfiUsbMsgBusEventDetach,
    // ATTACH bus event signaled
    EfiUsbMsgBusEventAttach,
    // RESET bus event signaled
    EfiUsbMsgBusEventReset,
    // SUSPEND bus event signaled
    EfiUsbMsgBusEventSuspend,
    // RESUME bus event signaled
    EfiUsbMsgBusEventResume,
    // Bus speed updated, returned buffer indicated bus speed using following enumeration named EFI_USB_BUS_SPEED
    EfiUsbMsgBusEventSpeed
} EFI_USBFN_MESSAGE;

typedef enum _EFI_USBFN_TRANSFER_STATUS {
    UsbTransferStatusUnknown           = 0,
    UsbTransferStatusComplete,
    UsbTransferStatusAborted,
    UsbTransferStatusActive,
    UsbTransferStatusNone
} EFI_USBFN_TRANSFER_STATUS;

typedef enum _EFI_USB_BUS_SPEED {
    UsbBusSpeedUnknown                 = 0,
    UsbBusSpeedLow,
    UsbBusSpeedFull,
    UsbBusSpeedHigh,
    UsbBusSpeedSuper,
    UsbBusSpeedMaximum                 = UsbBusSpeedSuper
} EFI_USB_BUS_SPEED;

typedef enum _EFI_USBFN_POLICY_TYPE
{
    EfiUsbPolicyUndefined              = 0,
    EfiUsbPolicyMaxTransactionSize,
    EfiUsbPolicyZeroLengthTerminationSupport,
    EfiUsbPolicyZeroLengthTermination
} EFI_USBFN_POLICY_TYPE;

typedef struct {
    EFI_USB_INTERFACE_DESCRIPTOR      *InterfaceDescriptor;
    EFI_USB_ENDPOINT_DESCRIPTOR      **EndpointDescriptorTable;
} EFI_USB_INTERFACE_INFO;

typedef struct {
    EFI_USB_CONFIG_DESCRIPTOR         *ConfigDescriptor;
    EFI_USB_INTERFACE_INFO           **InterfaceInfoTable;
} EFI_USB_CONFIG_INFO;

typedef struct {
    EFI_USB_DEVICE_DESCRIPTOR         *DeviceDescriptor;
    EFI_USB_CONFIG_INFO              **ConfigInfoTable;
} EFI_USB_DEVICE_INFO;

typedef struct _EFI_USBFN_TRANSFER_RESULT {
    UINTN                              BytesTransferred;
    EFI_USBFN_TRANSFER_STATUS          TransferStatus;
    UINT8                              EndpointIndex;
    EFI_USBFN_ENDPOINT_DIRECTION       Direction;
    VOID                              *Buffer;
} EFI_USBFN_TRANSFER_RESULT;

typedef union _EFI_USBFN_MESSAGE_PAYLOAD {
    EFI_USB_DEVICE_REQUEST             udr;
    EFI_USBFN_TRANSFER_RESULT          utr;
    EFI_USB_BUS_SPEED                  ubs;
} EFI_USBFN_MESSAGE_PAYLOAD;

struct _EFI_USBFN_IO_PROTOCOL;
typedef struct _EFI_USBFN_IO_PROTOCOL EFI_USBFN_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_DETECT_PORT)(IN EFI_USBFN_IO_PROTOCOL *This, OUT EFI_USBFN_PORT_TYPE *PortType);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_CONFIGURE_ENABLE_ENDPOINTS)(IN EFI_USBFN_IO_PROTOCOL *This, IN EFI_USB_DEVICE_INFO *DeviceInfo);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_GET_ENDPOINT_MAXPACKET_SIZE)(IN EFI_USBFN_IO_PROTOCOL *This, IN EFI_USB_ENDPOINT_TYPE EndpointType, IN EFI_USB_BUS_SPEED BusSpeed, OUT UINT16 *MaxPacketSize);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_GET_DEVICE_INFO)(IN EFI_USBFN_IO_PROTOCOL *This, IN EFI_USBFN_DEVICE_INFO_ID Id, IN OUT UINTN *BufferSize, OUT VOID *Buffer OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_GET_VENDOR_ID_PRODUCT_ID)(IN EFI_USBFN_IO_PROTOCOL *This, OUT UINT16 *Vid, OUT UINT16 *Pid);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_ABORT_TRANSFER)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINT8 EndpointIndex, IN EFI_USBFN_ENDPOINT_DIRECTION Direction);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_GET_ENDPOINT_STALL_STATE)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINT8 EndpointIndex, IN EFI_USBFN_ENDPOINT_DIRECTION Direction, IN OUT BOOLEAN *State);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_SET_ENDPOINT_STALL_STATE)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINT8 EndpointIndex, IN EFI_USBFN_ENDPOINT_DIRECTION Direction, IN BOOLEAN State);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_EVENTHANDLER)(IN EFI_USBFN_IO_PROTOCOL *This, OUT EFI_USBFN_MESSAGE *Message, IN OUT UINTN *PayloadSize, OUT EFI_USBFN_MESSAGE_PAYLOAD *Payload);
typedef EFI_STATUS (EFIAPI *EFI_USBFN_IO_TRANSFER)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINT8 EndpointIndex, IN EFI_USBFN_ENDPOINT_DIRECTION Direction, IN OUT UINTN *BufferSize, IN OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_GET_MAXTRANSFER_SIZE)(IN EFI_USBFN_IO_PROTOCOL *This, OUT UINTN *MaxTransferSize);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_ALLOCATE_TRANSFER_BUFFER)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINTN Size, OUT VOID **Buffer);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_FREE_TRANSFER_BUFFER)(IN EFI_USBFN_IO_PROTOCOL *This, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_START_CONTROLLER)(IN EFI_USBFN_IO_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_STOP_CONTROLLER)(IN EFI_USBFN_IO_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_SET_ENDPOINT_POLICY)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINT8 EndpointIndex, IN EFI_USBFN_ENDPOINT_DIRECTION Direction, IN EFI_USBFN_POLICY_TYPE PolicyType, IN UINTN BufferSize, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI * EFI_USBFN_IO_GET_ENDPOINT_POLICY)(IN EFI_USBFN_IO_PROTOCOL *This, IN UINT8 EndpointIndex, IN EFI_USBFN_ENDPOINT_DIRECTION Direction, IN EFI_USBFN_POLICY_TYPE PolicyType, IN OUT UINTN *BufferSize, IN OUT VOID *Buffer);

//------------------------------------------------------------------------------

typedef struct _EFI_USBFN_IO_PROTOCOL {
    UINT32                                       Revision;
    EFI_USBFN_IO_DETECT_PORT                     DetectPort;
    EFI_USBFN_IO_CONFIGURE_ENABLE_ENDPOINTS      ConfigureEnableEndpoints;
    EFI_USBFN_IO_GET_ENDPOINT_MAXPACKET_SIZE     GetEndpointMaxPacketSize;
    EFI_USBFN_IO_GET_DEVICE_INFO                 GetDeviceInfo;
    EFI_USBFN_IO_GET_VENDOR_ID_PRODUCT_ID        GetVendorIdProductId;
    EFI_USBFN_IO_ABORT_TRANSFER                  AbortTransfer;
    EFI_USBFN_IO_GET_ENDPOINT_STALL_STATE        GetEndpointStallState;
    EFI_USBFN_IO_SET_ENDPOINT_STALL_STATE        SetEndpointStallState;
    EFI_USBFN_IO_EVENTHANDLER                    EventHandler;
    EFI_USBFN_IO_TRANSFER                        Transfer;
    EFI_USBFN_IO_GET_MAXTRANSFER_SIZE            GetMaxTransferSize;
    EFI_USBFN_IO_ALLOCATE_TRANSFER_BUFFER        AllocateTransferBuffer;
    EFI_USBFN_IO_FREE_TRANSFER_BUFFER            FreeTransferBuffer;
    EFI_USBFN_IO_START_CONTROLLER                StartController;
    EFI_USBFN_IO_STOP_CONTROLLER                 StopController;
    EFI_USBFN_IO_SET_ENDPOINT_POLICY             SetEndpointPolicy;
    EFI_USBFN_IO_GET_ENDPOINT_POLICY             GetEndpointPolicy;
} EFI_USBFN_IO_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_USBFN_IO_PROTOCOL
//------------------------------------------------------------------------------
