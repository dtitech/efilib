//------------------------------------------------------------------------------
// @file
// EFI Device Path and Utils Protocols
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEVICE_PATH_PROTOCOL
#define _H_EFI_DEVICE_PATH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------
#include <protocol/efi_debugport.h>
//------------------------------------------------------------------------------

#define EFI_DEVICE_PATH_PROTOCOL_GUID                 { 0x09576E91, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }
#define EFI_DEVICE_PATH_UTILITIES_PROTOCOL_GUID       { 0x0379BE4E, 0XD706, 0x437D, { 0xB0, 0x37, 0xED, 0xB8, 0x2F, 0xB7, 0x72, 0xA4 } }
#define EFI_DEVICE_PATH_TO_TEXT_PROTOCOL_GUID         { 0x8B843E20, 0x8132, 0x4852, { 0x90, 0xCC, 0x55, 0x1A, 0x4E, 0x4A, 0x7F, 0x1C } }
#define EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL_GUID       { 0x05C99A21, 0xC70F, 0x4AD2, { 0x8A, 0x5F, 0x35, 0xDF, 0x33, 0x43, 0xF5, 0x1E } }
#define EFI_LOADED_IMAGE_DEVICE_PATH_PROTOCOL_GUID    { 0xBC62157E, 0x3E33, 0x4FEC, { 0x99, 0x20, 0x2D, 0x3B, 0x36, 0xD7, 0x50, 0xDF } }

#define EFI_PC_ANSI_GUID                              { 0xE0C14753, 0xF9BE, 0x11D2, {0x9A, 0x0C, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define EFI_VT_100_GUID                               { 0xDFA66065, 0xB419, 0x11D3, {0x9A, 0x2D, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define EFI_VT_100_PLUS_GUID                          { 0x7BAEC70B, 0x57E0, 0x4C76, {0x8E, 0x87, 0x2F, 0x9E, 0x28, 0x08, 0x83, 0x43 } }
#define EFI_VT_UTF8_GUID                              { 0xAD15A0D6, 0x8BEC, 0x4ACF, {0xA0, 0x73, 0xD0, 0x1D, 0xE7, 0x7E, 0x2D, 0x88 } }
#define EFI_UART_FLOW_CONTROL_GUID                    { 0x37499A9D, 0x542F, 0x4C89, {0xA0, 0x26, 0x35, 0xDA, 0x14, 0x20, 0x94, 0xE4 } }
#define EFI_SAS_DEVICE_PATH_GUID                      { 0xD487DDB4, 0x008B, 0x11D9, {0xAF, 0xDC, 0x00, 0x10, 0x83, 0xFF, 0xCA, 0x4D } }

// Device Path Node Type
#define EFI_HW_DEVICE_PATH_TYPE                            0x01
#define EFI_ACPI_DEVICE_PATH_TYPE                          0x02
#define EFI_MSG_DEVICE_PATH_TYPE                           0x03
#define EFI_MEDIA_DEVICE_PATH_TYPE                         0x04
#define EFI_BBS_DEVICE_PATH_TYPE                           0x05
#define EFI_END_OF_HARDWARE_DEVICE_PATH_TYPE               0x7F

// 0x01 - Hardware Device Path Subtypes
#define EFI_DEVICE_PATH_SUBTYPE_PCI                        0x01
#define EFI_DEVICE_PATH_SUBTYPE_PCCARD                     0x02
#define EFI_DEVICE_PATH_SUBTYPE_MEMMAP                     0x03
#define EFI_DEVICE_PATH_SUBTYPE_VENDOR                     0x04
#define EFI_DEVICE_PATH_SUBTYPE_CONTROLLER                 0x05
#define EFI_DEVICE_PATH_SUBTYPE_BMC                        0x06

// 0x02 - ACPI Device Path Subtypes
#define EFI_DEVICE_PATH_SUBTYPE_ACPI                       0x01
#define EFI_DEVICE_PATH_SUBTYPE_ACPI_EX                    0x02
#define EFI_DEVICE_PATH_SUBTYPE_ADR                        0x03
#define EFI_DEVICE_PATH_SUBTYPE_NVDIMM                     0x04

// 0x03 - Messaging Device Path Subtypes
#define EFI_DEVICE_PATH_SUBTYPE_ATAPI                      0x01
#define EFI_DEVICE_PATH_SUBTYPE_SCSI                       0x02
#define EFI_DEVICE_PATH_SUBTYPE_FIBRECHANNEL               0x03
#define EFI_DEVICE_PATH_SUBTYPE_1394                       0x04
#define EFI_DEVICE_PATH_SUBTYPE_USB                        0x05
#define EFI_DEVICE_PATH_SUBTYPE_I2O                        0x06
#define EFI_DEVICE_PATH_SUBTYPE_INFINIBAND                 0x09
#define EFI_DEVICE_PATH_SUBTYPE_UART_FLOW_CONTROL          0x0A
#define EFI_DEVICE_PATH_SUBTYPE_SAS                        0x0A
#define EFI_DEVICE_PATH_SUBTYPE_VENDOR_MESSAGING           0x0A
#define EFI_DEVICE_PATH_SUBTYPE_MAC_ADDRESS                0x0B
#define EFI_DEVICE_PATH_SUBTYPE_IPV4                       0x0C
#define EFI_DEVICE_PATH_SUBTYPE_IPV6                       0x0D
#define EFI_DEVICE_PATH_SUBTYPE_UART                       0x0E
#define EFI_DEVICE_PATH_SUBTYPE_USB_CLASS                  0x0F
#define EFI_DEVICE_PATH_SUBTYPE_USB_WWID                   0x10
#define EFI_DEVICE_PATH_SUBTYPE_DEVICE_LOGICAL_UNIT        0x11
#define EFI_DEVICE_PATH_SUBTYPE_SATA                       0x12
#define EFI_DEVICE_PATH_SUBTYPE_ISCSI                      0x13
#define EFI_DEVICE_PATH_SUBTYPE_VLAN                       0x14
#define EFI_DEVICE_PATH_SUBTYPE_FIBRECHANNEL_EX            0x15
#define EFI_DEVICE_PATH_SUBTYPE_SAS_EX                     0x16
#define EFI_DEVICE_PATH_SUBTYPE_NVME_NAMESPACE             0x17
#define EFI_DEVICE_PATH_SUBTYPE_URI                        0x18
#define EFI_DEVICE_PATH_SUBTYPE_UFS                        0x19
#define EFI_DEVICE_PATH_SUBTYPE_SD                         0x1A
#define EFI_DEVICE_PATH_SUBTYPE_BLUETOOTH                  0x1B
#define EFI_DEVICE_PATH_SUBTYPE_WIRELESS                   0x1C
#define EFI_DEVICE_PATH_SUBTYPE_EMMC                       0x1D
#define EFI_DEVICE_PATH_SUBTYPE_BLUETOOTH_LE               0x1E
#define EFI_DEVICE_PATH_SUBTYPE_DNS                        0x1F
#define EFI_DEVICE_PATH_SUBTYPE_NVDIMM_NAMESPACE           0x20
#define EFI_DEVICE_PATH_SUBTYPE_REST_SERVICE               0x21
#define EFI_DEVICE_PATH_SUBTYPE_VENDOR_REST_SERVICE        0x21
#define EFI_DEVICE_PATH_SUBTYPE_NVMEOF_NAMESPACE           0x22

// 0x04 - Media Device Path Subtypes
#define EFI_DEVICE_PATH_SUBTYPE_HARD_DRIVE                 0x01
#define EFI_DEVICE_PATH_SUBTYPE_CDROM                      0x02
#define EFI_DEVICE_PATH_SUBTYPE_VENDOR_DEFINED             0x03
#define EFI_DEVICE_PATH_SUBTYPE_FILE_PATH                  0x04
#define EFI_DEVICE_PATH_SUBTYPE_MEDIA_PROTOCOL             0x05
#define EFI_DEVICE_PATH_SUBTYPE_PIWG_FW_FILE               0x06
#define EFI_DEVICE_PATH_SUBTYPE_PIWG_FW_VOLUME             0x07
#define EFI_DEVICE_PATH_SUBTYPE_RELATIVE_OFFSET_RANGE      0x08
#define EFI_DEVICE_PATH_SUBTYPE_RAM_DISK                   0x09

// 0x05 - BIOS Boot Specification Device Path Subtypes
#define EFI_DEVICE_PATH_SUBTYPE_BBS                        0x01

// 0x7F - End of Hardware Device Path Subtypes
#define EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE                 0xFF
#define EFI_END_INSTANCE_DEVICE_PATH_SUBTYPE               0x01

//------------------------------------------------------------------------------

#define PNP_EISA_ID_CONST                   0x41D0
#define EISA_ID(mName, mNum)                ((UINT32) ((mName) | (mNum) << 16))
#define EISA_PNP_ID(mPNPId)                 (EISA_ID(PNP_EISA_ID_CONST, (mPNPId)))

#define PNP_EISA_ID_MASK                    0xFFFF
#define EISA_ID_TO_NUM(mId)                 ((mId) >> 16)

#define NO_DISK_SIGNATURE                   0x00
#define SIGNATURE_TYPE_MBR                  0x01
#define SIGNATURE_TYPE_GUID                 0x02

#define USB_CLASS_AUDIO                     0x01
#define USB_CLASS_CDCCONTROL                0x02
#define USB_CLASS_HID                       0x03
#define USB_CLASS_IMAGE                     0x06
#define USB_CLASS_PRINTER                   0x07
#define USB_CLASS_MASS_STORAGE              0x08
#define USB_CLASS_HUB                       0x09
#define USB_CLASS_CDCDATA                   0x0A
#define USB_CLASS_SMART_CARD                0x0B
#define USB_CLASS_VIDEO                     0x0E
#define USB_CLASS_DIAGNOSTIC                0xDC
#define USB_CLASS_WIRELESS                  0xE0
#define USB_CLASS_RESERVE                   0xFE

#define USB_SUBCLASS_FW_UPDATE              0x01
#define USB_SUBCLASS_IRDA_BRIDGE            0x02
#define USB_SUBCLASS_TEST                   0x03

#define RFC_1700_TCP_PROTOCOL               0x06
#define RFC_1700_UDP_PROTOCOL               0x11

#define BBS_TYPE_RESERVED                   0x00
#define BBS_TYPE_FLOPPY                     0x01
#define BBS_TYPE_HARDDRIVE                  0x02
#define BBS_TYPE_CDROM                      0x03
#define BBS_TYPE_PCMCIA                     0x04
#define BBS_TYPE_USB                        0x05
#define BBS_TYPE_EMBEDDED_NETWORK           0x06
#define BBS_TYPE_BEV_DEVICE                 0x80
#define BBS_TYPE_UNKNOWN                    0xFF

//------------------------------------------------------------------------------
#pragma pack(push,1)
//------------------------------------------------------------------------------

typedef struct _EFI_DEVICE_PATH_PROTOCOL {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
} EFI_DEVICE_PATH_PROTOCOL;

typedef struct _EFI_PCI_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   Function;
    UINT8                                   Device;
} EFI_PCI_DEVICE_PATH;

typedef struct _EFI_PCCARD_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   FunctionNumber;
} EFI_PCCARD_DEVICE_PATH;

typedef struct _EFI_MEMORY_MAPPED_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  MemoryType;
    UINT64                                  StartAddress;
    UINT64                                  EndAddress;
} EFI_MEMORY_MAPPED_DEVICE_PATH;

typedef struct _EFI_VENDOR_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                VendorGUID;
    UINT8                                   VendorDefinedData[];
} EFI_VENDOR_DEVICE_PATH;

typedef struct _EFI_CONTROLLER_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  ControllerNumber;
} EFI_CONTROLLER_DEVICE_PATH;

typedef struct _EFI_BMC_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   InterfaceType;
    UINT64                                  BaseAddress;
} EFI_BMC_DEVICE_PATH;

typedef struct _EFI_ACPI_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  HID;
    UINT32                                  UID;
} EFI_ACPI_DEVICE_PATH;

typedef struct _EFI_ACPI_EX_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  HID;
    UINT32                                  UID;
    UINT32                                  CID;
    CHAR8                                   Strings[];
} EFI_ACPI_EX_DEVICE_PATH;

typedef struct _EFI_ADR_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  _ADR[];
} EFI_ADR_DEVICE_PATH;

typedef struct _EFI_NVDIMM_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  NFITDeviceHandle;
} EFI_NVDIMM_DEVICE_PATH;

typedef struct _EFI_ATAPI_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   PrimarySecondary;
    UINT8                                   SlaveMaster;
    UINT16                                  LUN;
} EFI_ATAPI_DEVICE_PATH;

typedef struct _EFI_SCSI_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  PUN;
    UINT16                                  LUN;
} EFI_SCSI_DEVICE_PATH;

typedef struct _EFI_FIBRECHANNEL_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  Reserved;
    UINT64                                  WWN;
    UINT64                                  LUN;
} EFI_FIBRECHANNEL_DEVICE_PATH;

typedef struct _EFI_1394_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  Reserved;
    UINT64                                  Guid;
} EFI_1394_DEVICE_PATH;

typedef struct _EFI_USB_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   ParentPortNumber;
    UINT8                                   InterfaceNumber;
} EFI_USB_DEVICE_PATH;

typedef struct _EFI_I2O_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  TID;
} EFI_I2O_DEVICE_PATH;

typedef struct _EFI_INFINIBAND_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  ResourceFlags;
    EFI_GUID                                PortGID;
    UINT64                                  ServiceId;
    UINT64                                  TargetPortId;
    UINT64                                  DeviceId;
} EFI_INFINIBAND_DEVICE_PATH;

typedef struct _EFI_UART_FLOW_CONTROL_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                VendorGUID;
    UINT32                                  FlowControlMap;
} EFI_UART_FLOW_CONTROL_DEVICE_PATH;

typedef struct _EFI_SAS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                VendorGUID;
    UINT32                                  Reserved;
    UINT64                                  SasAddress;
    UINT64                                  LUN;
    UINT16                                  DeviceTopology;
    UINT16                                  RelativeTargetPort;
} EFI_SAS_DEVICE_PATH;

typedef struct _EFI_MAC_ADDRESS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_MAC_ADDRESS                         MACAddress;
    UINT8                                   IfType;
} EFI_MAC_ADDRESS_DEVICE_PATH;

typedef struct _EFI_IPV4_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_IPv4_ADDRESS                        LocalIpAddress;
    EFI_IPv4_ADDRESS                        RemoteIpAddress;
    UINT16                                  LocalPort;
    UINT16                                  RemotePort;
    UINT16                                  Protocol;
    BOOLEAN                                 StaticIpAddress;
    EFI_IPv4_ADDRESS                        GatewayIpAddress;
    EFI_IPv4_ADDRESS                        SubnetMask;
} EFI_IPV4_DEVICE_PATH;

typedef struct _EFI_IPV6_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_IPv6_ADDRESS                        LocalIpAddress;
    EFI_IPv6_ADDRESS                        RemoteIpAddress;
    UINT16                                  LocalPort;
    UINT16                                  RemotePort;
    UINT16                                  Protocol;
    UINT8                                   IPAddressOrigin;
    UINT8                                   PrefixLength;
    EFI_IPv6_ADDRESS                        GatewayIpAddress;
} EFI_IPV6_DEVICE_PATH;

typedef struct _EFI_UART_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  Reserved;
    UINT64                                  BaudRate;
    UINT8                                   DataBits;
    UINT8                                   Parity;
    UINT8                                   StopBits;
} EFI_UART_DEVICE_PATH;

typedef struct _EFI_USB_CLASS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  VendorId;
    UINT16                                  ProductId;
    UINT8                                   DeviceClass;
    UINT8                                   DeviceSubClass;
    UINT8                                   DeviceProtocol;
} EFI_USB_CLASS_DEVICE_PATH;

typedef struct _EFI_USB_WWID_DEVICE_PATH {    
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  InterfaceNumber;
    UINT16                                  VendorId;
    UINT16                                  ProductId;
    CHAR16                                  SerialNumber[];
} EFI_USB_WWID_DEVICE_PATH;

typedef struct _EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   LUN;
} EFI_DEVICE_LOGICAL_UNIT_DEVICE_PATH;

typedef struct _EFI_SATA_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  HBAPortNumber;
    UINT16                                  PortMultiplierPortNumber;
    UINT16                                  LUN;
} EFI_SATA_DEVICE_PATH;

typedef struct _EFI_ISCSI_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  Protocol;
    UINT16                                  Options;
    UINT8                                   LUN[8];                  // BIGENDIAN
    UINT16                                  TargetPortalGroupTag;
    CHAR8                                   TargetName[];
} EFI_ISCSI_DEVICE_PATH;

typedef struct _EFI_VLAN_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  Vlanid;
} EFI_VLAN_DEVICE_PATH;

typedef struct _EFI_FIBRECHANNEL_EX_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  Reserved;
    UINT8                                   WWN[8];                  // BIGENDIAN
    UINT8                                   LUN[8];                  // BIGENDIAN
} EFI_FIBRECHANNEL_EX_DEVICE_PATH;

typedef struct _EFI_SAS_EX_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   SasAddress[8];           // BIGENDIAN
    UINT8                                   LUN[8];                  // BIGENDIAN
    UINT16                                  DeviceTopology;
    UINT16                                  RelativeTargetPort;
} EFI_SAS_EX_DEVICE_PATH;

typedef struct _EFI_NVME_NAMESPACE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  NamespaceId;
    UINT64                                  NamespaceUuid;
} EFI_NVME_NAMESPACE_DEVICE_PATH;

typedef struct _EFI_URI_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    CHAR8                                   Uri[];
} EFI_URI_DEVICE_PATH;

typedef struct _EFI_UFS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   PUN;
    UINT8                                   LUN;
} EFI_UFS_DEVICE_PATH;

typedef struct _EFI_SD_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   SlotNumber;
} EFI_SD_DEVICE_PATH;

typedef struct _EFI_BLUETOOTH_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   DeviceAddress[6];
} EFI_BLUETOOTH_DEVICE_PATH;

typedef struct _EFI_WIRELESS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    CHAR8                                   SSID[32];
} EFI_WIRELESS_DEVICE_PATH;

typedef struct _EFI_EMMC_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   SlotNumber;
} EFI_EMMC_DEVICE_PATH;

typedef struct _EFI_BLUETOOTH_LE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   DeviceAddress[6];
    UINT8                                   AddressType;
} EFI_BLUETOOTH_LE_DEVICE_PATH;

typedef struct _EFI_DNS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    BOOLEAN                                 IsIPv6;
    EFI_IP_ADDRESS                          DNSServerAddress[];
} EFI_DNS_DEVICE_PATH;

typedef struct _EFI_NVDIMM_NAMESPACE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                Uuid;
} EFI_NVDIMM_NAMESPACE_PATH;

typedef struct _EFI_REST_SERVICE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   RESTService;
    UINT8                                   AccessMode;
} EFI_REST_SERVICE_DEVICE_PATH;

typedef struct _EFI_VENDOR_REST_SERVICE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   RESTService;
    UINT8                                   AccessMode;
    EFI_GUID                                VendorGUID;
    UINT8                                   VendorDefinedData[];
} EFI_VENDOR_REST_SERVICE_DEVICE_PATH;

typedef struct _EFI_NVMEOF_NAMESPACE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT8                                   NIDT;
    UINT8                                   NID[16];
    UINT8                                   SubsystemNQN[];
} EFI_NVMEOF_NAMESPACE_DEVICE_PATH;

typedef struct _EFI_HARDDRIVE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  PartitionNumber;
    UINT64                                  PartitionStart;
    UINT64                                  PartitionSize;
    UINT8                                   Signature[16];
    UINT8                                   PartitionFormat;
    UINT8                                   SignatureType;
} EFI_HARDDRIVE_DEVICE_PATH;

typedef struct _EFI_CDROM_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  BootEntry;
    UINT64                                  PartitionStart;
    UINT64                                  PartitionSize;
} EFI_CDROM_DEVICE_PATH;

typedef struct _EFI_FILEPATH_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    CHAR16                                  PathName[];
} EFI_FILEPATH_DEVICE_PATH;

typedef struct _EFI_MEDIA_PROTOCOL_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                ProtocolGUID;
} EFI_MEDIA_PROTOCOL_DEVICE_PATH;

typedef struct _EFI_PIWG_FW_FILE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                Name;
} EFI_PIWG_FW_FILE_DEVICE_PATH;

typedef struct _EFI_PIWG_FW_VOLUME_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    EFI_GUID                                Name;
} EFI_PIWG_FW_VOLUME_DEVICE_PATH;

typedef struct _EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT32                                  Reserved;
    UINT64                                  StartingOffset;
    UINT64                                  EndingOffset;
} EFI_RELATIVE_OFFSET_RANGE_DEVICE_PATH;

typedef struct _EFI_RAM_DISK_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT64                                  StartingAddress;
    UINT64                                  EndingAddress;
    EFI_GUID                                DiskTypeGUID;
    UINT16                                  DiskInstance;
} EFI_RAM_DISK_DEVICE_PATH;

typedef struct _EFI_BBS_DEVICE_PATH {
    UINT8                                   Type;
    UINT8                                   SubType;
    UINT16                                  Length;
    UINT16                                  DeviceType;
    UINT16                                  StatusFlag;
    CHAR8                                   DescriptionString[];
} EFI_BBS_DEVICE_PATH;

//------------------------------------------------------------------------------
#pragma pack(pop)
//------------------------------------------------------------------------------

typedef UINTN (EFIAPI *EFI_DEVICE_PATH_UTILS_GET_DEVICE_PATH_SIZE)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_UTILS_DUP_DEVICE_PATH)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_UTILS_APPEND_PATH)(IN CONST EFI_DEVICE_PATH_PROTOCOL *Src1, IN CONST EFI_DEVICE_PATH_PROTOCOL *Src2);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_UTILS_APPEND_NODE)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath, IN CONST EFI_DEVICE_PATH_PROTOCOL *DeviceNode);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_UTILS_APPEND_INSTANCE)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath, IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePathInstance);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_UTILS_GET_NEXT_INSTANCE)(IN OUT EFI_DEVICE_PATH_PROTOCOL **DevicePathInstance, OUT UINTN *DevicePathInstanceSize OPTIONAL);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_UTILS_CREATE_NODE)(IN UINT8 NodeType, IN UINT8 NodeSubType, IN UINT16 NodeLength);
typedef BOOLEAN (EFIAPI *EFI_DEVICE_PATH_UTILS_IS_MULTI_INSTANCE)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath);

typedef struct _EFI_DEVICE_PATH_UTILITIES_PROTOCOL {
    EFI_DEVICE_PATH_UTILS_GET_DEVICE_PATH_SIZE   GetDevicePathSize;
    EFI_DEVICE_PATH_UTILS_DUP_DEVICE_PATH        DuplicateDevicePath;
    EFI_DEVICE_PATH_UTILS_APPEND_PATH            AppendDevicePath;
    EFI_DEVICE_PATH_UTILS_APPEND_NODE            AppendDeviceNode;
    EFI_DEVICE_PATH_UTILS_APPEND_INSTANCE        AppendDevicePathInstance;
    EFI_DEVICE_PATH_UTILS_GET_NEXT_INSTANCE      GetNextDevicePathInstance;
    EFI_DEVICE_PATH_UTILS_IS_MULTI_INSTANCE      IsDevicePathMultiInstance;
    EFI_DEVICE_PATH_UTILS_CREATE_NODE            CreateDeviceNode;
} EFI_DEVICE_PATH_UTILITIES_PROTOCOL;

//------------------------------------------------------------------------------

typedef CHAR16* (EFIAPI *EFI_DEVICE_PATH_TO_TEXT_NODE)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DeviceNode, IN BOOLEAN DisplayOnly, IN BOOLEAN AllowShortcuts);
typedef CHAR16* (EFIAPI *EFI_DEVICE_PATH_TO_TEXT_PATH)(IN CONST EFI_DEVICE_PATH_PROTOCOL *DevicePath, IN BOOLEAN DisplayOnly, IN BOOLEAN AllowShortcuts);

typedef struct _EFI_DEVICE_PATH_TO_TEXT_PROTOCOL {
    EFI_DEVICE_PATH_TO_TEXT_NODE                 ConvertDeviceNodeToText;
    EFI_DEVICE_PATH_TO_TEXT_PATH                 ConvertDevicePathToText;
} EFI_DEVICE_PATH_TO_TEXT_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_FROM_TEXT_NODE)(IN CONST CHAR16 *TextDeviceNode);
typedef EFI_DEVICE_PATH_PROTOCOL* (EFIAPI *EFI_DEVICE_PATH_FROM_TEXT_PATH)(IN CONST CHAR16 *TextDevicePath);

typedef struct _EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL {
    EFI_DEVICE_PATH_FROM_TEXT_NODE               ConvertTextToDevicNode;
    EFI_DEVICE_PATH_FROM_TEXT_PATH               ConvertTextToDevicPath;
} EFI_DEVICE_PATH_FROM_TEXT_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_DEVICE_PATH_PROTOCOL
//------------------------------------------------------------------------------
