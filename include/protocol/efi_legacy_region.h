//------------------------------------------------------------------------------
// @file
// EFI Legacy Region Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_LEGACY_REGION_PROTOCOL
#define _H_EFI_LEGACY_REGION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_LEGACY_REGION_PROTOCOL_GUID     { 0x0FC9013A, 0x0568, 0x4BA9, { 0x9B, 0x7E, 0xC9, 0xC3, 0x90, 0xA6, 0x60, 0x9B } }

//------------------------------------------------------------------------------

struct _EFI_LEGACY_REGION_PROTOCOL;
typedef struct _EFI_LEGACY_REGION_PROTOCOL EFI_LEGACY_REGION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION_DECODE)(IN EFI_LEGACY_REGION_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, IN BOOLEAN *On);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION_LOCK)(IN EFI_LEGACY_REGION_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION_BOOT_LOCK)(IN EFI_LEGACY_REGION_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_LEGACY_REGION_UNLOCK)(IN EFI_LEGACY_REGION_PROTOCOL *This, IN UINT32 Start, IN UINT32 Length, OUT UINT32 *Granularity OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_LEGACY_REGION_PROTOCOL {
    EFI_LEGACY_REGION_DECODE           Decode;
    EFI_LEGACY_REGION_LOCK             Lock;
    EFI_LEGACY_REGION_BOOT_LOCK        BootLock;
    EFI_LEGACY_REGION_UNLOCK           UnLock;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_LEGACY_REGION_PROTOCOL
//------------------------------------------------------------------------------
