//------------------------------------------------------------------------------
// @file
// EFI PCI IO Protocol
// ADDED: EFI 1.10
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PCI_IO_PROTOCOL
#define _H_EFI_PCI_IO_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <efi_boot_services.h>
//------------------------------------------------------------------------------

#define EFI_PCI_IO_PROTOCOL_GUID       { 0x4CF5B200, 0x68B8, 0x4CA5, { 0x9E, 0xEC, 0xB2, 0x3E, 0x3F, 0x50, 0x02, 0x9A } }

#define EFI_PCI_IO_ATTRIBUTE_ISA_MOTHERBOARD_IO       0x0001
#define EFI_PCI_IO_ATTRIBUTE_ISA_IO                   0x0002
#define EFI_PCI_IO_ATTRIBUTE_VGA_PALETTE_IO           0x0004
#define EFI_PCI_IO_ATTRIBUTE_VGA_MEMORY               0x0008
#define EFI_PCI_IO_ATTRIBUTE_VGA_IO                   0x0010
#define EFI_PCI_IO_ATTRIBUTE_IDE_PRIMARY_IO           0x0020
#define EFI_PCI_IO_ATTRIBUTE_IDE_SECONDARY_IO         0x0040
#define EFI_PCI_IO_ATTRIBUTE_MEMORY_WRITE_COMBINE     0x0080
#define EFI_PCI_IO_ATTRIBUTE_IO                       0x0100
#define EFI_PCI_IO_ATTRIBUTE_MEMORY                   0x0200
#define EFI_PCI_IO_ATTRIBUTE_BUS_MASTER               0x0400
#define EFI_PCI_IO_ATTRIBUTE_MEMORY_CACHED            0x0800
#define EFI_PCI_IO_ATTRIBUTE_MEMORY_DISABLE           0x1000
#define EFI_PCI_IO_ATTRIBUTE_EMBEDDED_DEVICE          0x2000
#define EFI_PCI_IO_ATTRIBUTE_EMBEDDED_ROM             0x4000
#define EFI_PCI_IO_ATTRIBUTE_DUAL_ADDRESS_CYCLE       0x8000
#define EFI_PCI_IO_ATTRIBUTE_ISA_IO_16                0x10000
#define EFI_PCI_IO_ATTRIBUTE_VGA_PALETTE_IO_16        0x20000
#define EFI_PCI_IO_ATTRIBUTE_VGA_IO_16                0x40000

//------------------------------------------------------------------------------

typedef enum _EFI_PCI_IO_PROTOCOL_WIDTH {
    EfiPciIoWidthUint8,
    EfiPciIoWidthUint16,
    EfiPciIoWidthUint32,
    EfiPciIoWidthUint64,
    EfiPciIoWidthFifoUint8,
    EfiPciIoWidthFifoUint16,
    EfiPciIoWidthFifoUint32,
    EfiPciIoWidthFifoUint64,
    EfiPciIoWidthFillUint8,
    EfiPciIoWidthFillUint16,
    EfiPciIoWidthFillUint32,
    EfiPciIoWidthFillUint64,
    EfiPciIoWidthMaximum
} EFI_PCI_IO_PROTOCOL_WIDTH;

typedef enum _EFI_PCI_IO_PROTOCOL_OPERATION {
    EfiPciIoOperationBusMasterRead,
    EfiPciIoOperationBusMasterWrite,
    EfiPciIoOperationBusMasterCommonBuffer,
    EfiPciIoOperationMaximum
} EFI_PCI_IO_PROTOCOL_OPERATION;

typedef enum _EFI_PCI_IO_PROTOCOL_ATTRIBUTE_OPERATION {
    EfiPciIoAttributeOperationGet,
    EfiPciIoAttributeOperationSet,
    EfiPciIoAttributeOperationEnable,
    EfiPciIoAttributeOperationDisable,
    EfiPciIoAttributeOperationSupported,
    EfiPciIoAttributeOperationMaximum
} EFI_PCI_IO_PROTOCOL_ATTRIBUTE_OPERATION;

struct _EFI_PCI_IO_PROTOCOL;
typedef struct _EFI_PCI_IO_PROTOCOL EFI_PCI_IO_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_MEM)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_PCI_IO_PROTOCOL_WIDTH Width, IN UINT8 BarIndex, IN UINT64 Offset, IN UINTN Count, IN OUT VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_CONFIG)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_PCI_IO_PROTOCOL_WIDTH Width, IN UINT32 Offset, IN UINTN Count, IN OUT VOID *Buffer);

typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_POLL_IO_MEM)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_PCI_IO_PROTOCOL_WIDTH Width, IN UINT8 BarIndex, IN UINT64 Offset, IN UINT64 Mask, IN UINT64 Value, IN UINT64 Delay, OUT UINT64 *Result);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_COPY_MEM)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_PCI_IO_PROTOCOL_WIDTH Width, IN UINT8 DestBarIndex, IN UINT64 DestOffset, IN UINT8 SrcBarIndex, IN UINT64 SrcOffset, IN UINTN Count);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_MAP)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_PCI_IO_PROTOCOL_OPERATION Operation, IN VOID *HostAddress, IN OUT UINTN *NumberOfBytes, OUT EFI_PHYSICAL_ADDRESS *DeviceAddress, OUT VOID **Mapping);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_UNMAP)(IN EFI_PCI_IO_PROTOCOL *This, IN VOID *Mapping);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_ALLOCATE_BUFFER)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_ALLOCATE_TYPE Type, IN EFI_MEMORY_TYPE MemoryType, IN UINTN Pages, OUT VOID **HostAddress, IN UINT64 Attributes);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_FREE_BUFFER)(IN EFI_PCI_IO_PROTOCOL *This, IN UINTN Pages, IN VOID *HostAddress);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_FLUSH)(IN EFI_PCI_IO_PROTOCOL *This);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_GET_LOCATION)(IN EFI_PCI_IO_PROTOCOL *This, OUT UINTN *SegmentNumber, OUT UINTN *BusNumber, OUT UINTN *DeviceNumber, OUT UINTN *FunctionNumber);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_ATTRIBUTES)(IN EFI_PCI_IO_PROTOCOL *This, IN EFI_PCI_IO_PROTOCOL_ATTRIBUTE_OPERATION Operation, IN UINT64 Attributes, OUT UINT64 *Result OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_GET_BAR_ATTRIBUTES)(IN EFI_PCI_IO_PROTOCOL *This, IN UINT8 BarIndex, OUT UINT64 *Supports OPTIONAL, OUT VOID **Resources OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_PCI_IO_PROTOCOL_SET_BAR_ATTRIBUTES)(IN EFI_PCI_IO_PROTOCOL *This, IN UINT64 Attributes, IN UINT8 BarIndex, IN OUT UINT64 *Offset, IN OUT UINT64 *Length);

//------------------------------------------------------------------------------

typedef struct _EFI_PCI_IO_PROTOCOL_ACCESS {
    EFI_PCI_IO_PROTOCOL_MEM                 Read;
    EFI_PCI_IO_PROTOCOL_MEM                 Write;
} EFI_PCI_IO_PROTOCOL_ACCESS;

typedef struct _EFI_PCI_IO_PROTOCOL_CONFIG_ACCESS {
    EFI_PCI_IO_PROTOCOL_CONFIG              Read;
    EFI_PCI_IO_PROTOCOL_CONFIG              Write;
} EFI_PCI_IO_PROTOCOL_CONFIG_ACCESS;

struct _EFI_PCI_IO_PROTOCOL {
    EFI_PCI_IO_PROTOCOL_POLL_IO_MEM         PollMem;
    EFI_PCI_IO_PROTOCOL_POLL_IO_MEM         PollIo;
    EFI_PCI_IO_PROTOCOL_ACCESS              Mem;
    EFI_PCI_IO_PROTOCOL_ACCESS              Io;
    EFI_PCI_IO_PROTOCOL_CONFIG_ACCESS       Pci;
    EFI_PCI_IO_PROTOCOL_COPY_MEM            CopyMem;
    EFI_PCI_IO_PROTOCOL_MAP                 Map;
    EFI_PCI_IO_PROTOCOL_UNMAP               Unmap;
    EFI_PCI_IO_PROTOCOL_ALLOCATE_BUFFER     AllocateBuffer;
    EFI_PCI_IO_PROTOCOL_FREE_BUFFER         FreeBuffer;
    EFI_PCI_IO_PROTOCOL_FLUSH               Flush;
    EFI_PCI_IO_PROTOCOL_GET_LOCATION        GetLocation;
    EFI_PCI_IO_PROTOCOL_ATTRIBUTES          Attributes;
    EFI_PCI_IO_PROTOCOL_GET_BAR_ATTRIBUTES  GetBarAttributes;
    EFI_PCI_IO_PROTOCOL_SET_BAR_ATTRIBUTES  SetBarAttributes;
    UINT64                                  RomSize;
    VOID                                   *RomImage;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PCI_IO_PROTOCOL
//------------------------------------------------------------------------------
