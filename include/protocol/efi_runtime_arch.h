//------------------------------------------------------------------------------
// @file
// EFI Runtime Arch Protocol
// ADDED: IPIF for EFI 0.9
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_RUNTIME_ARCH_PROTOCOL
#define _H_EFI_RUNTIME_ARCH_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_boot_services.h>
//------------------------------------------------------------------------------

#define EFI_RUNTIME_ARCH_PROTOCOL_GUID { 0xB7DFB4E1, 0x052F, 0x449F, { 0x87, 0xBE, 0x98, 0x18, 0xFC, 0x91, 0xB7, 0x33 } }

//------------------------------------------------------------------------------

typedef struct _EFI_RUNTIME_IMAGE_ENTRY {
    VOID                    *ImageBase;
    UINT64                   ImageSize;
    VOID                    *RelocationData;
    EFI_HANDLE               Handle;
    EFI_LIST_ENTRY           Link;
} EFI_RUNTIME_IMAGE_ENTRY;

typedef struct _EFI_RUNTIME_EVENT_ENTRY {
    UINT32                   Type;
    EFI_TPL                  NotifyTpl;
    EFI_EVENT_NOTIFY         NotifyFunction;
    VOID                    *NotifyContext;
    EFI_EVENT               *Event;
    EFI_LIST_ENTRY           Link;
} EFI_RUNTIME_EVENT_ENTRY;

struct _EFI_RUNTIME_ARCH_PROTOCOL;
typedef struct _EFI_RUNTIME_ARCH_PROTOCOL EFI_RUNTIME_ARCH_PROTOCOL;

//------------------------------------------------------------------------------

struct _EFI_RUNTIME_ARCH_PROTOCOL {
    EFI_LIST_ENTRY           ImageHead;
    EFI_LIST_ENTRY           EventHead;
    UINTN                    MemoryDescriptorSize;
    UINT32                   MemoryDescriptorVersion;
    UINTN                    MemoryMapSize;
    EFI_MEMORY_DESCRIPTOR   *MemoryMapPhysical;
    EFI_MEMORY_DESCRIPTOR   *MemoryMapVirtual;
    BOOLEAN                  VirtualMode;
    BOOLEAN                  AtRuntime;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_RUNTIME_ARCH_PROTOCOL
//------------------------------------------------------------------------------
