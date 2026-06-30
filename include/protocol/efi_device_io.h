//------------------------------------------------------------------------------
// @file
// EFI Device IO Protocol
// ADDED: EFI 1.0
// DEPRECATED: UEFI 2.0
// Replaced by EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DEVICE_IO_PROTOCOL
#define _H_EFI_DEVICE_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_DEVICE_IO_PROTOCOL_GUID    { 0xAF6AC311, 0x84C3, 0x11D2, { 0x8E, 0x3C, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } }
#define DEVICE_IO_PROTOCOL             EFI_DEVICE_IO_PROTOCOL_GUID

//------------------------------------------------------------------------------

typedef enum _EFI_IO_WIDTH {
    IO_UINT8 = 0,
    IO_UINT16 = 1,
    IO_UINT32 = 2,
    IO_UINT64 = 3
} EFI_IO_WIDTH;

typedef enum _EFI_IO_OPERATION_TYPE {
    EfiBusMasterRead,
    EfiBusMasterWrite,
    EfiBusMasterCommonBuffer
} EFI_IO_OPERATION_TYPE;

struct _EFI_DEVICE_IO_INTERFACE;
typedef struct _EFI_DEVICE_IO_INTERFACE EFI_DEVICE_IO_INTERFACE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DEVICE_IO)(IN EFI_DEVICE_IO_INTERFACE *This, IN EFI_IO_WIDTH Width, IN UINT64 Address, IN UINTN Count, IN OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_IO_MAP)(IN EFI_DEVICE_IO_INTERFACE *This, IN EFI_IO_OPERATION_TYPE Operation, IN EFI_PHYSICAL_ADDRESS *HostAddress, IN OUT UINTN *NumberOfBytes, OUT EFI_PHYSICAL_ADDRESS *DeviceAddress, OUT VOID **Mapping);
typedef EFI_STATUS (EFIAPI *EFI_IO_PCI_DEVICE_PATH)(IN EFI_DEVICE_IO_INTERFACE *This, IN UINT64 PciAddress, IN OUT EFI_DEVICE_PATH **PciDevicePath);
typedef EFI_STATUS (EFIAPI *EFI_IO_UNMAP)(IN EFI_DEVICE_IO_INTERFACE *This, IN VOID *Mapping);
typedef EFI_STATUS (EFIAPI *EFI_IO_ALLOCATE_BUFFER)(IN EFI_DEVICE_IO_INTERFACE *This, IN EFI_ALLOCATE_TYPE Type, IN EFI_MEMORY_TYPE MemoryType, IN UINTN Pages, IN OUT EFI_PHYSICAL_ADDRESS *HostAddress);
typedef EFI_STATUS (EFIAPI *EFI_IO_FLUSH)(IN EFI_DEVICE_IO_INTERFACE *This);
typedef EFI_STATUS (EFIAPI *EFI_IO_FREE_BUFFER)(IN EFI_DEVICE_IO_INTERFACE *This, IN UINTN Pages, IN EFI_PHYSICAL_ADDRESS HostAddress);

//------------------------------------------------------------------------------

typedef struct _EFI_IO_ACCESS {
    EFI_DEVICE_IO            Read;
    EFI_DEVICE_IO            Write;
} EFI_IO_ACCESS;

struct _EFI_DEVICE_IO_INTERFACE {
    EFI_IO_ACCESS            Mem;
    EFI_IO_ACCESS            Io;
    EFI_IO_ACCESS            Pci;
    EFI_IO_MAP               Map;
    EFI_IO_PCI_DEVICE_PATH   PciDevicePath;
    EFI_IO_UNMAP             Unmap;
    EFI_IO_ALLOCATE_BUFFER   AllocateBuffer;
    EFI_IO_FLUSH             Flush;
    EFI_IO_FREE_BUFFER       FreeBuffer;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DEVICE_IO_PROTOCOL
//------------------------------------------------------------------------------
