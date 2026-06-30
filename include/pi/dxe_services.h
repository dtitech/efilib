//------------------------------------------------------------------------------
// @file
// DXE Services table
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_DXE_SERVICES
#define _H_DXE_SERVICES
//------------------------------------------------------------------------------
#include <pi/pi_def.h>
//------------------------------------------------------------------------------

#define DXE_SERVICES_SIGNATURE              0x565245535F455844ull
#define DXE_SERVICES_REVISION               PI_SPECIFICATION_VERSION

//------------------------------------------------------------------------------

typedef enum _EFI_GCD_MEMORY_TYPE {
    EfiGcdMemoryTypeNonExistent,
    EfiGcdMemoryTypeReserved,
    EfiGcdMemoryTypeSystemMemory,
    EfiGcdMemoryTypeMemoryMappedIo,
    EfiGcdMemoryTypePersistent,
    EfiGcdMemoryTypeMoreReliable,
    EfiGcdMemoryTypeUnaccepted,
    EfiGcdMemoryTypeMaximum
} EFI_GCD_MEMORY_TYPE;

typedef enum _EFI_GCD_ALLOCATE_TYPE {
    EfiGcdAllocateAnySearchBottomUp,
    EfiGcdAllocateMaxAddressSearchBottomUp,
    EfiGcdAllocateAddress,
    EfiGcdAllocateAnySearchTopDown,
    EfiGcdAllocateMaxAddressSearchTopDown,
    EfiGcdMaxAllocateType
} EFI_GCD_ALLOCATE_TYPE;

typedef enum _EFI_GCD_IO_TYPE {
    EfiGcdIoTypeNonExistent,
    EfiGcdIoTypeReserved,
    EfiGcdIoTypeIo,
    EfiGcdIoTypeMaximum
} EFI_GCD_IO_TYPE;

typedef struct _EFI_GCD_MEMORY_SPACE_DESCRIPTOR {
    EFI_PHYSICAL_ADDRESS     BaseAddress;
    UINT64                   Length;
    UINT64                   Capabilities;
    UINT64                   Attributes;
    EFI_GCD_MEMORY_TYPE      GcdMemoryType;
    EFI_HANDLE               ImageHandle;
    EFI_HANDLE               DeviceHandle;
} EFI_GCD_MEMORY_SPACE_DESCRIPTOR;

typedef struct _EFI_GCD_IO_SPACE_DESCRIPTOR {
    EFI_PHYSICAL_ADDRESS     BaseAddress;
    UINT64                   Length;
    EFI_GCD_IO_TYPE          GcdIoType;
    EFI_HANDLE               ImageHandle;
    EFI_HANDLE               DeviceHandle;
} EFI_GCD_IO_SPACE_DESCRIPTOR;

//------------------------------------------------------------------------------

typedef VOID (EFIAPI *DXE_ENTRY_POINT)(IN CONST VOID *HobStart);

typedef EFI_STATUS (EFIAPI *EFI_ADD_MEMORY_SPACE)(IN EFI_GCD_MEMORY_TYPE GcdMemoryType, IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, IN UINT64 Capabilities);
typedef EFI_STATUS (EFIAPI *EFI_ALLOCATE_MEMORY_SPACE)(IN EFI_GCD_ALLOCATE_TYPE GcdAllocateType, IN EFI_GCD_MEMORY_TYPE GcdMemoryType, IN UINTN Alignment, IN UINT64 Length, IN OUT EFI_PHYSICAL_ADDRESS *BaseAddress, IN EFI_HANDLE ImageHandle, IN EFI_HANDLE DeviceHandle OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_FREE_MEMORY_SPACE)(IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length);
typedef EFI_STATUS (EFIAPI *EFI_REMOVE_MEMORY_SPACE)(IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length);
typedef EFI_STATUS (EFIAPI *EFI_GET_MEMORY_SPACE_DESCRIPTOR)(IN EFI_PHYSICAL_ADDRESS BaseAddress, OUT EFI_GCD_MEMORY_SPACE_DESCRIPTOR *Descriptor);
typedef EFI_STATUS (EFIAPI *EFI_SET_MEMORY_SPACE_ATTRIBUTES)(IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, IN UINT64 Attributes);
typedef EFI_STATUS (EFIAPI *EFI_GET_MEMORY_SPACE_MAP)(OUT UINTN *NumberOfDescriptors, OUT EFI_GCD_MEMORY_SPACE_DESCRIPTOR **MemorySpaceMap);
typedef EFI_STATUS (EFIAPI *EFI_ADD_IO_SPACE)(IN EFI_GCD_IO_TYPE GcdIoType, IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length);
typedef EFI_STATUS (EFIAPI *EFI_ALLOCATE_IO_SPACE)(IN EFI_GCD_ALLOCATE_TYPE AllocateType, IN EFI_GCD_IO_TYPE GcdIoType, IN UINTN Alignment, IN UINT64 Length, IN OUT EFI_PHYSICAL_ADDRESS *BaseAddress, IN EFI_HANDLE ImageHandle, IN EFI_HANDLE DeviceHandle OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_FREE_IO_SPACE)(IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length);
typedef EFI_STATUS (EFIAPI *EFI_REMOVE_IO_SPACE)(IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length);
typedef EFI_STATUS (EFIAPI *EFI_GET_IO_SPACE_DESCRIPTOR)(IN EFI_PHYSICAL_ADDRESS BaseAddress, OUT EFI_GCD_IO_SPACE_DESCRIPTOR *Descriptor);
typedef EFI_STATUS (EFIAPI *EFI_GET_IO_SPACE_MAP)(OUT UINTN *NumberOfDescriptors, OUT EFI_GCD_IO_SPACE_DESCRIPTOR **IoSpaceMap);
typedef EFI_STATUS (EFIAPI *EFI_DISPATCH)(VOID);
typedef EFI_STATUS (EFIAPI *EFI_SCHEDULE)(IN EFI_HANDLE FirmwareVolumeHandle, IN CONST EFI_GUID *FileName);
typedef EFI_STATUS (EFIAPI *EFI_TRUST)(IN EFI_HANDLE FirmwareVolumeHandle, IN CONST EFI_GUID *FileName);
typedef EFI_STATUS (EFIAPI *EFI_PROCESS_FIRMWARE_VOLUME)(IN CONST VOID *FirmwareVolumeHeader, IN UINTN Size, OUT EFI_HANDLE *FirmwareVolumeHandle);
typedef EFI_STATUS (EFIAPI *EFI_SET_MEMORY_SPACE_CAPABILITIES)(IN EFI_PHYSICAL_ADDRESS BaseAddress, IN UINT64 Length, IN UINT64 Capabilities);

//------------------------------------------------------------------------------

typedef struct _DXE_SERVICES {
    EFI_TABLE_HEADER                   Hdr;
    // Global Coherency                Domain Services
    EFI_ADD_MEMORY_SPACE               AddMemorySpace;
    EFI_ALLOCATE_MEMORY_SPACE          AllocateMemorySpace;
    EFI_FREE_MEMORY_SPACE              FreeMemorySpace;
    EFI_REMOVE_MEMORY_SPACE            RemoveMemorySpace;
    EFI_GET_MEMORY_SPACE_DESCRIPTOR    GetMemorySpaceDescriptor;
    EFI_SET_MEMORY_SPACE_ATTRIBUTES    SetMemorySpaceAttributes;
    EFI_GET_MEMORY_SPACE_MAP           GetMemorySpaceMap;
    EFI_ADD_IO_SPACE                   AddIoSpace;
    EFI_ALLOCATE_IO_SPACE              AllocateIoSpace;
    EFI_FREE_IO_SPACE                  FreeIoSpace;
    EFI_REMOVE_IO_SPACE                RemoveIoSpace;
    EFI_GET_IO_SPACE_DESCRIPTOR        GetIoSpaceDescriptor;
    EFI_GET_IO_SPACE_MAP               GetIoSpaceMap;
    // Dispatcher Services
    EFI_DISPATCH                       Dispatch;
    EFI_SCHEDULE                       Schedule;
    EFI_TRUST                          Trust;
    // Service to process a single firmware volume found in a capsule
    EFI_PROCESS_FIRMWARE_VOLUME        ProcessFirmwareVolume;
    // Extensions to Global Coherency Domain Services
    EFI_SET_MEMORY_SPACE_CAPABILITIES  SetMemorySpaceCapabilities; // NOT IN PI 1.2
} DXE_SERVICES;

//------------------------------------------------------------------------------
#endif // _H_DXE_SERVICES
//------------------------------------------------------------------------------
