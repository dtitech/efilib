//------------------------------------------------------------------------------
// @file
// EFI Legacy Region 2 Protocol
// ADDED: PI 1.2
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_REGION2_PROTOCOL
#define _H_EFI_LEGACY_REGION2_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_REGION2_PROTOCOL_GUID    { 0x70101EAF, 0x0085, 0x440C, { 0xB3, 0x56, 0x8E, 0xE3, 0x6F, 0xEF, 0x24, 0xF0 } }

//------------------------------------------------------------------------------

typedef enum _EFI_LEGACY_REGION_ATTRIBUTE {
    LegacyRegionDecoded,
    LegacyRegionNotDecoded,
    LegacyRegionWriteEnabled,
    LegacyRegionWriteDisabled,
    LegacyRegionBootLocked,
    LegacyRegionNotLocked
} EFI_LEGACY_REGION_ATTRIBUTE;

typedef struct _EFI_LEGACY_REGION_DESCRIPTOR {
    UINT32                             Start;
    UINT32                             Length;
    EFI_LEGACY_REGION_ATTRIBUTE        Attribute;
    UINT32                             Granularity;
} EFI_LEGACY_REGION_DESCRIPTOR;

struct _EFI_LEGACY_REGION2_PROTOCOL;
typedef struct _EFI_LEGACY_REGION2_PROTOCOL EFI_LEGACY_REGION2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION2_DECODE)(IN EFI_LEGACY_REGION2_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity, IN BOOLEAN *On);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION2_LOCK)(IN EFI_LEGACY_REGION2_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION2_BOOT_LOCK)(IN EFI_LEGACY_REGION2_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION2_UNLOCK)(IN EFI_LEGACY_REGION2_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION2_GET_INFO)(IN EFI_LEGACY_REGION2_PROTOCOL *This, OUT UINT32 *DescriptorCount, OUT EFI_LEGACY_REGION_DESCRIPTOR **Descriptor);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_REGION2_PROTOCOL {
    EFI_LEGACY_REGION2_DECODE          Decode;
    EFI_LEGACY_REGION2_LOCK            Lock;
    EFI_LEGACY_REGION2_BOOT_LOCK       BootLock;
    EFI_LEGACY_REGION2_UNLOCK          UnLock;
    EFI_LEGACY_REGION2_GET_INFO         GetInfo;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_REGION_PROTOCOL
//------------------------------------------------------------------------------
