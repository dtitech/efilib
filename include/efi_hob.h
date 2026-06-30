//------------------------------------------------------------------------------
// @file
// EFI HOB definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HOB
#define _H_EFI_HOB
//------------------------------------------------------------------------------
#include <efi_boot_services.h>
#include <pi/pi_def.h>
#include <pi/pi_boot_mode.h>
//------------------------------------------------------------------------------

#define EFI_HOB_MEMORY_ALLOC_STACK_GUID     { 0x4ED4BF27, 0x4092, 0x42E9, { 0x80, 0x7D, 0x52, 0x7B, 0x1D, 0x00, 0xC9, 0xBD } }
#define EFI_HOB_MEMORY_ALLOC_BSP_STORE_GUID { 0x564B33CD, 0xC92A, 0x4593, { 0x90, 0xBF, 0x24, 0x73, 0xE4, 0x3C, 0x63, 0x22 } }
#define EFI_HOB_MEMORY_ALLOC_MODULE_GUID    { 0xF8E21975, 0x0899, 0x4F58, { 0xA4, 0xBE, 0x55, 0x25, 0xA9, 0xC6, 0xD7, 0x7A } }

#define EFI_SMM_SMRAM_MEMORY_GUID           { 0x6DADF1D1, 0xD4CC, 0x4910, { 0xBB, 0x6E, 0x82, 0xB1, 0xFD, 0x80, 0xFF, 0x3D } }

#define EFI_HOB_TYPE_HANDOFF                               0x0001
#define EFI_HOB_TYPE_MEMORY_ALLOCATION                     0x0002
#define EFI_HOB_TYPE_RESOURCE_DESCRIPTOR                   0x0003
#define EFI_HOB_TYPE_GUID_EXTENSION                        0x0004
#define EFI_HOB_TYPE_FV                                    0x0005
#define EFI_HOB_TYPE_CPU                                   0x0006
#define EFI_HOB_TYPE_MEMORY_POOL                           0x0007
#define EFI_HOB_TYPE_FV2                                   0x0009
#define EFI_HOB_TYPE_LOAD_PEIM_UNUSED                      0x000A
#define EFI_HOB_TYPE_UEFI_CAPSULE                          0x000B
#define EFI_HOB_TYPE_FV3                                   0x000C
#define EFI_HOB_TYPE_UNUSED                                0xFFFE
#define EFI_HOB_TYPE_END_OF_HOB_LIST                       0xFFFF

#define EFI_HOB_HANDOFF_TABLE_VERSION_PI_1_2               0x0009
#define EFI_HOB_HANDOFF_TABLE_VERSION                      0x000A

#define EFI_RESOURCE_SYSTEM_MEMORY                         0x00000000
#define EFI_RESOURCE_MEMORY_MAPPED_IO                      0x00000001
#define EFI_RESOURCE_IO                                    0x00000002
#define EFI_RESOURCE_FIRMWARE_DEVICE                       0x00000003
#define EFI_RESOURCE_MEMORY_MAPPED_IO_PORT                 0x00000004
#define EFI_RESOURCE_MEMORY_RESERVED                       0x00000005
#define EFI_RESOURCE_IO_RESERVED                           0x00000006
#define EFI_RESOURCE_MEMORY_UNACCEPTED                     0x00000007
#define EFI_RESOURCE_MAX_MEMORY_TYPE                       0x00000008

// These types can be ORed together as needed.
// The following attributes are used to describe settings
#define EFI_RESOURCE_ATTRIBUTE_PRESENT                     0x00000001
#define EFI_RESOURCE_ATTRIBUTE_INITIALIZED                 0x00000002
#define EFI_RESOURCE_ATTRIBUTE_TESTED                      0x00000004

#define EFI_RESOURCE_ATTRIBUTE_READ_PROTECTED              0x00000080
#define EFI_RESOURCE_ATTRIBUTE_WRITE_PROTECTED             0x00000100
#define EFI_RESOURCE_ATTRIBUTE_EXECUTION_PROTECTED         0x00000200
#define EFI_RESOURCE_ATTRIBUTE_PERSISTENT                  0x00800000
#define EFI_RESOURCE_ATTRIBUTE_MORE_RELIABLE               0x02000000

// The rest of the attributes are used to describe capabilities
#define EFI_RESOURCE_ATTRIBUTE_SINGLE_BIT_ECC              0x00000008
#define EFI_RESOURCE_ATTRIBUTE_MULTIPLE_BIT_ECC            0x00000010
#define EFI_RESOURCE_ATTRIBUTE_ECC_RESERVED_1              0x00000020
#define EFI_RESOURCE_ATTRIBUTE_ECC_RESERVED_2              0x00000040
#define EFI_RESOURCE_ATTRIBUTE_UNCACHEABLE                 0x00000400
#define EFI_RESOURCE_ATTRIBUTE_WRITE_COMBINEABLE           0x00000800
#define EFI_RESOURCE_ATTRIBUTE_WRITE_THROUGH_CACHEABLE     0x00001000
#define EFI_RESOURCE_ATTRIBUTE_WRITE_BACK_CACHEABLE        0x00002000
#define EFI_RESOURCE_ATTRIBUTE_16_BIT_IO                   0x00004000
#define EFI_RESOURCE_ATTRIBUTE_32_BIT_IO                   0x00008000
#define EFI_RESOURCE_ATTRIBUTE_64_BIT_IO                   0x00010000
#define EFI_RESOURCE_ATTRIBUTE_UNCACHED_EXPORTED           0x00020000
#define EFI_RESOURCE_ATTRIBUTE_READ_ONLY_PROTECTED         0x00040000

#define EFI_RESOURCE_ATTRIBUTE_READ_PROTECTABLE            0x00100000
#define EFI_RESOURCE_ATTRIBUTE_WRITE_PROTECTABLE           0x00200000
#define EFI_RESOURCE_ATTRIBUTE_EXECUTION_PROTECTABLE       0x00400000
#define EFI_RESOURCE_ATTRIBUTE_PERSISTABLE                 0x01000000
#define EFI_RESOURCE_ATTRIBUTE_READ_ONLY_PROTECTABLE       0x00080000
#define EFI_RESOURCE_ATTRIBUTE_ENCRYPTED                   0x04000000
#define EFI_RESOURCE_ATTRIBUTE_SPECIAL_PURPOSE             0x08000000
#define EFI_RESOURCE_ATTRIBUTE_HOT_PLUGGABLE               0x10000000

//------------------------------------------------------------------------------

typedef UINT32 EFI_RESOURCE_TYPE;
typedef UINT32 EFI_RESOURCE_ATTRIBUTE_TYPE;

typedef struct _EFI_HOB_GENERIC_HEADER{
    UINT16                             HobType;
    UINT16                             HobLength;
    UINT32                             Reserved;
} EFI_HOB_GENERIC_HEADER;

typedef struct _EFI_HOB_HANDOFF_INFO_TABLE {
    EFI_HOB_GENERIC_HEADER             Header;
    UINT32                             Version;
    EFI_BOOT_MODE                      BootMode;
    EFI_PHYSICAL_ADDRESS               EfiMemoryTop;
    EFI_PHYSICAL_ADDRESS               EfiMemoryBottom;
    EFI_PHYSICAL_ADDRESS               EfiFreeMemoryTop;
    EFI_PHYSICAL_ADDRESS               EfiFreeMemoryBottom;
    EFI_PHYSICAL_ADDRESS               EfiEndOfHobList;
} EFI_HOB_HANDOFF_INFO_TABLE;

typedef struct _EFI_HOB_MEMORY_ALLOCATION_HEADER {
    EFI_GUID                           Name;
    EFI_PHYSICAL_ADDRESS               MemoryBaseAddress;
    UINT64                             MemoryLength;
    EFI_MEMORY_TYPE                    MemoryType;         // UINT32
    UINT8                              Reserved[4];        // Padding for Itanium® processor family
} EFI_HOB_MEMORY_ALLOCATION_HEADER;

typedef struct _EFI_HOB_MEMORY_ALLOCATION {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_HOB_MEMORY_ALLOCATION_HEADER   AllocDescriptor;
    // Additional data pertaining to the “Name” Guid memory
    // may go here.
} EFI_HOB_MEMORY_ALLOCATION;

typedef struct _EFI_HOB_MEMORY_ALLOCATION_STACK {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_HOB_MEMORY_ALLOCATION_HEADER   AllocDescriptor;
} EFI_HOB_MEMORY_ALLOCATION_STACK;

typedef struct _EFI_HOB_MEMORY_ALLOCATION_BSP_STORE {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_HOB_MEMORY_ALLOCATION_HEADER   AllocDescriptor;
} EFI_HOB_MEMORY_ALLOCATION_BSP_STORE;

typedef struct _EFI_HOB_RESOURCE_DESCRIPTOR {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_GUID                           Owner;
    EFI_RESOURCE_TYPE                  ResourceType;
    EFI_RESOURCE_ATTRIBUTE_TYPE        ResourceAttribute;
    EFI_PHYSICAL_ADDRESS               PhysicalStart;
    UINT64                             ResourceLength;
} EFI_HOB_RESOURCE_DESCRIPTOR;

typedef struct _EFI_HOB_GUID_TYPE {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_GUID                           Name;
} EFI_HOB_GUID_TYPE;

typedef struct _EFI_HOB_FIRMWARE_VOLUME {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_PHYSICAL_ADDRESS               BaseAddress;
    UINT64                             Length;
} EFI_HOB_FIRMWARE_VOLUME;

typedef struct _EFI_HOB_FIRMWARE_VOLUME2 {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_PHYSICAL_ADDRESS               BaseAddress;
    UINT64                             Length;
    EFI_GUID                           FvName;
    EFI_GUID                           FileName;
} EFI_HOB_FIRMWARE_VOLUME2;

typedef struct _EFI_HOB_FIRMWARE_VOLUME3 {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_PHYSICAL_ADDRESS               BaseAddress;
    UINT64                             Length;
    UINT32                             AuthenticationStatus;
    BOOLEAN                            ExtractedFv;
    EFI_GUID                           FvName;
    EFI_GUID                           FileName;
} EFI_HOB_FIRMWARE_VOLUME3;

typedef struct _EFI_HOB_CPU {
    EFI_HOB_GENERIC_HEADER             Header;
    UINT8                              SizeOfMemorySpace;
    UINT8                              SizeOfIoSpace;
    UINT8                              Reserved[6];
} EFI_HOB_CPU;

typedef struct _EFI_HOB_MEMORY_POOL {
    EFI_HOB_GENERIC_HEADER             Header;
} EFI_HOB_MEMORY_POOL;

typedef struct _EFI_HOB_UEFI_CAPSULE {
    EFI_HOB_GENERIC_HEADER             Header;
    EFI_PHYSICAL_ADDRESS               BaseAddress;
    UINT64                             Length;
} EFI_HOB_UEFI_CAPSULE;

typedef struct _EFI_SMRAM_HOB_DESCRIPTOR_BLOCK {
    UINT32                             NumberOfSmmReservedRegions;
    EFI_SMRAM_DESCRIPTOR               Descriptor[1];
} EFI_SMRAM_HOB_DESCRIPTOR_BLOCK;

//------------------------------------------------------------------------------
#endif // _H_EFI_HOB
//------------------------------------------------------------------------------
