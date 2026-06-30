//------------------------------------------------------------------------------
// @file
// EFI Bluetooth Attribute Protocol
// ADDED: UEFI 2.7
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL
#define _H_EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL_GUID                   { 0x898890E9, 0x84B2, 0x4F3A, { 0x8C, 0x58, 0xD8, 0x57, 0x78, 0x13, 0xE0, 0xAC } }

#define EFI_BLUETOOTH_ATTRIBUTE_SERVICE_BINDING_PROTOCOL_GUID   { 0x5639867A, 0x8C8E, 0x408D, { 0xAC, 0x2F, 0x4B, 0x61, 0xBD, 0xC0, 0xBB, 0xBB } }

//------------------------------------------------------------------------------

typedef struct _EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_NOTIFICATION {
    UINT16                                                      AttributeHandle;
} EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_NOTIFICATION;

typedef struct _EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_INDICATION {
    UINT16                                                      AttributeHandle;
} EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_INDICATION;

typedef struct _EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER {
    UINT32                                                      Version;
    UINT8                                                       AttributeOpCode;
    union {
        EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_NOTIFICATION Notification;
        EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER_INDICATION   Indication;
    } Parameter;
} EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER;

typedef struct _EFI_BLUETOOTH_UUID {
    UINT8                                                       Length;
    union {
        UINT16                                                  Uuid16;
        UINT32                                                  Uuid32;
        UINT8                                                   Uuid128[16];
    } Data;
} EFI_BLUETOOTH_UUID;

typedef union {
    struct {
        UINT16                                                  Readable : 1;
        UINT16                                                  ReadEncryption : 1;
        UINT16                                                  ReadAuthentication : 1;
        UINT16                                                  ReadAuthorization : 1;
        UINT16                                                  ReadKeySize : 5;
        UINT16                                                  Reserved1 : 7;
        UINT16                                                  Writeable : 1;
        UINT16                                                  WriteEncryption : 1;
        UINT16                                                  WriteAuthentication : 1;
        UINT16                                                  WriteAuthorization : 1;
        UINT16                                                  WriteKeySize : 5;
        UINT16                                                  Reserved2 : 7;
    } Permission;
    UINT32                                                      Data32;
} EFI_BLUETOOTH_ATTRIBUTE_PERMISSION;

typedef struct _EFI_BLUETOOTH_ATTRIBUTE_HEADER {
    EFI_BLUETOOTH_UUID                                          Type;
    UINT16                                                      Length;
    UINT16                                                      AttributeHandle;
    EFI_BLUETOOTH_ATTRIBUTE_PERMISSION                          AttributePermission;
} EFI_BLUETOOTH_ATTRIBUTE_HEADER;

typedef struct _EFI_BLUETOOTH_GATT_PRIMARY_SERVICE_INFO {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                              Header;
    UINT16                                                      EndGroupHandle;
    EFI_BLUETOOTH_UUID                                          ServiceUuid;
} EFI_BLUETOOTH_GATT_PRIMARY_SERVICE_INFO;

typedef struct _EFI_BLUETOOTH_GATT_INCLUDE_SERVICE_INFO {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                              Header;
    UINT16                                                      StartGroupHandle;
    UINT16                                                      EndGroupHandle;
    EFI_BLUETOOTH_UUID                                          ServiceUuid;
} EFI_BLUETOOTH_GATT_INCLUDE_SERVICE_INFO;

typedef struct _EFI_BLUETOOTH_GATT_CHARACTERISTIC_INFO {
   EFI_BLUETOOTH_ATTRIBUTE_HEADER                               Header;
   UINT8                                                        CharacteristicProperties;
   UINT16                                                       CharacteristicValueHandle;
   EFI_BLUETOOTH_UUID                                           CharacteristicUuid;
} EFI_BLUETOOTH_GATT_CHARACTERISTIC_INFO;

typedef struct _EFI_BLUETOOTH_GATT_CHARACTERISTIC_DESCRIPTOR_INFO {
    EFI_BLUETOOTH_ATTRIBUTE_HEADER                              Header;
    EFI_BLUETOOTH_UUID                                          CharacteristicDescriptorUuid;
} EFI_BLUETOOTH_GATT_CHARACTERISTIC_DESCRIPTOR_INFO;

typedef struct _EFI_BLUETOOTH_LE_DEVICE_INFO {
    UINT32                                                      Version;
    BLUETOOTH_LE_ADDRESS                                        BD_ADDR;
    BLUETOOTH_LE_ADDRESS                                        DirectAddress;
    UINT8                                                       RSSI;
    UINTN                                                       AdvertismentDataSize;
    VOID                                                       *AdvertismentData;
} EFI_BLUETOOTH_LE_DEVICE_INFO;

struct _EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL;
typedef struct _EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_FUNCTION)(IN EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL *This, IN VOID *Data, IN UINTN DataLength, IN VOID *Context);

typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_SEND_REQUEST)(IN EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL *This, IN VOID *Data, IN UINTN DataLength, IN EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_FUNCTION Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_REGISTER_FOR_SERVER_NOTIFICATION)(IN EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL *This, IN EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_PARAMETER *CallbackParameter, IN EFI_BLUETOOTH_ATTRIBUTE_CALLBACK_FUNCTION Callback, IN VOID *Context);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_GET_SERVICE_INFO)(IN EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL *This, OUT UINTN *ServiceInfoSize, OUT VOID **ServiceInfo);
typedef EFI_STATUS (EFIAPI *EFI_BLUETOOTH_ATTRIBUTE_GET_DEVICE_INFO)(IN EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL *This, OUT UINTN *DeviceInfoSize, OUT VOID **DeviceInfo);

//------------------------------------------------------------------------------

struct _EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL {
    EFI_BLUETOOTH_ATTRIBUTE_SEND_REQUEST                        SendRequest;
    EFI_BLUETOOTH_ATTRIBUTE_REGISTER_FOR_SERVER_NOTIFICATION    RegisterForServerNotification;
    EFI_BLUETOOTH_ATTRIBUTE_GET_SERVICE_INFO                    GetServiceInfo;
    EFI_BLUETOOTH_ATTRIBUTE_GET_DEVICE_INFO                     GetDeviceInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_BLUETOOTH_ATTRIBUTE_PROTOCOL
//------------------------------------------------------------------------------
