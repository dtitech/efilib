//------------------------------------------------------------------------------
// @file
// EFI SMBIOS Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMBIOS_PROTOCOL
#define _H_EFI_SMBIOS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_SMBIOS_PROTOCOL_GUID       { 0x03583FF6, 0xCB36, 0x4940, { 0x94, 0x7E, 0xB9, 0xB3, 0x9F, 0x4A, 0xFA, 0xF7 } }

#define EFI_SMBIOS_TYPE_BIOS_INFORMATION                        0
#define EFI_SMBIOS_TYPE_SYSTEM_INFORMATION                      1
#define EFI_SMBIOS_TYPE_BASEBOARD_INFORMATION                   2
#define EFI_SMBIOS_TYPE_SYSTEM_ENCLOSURE                        3
#define EFI_SMBIOS_TYPE_PROCESSOR_INFORMATION                   4
#define EFI_SMBIOS_TYPE_MEMORY_CONTROLLER_INFORMATION           5
#define EFI_SMBIOS_TYPE_MEMORY_MODULE_INFORMATON                6
#define EFI_SMBIOS_TYPE_CACHE_INFORMATION                       7
#define EFI_SMBIOS_TYPE_PORT_CONNECTOR_INFORMATION              8
#define EFI_SMBIOS_TYPE_SYSTEM_SLOTS                            9
#define EFI_SMBIOS_TYPE_ONBOARD_DEVICE_INFORMATION              10
#define EFI_SMBIOS_TYPE_OEM_STRINGS                             11
#define EFI_SMBIOS_TYPE_SYSTEM_CONFIGURATION_OPTIONS            12
#define EFI_SMBIOS_TYPE_BIOS_LANGUAGE_INFORMATION               13
#define EFI_SMBIOS_TYPE_GROUP_ASSOCIATIONS                      14
#define EFI_SMBIOS_TYPE_SYSTEM_EVENT_LOG                        15
#define EFI_SMBIOS_TYPE_PHYSICAL_MEMORY_ARRAY                   16
#define EFI_SMBIOS_TYPE_MEMORY_DEVICE                           17
#define EFI_SMBIOS_TYPE_32BIT_MEMORY_ERROR_INFORMATION          18
#define EFI_SMBIOS_TYPE_MEMORY_ARRAY_MAPPED_ADDRESS             19
#define EFI_SMBIOS_TYPE_MEMORY_DEVICE_MAPPED_ADDRESS            20
#define EFI_SMBIOS_TYPE_BUILT_IN_POINTING_DEVICE                21
#define EFI_SMBIOS_TYPE_PORTABLE_BATTERY                        22
#define EFI_SMBIOS_TYPE_SYSTEM_RESET                            23
#define EFI_SMBIOS_TYPE_HARDWARE_SECURITY                       24
#define EFI_SMBIOS_TYPE_SYSTEM_POWER_CONTROLS                   25
#define EFI_SMBIOS_TYPE_VOLTAGE_PROBE                           26
#define EFI_SMBIOS_TYPE_COOLING_DEVICE                          27
#define EFI_SMBIOS_TYPE_TEMPERATURE_PROBE                       28
#define EFI_SMBIOS_TYPE_ELECTRICAL_CURRENT_PROBE                29
#define EFI_SMBIOS_TYPE_OUT_OF_BAND_REMOTE_ACCESS               30
#define EFI_SMBIOS_TYPE_BOOT_INTEGRITY_SERVICE                  31
#define EFI_SMBIOS_TYPE_SYSTEM_BOOT_INFORMATION                 32
#define EFI_SMBIOS_TYPE_64BIT_MEMORY_ERROR_INFORMATION          33
#define EFI_SMBIOS_TYPE_MANAGEMENT_DEVICE                       34
#define EFI_SMBIOS_TYPE_MANAGEMENT_DEVICE_COMPONENT             35
#define EFI_SMBIOS_TYPE_MANAGEMENT_DEVICE_THRESHOLD_DATA        36
#define EFI_SMBIOS_TYPE_MEMORY_CHANNEL                          37
#define EFI_SMBIOS_TYPE_IPMI_DEVICE_INFORMATION                 38
#define EFI_SMBIOS_TYPE_SYSTEM_POWER_SUPPLY                     39

#define EFI_SMBIOS_TYPE_ADDITIONAL_INFORMATION                  40
#define EFI_SMBIOS_TYPE_ONBOARD_DEVICES_EXTENDED_INFORMATION    41
#define EFI_SMBIOS_TYPE_MANAGEMENT_CONTROLLER_HOST_INTERFACE    42

#define EFI_SMBIOS_TYPE_INACTIVE                                126
#define EFI_SMBIOS_TYPE_END_OF_TABLE                            127
#define EFI_SMBIOS_OEM_BEGIN                                    128
#define EFI_SMBIOS_OEM_END                                      255

//------------------------------------------------------------------------------

typedef UINT8  EFI_SMBIOS_TYPE;
typedef UINT16 EFI_SMBIOS_HANDLE;
typedef UINT8  EFI_SMBIOS_STRING;

typedef struct _EFI_SMBIOS_TABLE_HEADER {
    EFI_SMBIOS_TYPE          Type;
    UINT8                    Length;
    EFI_SMBIOS_HANDLE        Handle;
} EFI_SMBIOS_TABLE_HEADER;

struct _EFI_SMBIOS_PROTOCOL;
typedef struct _EFI_SMBIOS_PROTOCOL EFI_SMBIOS_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMBIOS_ADD)(IN CONST EFI_SMBIOS_PROTOCOL *This, IN EFI_HANDLE ProducerHandle OPTIONAL, IN OUT EFI_SMBIOS_HANDLE *SmbiosHandle, IN EFI_SMBIOS_TABLE_HEADER *Record);
typedef EFI_STATUS (EFIAPI *EFI_SMBIOS_UPDATE_STRING)(IN CONST EFI_SMBIOS_PROTOCOL *This, IN EFI_SMBIOS_HANDLE *SmbiosHandle, IN UINTN *StringNumber, IN CHAR8 *String);
typedef EFI_STATUS (EFIAPI *EFI_SMBIOS_REMOVE)(IN CONST EFI_SMBIOS_PROTOCOL *This, IN EFI_SMBIOS_HANDLE SmbiosHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMBIOS_GET_NEXT)(IN CONST EFI_SMBIOS_PROTOCOL *This, IN OUT EFI_SMBIOS_HANDLE *SmbiosHandle, IN EFI_SMBIOS_TYPE *Type OPTIONAL, OUT EFI_SMBIOS_TABLE_HEADER **Record, OUT EFI_HANDLE *ProducerHandle OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_SMBIOS_PROTOCOL {
    EFI_SMBIOS_ADD                     Add;
    EFI_SMBIOS_UPDATE_STRING           UpdateString;
    EFI_SMBIOS_REMOVE                  Remove;
    EFI_SMBIOS_GET_NEXT                GetNext;
    UINT8                              MajorVersion;
    UINT8                              MinorVersion;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMBIOS_PROTOCOL
//------------------------------------------------------------------------------
