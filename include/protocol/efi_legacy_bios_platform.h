//------------------------------------------------------------------------------
// @file
// EFI Legacy BIOS Platform Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_BIOS_PLATFORM_PROTOCOL
#define _H_EFI_LEGACY_BIOS_PLATFORM_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_legacy_bios.h>
#include <legacy/efi_compatibility.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_BIOS_PLATFORM_PROTOCOL_GUID   { 0x783658A3, 0x4172, 0x4421, { 0xA2, 0x99, 0xE0, 0x09, 0x07, 0x9C, 0xC, 0xB4 } }

//------------------------------------------------------------------------------

typedef enum _EFI_GET_PLATFORM_INFO_MODE {
    EfiGetPlatformBinaryMpTable = 0,
    EfiGetPlatformBinaryOemIntData = 1,
    EfiGetPlatformBinaryOem16Data = 2,
    EfiGetPlatformBinaryOem32Data = 3,
    EfiGetPlatformBinaryTpmBinary = 4,
    EfiGetPlatformBinarySystemRom = 5,
    EfiGetPlatformPciExpressBase = 6,
    EfiGetPlatformPmmSize = 7,
    EfiGetPlatformEndOpromShadowAddr = 8,
} EFI_GET_PLATFORM_INFO_MODE;

typedef enum _EFI_GET_PLATFORM_HANDLE_MODE {
    EfiGetPlatformVgaHandle = 0,
    EfiGetPlatformIdeHandle = 1,
    EfiGetPlatformIsaBusHandle = 2,
    EfiGetPlatformUsbHandle = 3
} EFI_GET_PLATFORM_HANDLE_MODE;

typedef enum _EFI_GET_PLATFORM_HOOK_MODE {
    EfiPlatformHookPrepareToScanRom = 0,
    EfiPlatformHookShadowServiceRoms = 1,
    EfiPlatformHookAfterRomInit = 2
} EFI_GET_PLATFORM_HOOK_MODE;

typedef struct _EFI_LEGACY_PIRQ_ENTRY {
    UINT8                    Pirq;
    UINT16                   IrqMask;
} EFI_LEGACY_PIRQ_ENTRY;

typedef struct _EFI_LEGACY_IRQ_ROUTING_ENTRY {
    UINT8                    Bus;
    UINT8                    Device;
    EFI_LEGACY_PIRQ_ENTRY    PirqEntry[4];
    UINT8                    Slot;
    UINT8                    Reserved;
} EFI_LEGACY_IRQ_ROUTING_ENTRY;

typedef struct _EFI_LEGACY_PIRQ_TABLE_HEADER {
    UINT32                   Signature;
    UINT8                    MinorVersion;
    UINT8                    MajorVersion;
    UINT16                   TableSize;
    UINT8                    Bus;
    UINT8                    DevFun;
    UINT16                   PciOnlyIrq;
    UINT16                   CompatibleVid;
    UINT16                   CompatibleDid;
    UINT32                   Miniport;
    UINT8                    Reserved[11];
    UINT8                    Checksum;
} EFI_LEGACY_PIRQ_TABLE_HEADER;

typedef struct _EFI_LEGACY_IRQ_PRIORITY_TABLE_ENTRY {
    UINT8                    Irq;
    UINT8                    Used;
} EFI_LEGACY_IRQ_PRIORITY_TABLE_ENTRY;

struct _EFI_LEGACY_BIOS_PLATFORM_PROTOCOL;
typedef struct _EFI_LEGACY_BIOS_PLATFORM_PROTOCOL EFI_LEGACY_BIOS_PLATFORM_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_GET_PLATFORM_INFO)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, IN EFI_GET_PLATFORM_INFO_MODE Mode, IN OUT VOID **Table, IN OUT UINTN *TableSize, IN OUT UINTN *Location, OUT UINTN *Alignment, IN UINT16 LegacySegment, IN UINT16 LegacyOffset);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_GET_PLATFORM_HANDLE)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, IN EFI_GET_PLATFORM_HANDLE_MODE Mode, IN UINT16 Type, OUT EFI_HANDLE **HandleBuffer, OUT UINTN *HandleCount, OUT VOID OPTIONAL **AdditionalData);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_SMM_INIT)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, IN VOID *EfiToCompatibility16BootTable);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_HOOKS)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, IN EFI_GET_PLATFORM_HOOK_MODE Mode, IN UINT16 Type, IN EFI_HANDLE DeviceHandle OPTIONAL, IN OUT UINTN *ShadowAddress OPTIONAL, IN EFI_COMPATIBILITY16_TABLE Compatibility16Table OPTIONAL, OUT VOID **AdditionalData OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_GET_ROUTING_TABLE)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, OUT VOID **RoutingTable, OUT UINTN *RoutingTableEntries, OUT VOID **LocalPirqTable OPTIONAL, OUT UINTN *PirqTableSize OPTIONAL, OUT VOID **LocalIrqPriorityTable OPTIONAL, OUT UINTN *IrqPriorityTableEntries OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_TRANSLATE_PIRQ)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, IN UINTN PciBus, IN UINTN PciDevice, IN UINTN PciFunction, IN OUT UINT8 *Pirq, OUT UINT8 *PciIrq);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_BIOS_PLATFORM_PREPARE_TO_BOOT)(IN EFI_LEGACY_BIOS_PLATFORM_PROTOCOL *This, IN BBS_BBS_DEVICE_PATH *BbsDevicePath, IN VOID *BbsTable, IN UINT32 LoadOptionsSize, IN VOID *LoadOptions, IN VOID *EfiToLegacyBootTable);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_BIOS_PLATFORM_PROTOCOL {
    EFI_LEGACY_BIOS_PLATFORM_GET_PLATFORM_INFO   GetPlatformInfo;
    EFI_LEGACY_BIOS_PLATFORM_GET_PLATFORM_HANDLE GetPlatformHandle;
    EFI_LEGACY_BIOS_PLATFORM_SMM_INIT            SmmInit;
    EFI_LEGACY_BIOS_PLATFORM_HOOKS               PlatformHooks;
    EFI_LEGACY_BIOS_PLATFORM_GET_ROUTING_TABLE   GetRoutingTable;
    EFI_LEGACY_BIOS_PLATFORM_TRANSLATE_PIRQ      TranslatePirq;
    EFI_LEGACY_BIOS_PLATFORM_PREPARE_TO_BOOT     PrepareToBoot;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_BIOS_PLATFORM_PROTOCOL
//------------------------------------------------------------------------------
