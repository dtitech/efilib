//------------------------------------------------------------------------------
// @file
// EFI System Management Mode Base Protocol
// ADDED: IPIF for EFI 0.9
// DEPRECATED: PI 1.0 ?
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_SMM_BASE_PROTOCOL
#define _H_EFI_SMM_BASE_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_smm_system_table.h>
#include <protocol/efi_device_path.h>
//------------------------------------------------------------------------------

#define EFI_SMM_BASE_PROTOCOL_GUID          { 0x1390954D, 0xDA95, 0x4227, { 0x93, 0x28, 0x72, 0x82, 0xC2, 0x17, 0xDA, 0xA8 } }

//  EFI SMM Handler Return Code
#define EFI_HANDLER_SUCCESS                 0x0000
#define EFI_HANDLER_CRITICAL_EXIT           0x0001
#define EFI_HANDLER_SOURCE_QUIESCED         0x0002
#define EFI_HANDLER_SOURCE_PENDING          0x0003

//------------------------------------------------------------------------------

struct _EFI_SMM_BASE_PROTOCOL;
typedef struct _EFI_SMM_BASE_PROTOCOL EFI_SMM_BASE_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SMM_CALLBACK_ENTRY_POINT)(IN EFI_HANDLE SmmImageHandle, IN OUT VOID *CommunicationBuffer OPTIONAL, IN OUT UINTN *SourceSize OPTIONAL);

typedef EFI_STATUS (EFIAPI *EFI_SMM_REGISTER_HANDLER)(IN EFI_SMM_BASE_PROTOCOL *This, IN EFI_DEVICE_PATH_PROTOCOL *FilePath, IN VOID *SourceBuffer OPTIONAL, IN UINTN SourceSize, OUT EFI_HANDLE *ImageHandle, IN BOOLEAN LegacyIA32Binary OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMM_UNREGISTER_HANDLER)(IN EFI_SMM_BASE_PROTOCOL *This, IN EFI_HANDLE ImageHandle);
typedef EFI_STATUS (EFIAPI *EFI_SMM_COMMUNICATE)(IN EFI_SMM_BASE_PROTOCOL *This, IN EFI_HANDLE ImageHandle, IN OUT VOID *CommunicationBuffer, IN OUT UINTN *SourceSize);
typedef EFI_STATUS (EFIAPI *EFI_SMM_CALLBACK_SERVICE)(IN EFI_SMM_BASE_PROTOCOL *This, IN EFI_HANDLE SmmImageHandle, IN EFI_SMM_CALLBACK_ENTRY_POINT CallbackAddress, IN BOOLEAN MakeLast OPTIONAL, IN BOOLEAN FloatingPointSave OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_SMM_INSIDE_OUT)(IN EFI_SMM_BASE_PROTOCOL *This, OUT BOOLEAN *InSmm);
typedef EFI_STATUS (EFIAPI *EFI_SMM_ALLOCATE_POOL)(IN EFI_SMM_BASE_PROTOCOL *This, IN EFI_MEMORY_TYPE PoolType, IN UINTN Size, OUT VOID **Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SMM_FREE_POOL)(IN EFI_SMM_BASE_PROTOCOL *This, IN VOID *Buffer);
typedef EFI_STATUS (EFIAPI *EFI_SMM_GET_SMST_LOCATION)(IN EFI_SMM_BASE_PROTOCOL *This, IN OUT EFI_SMM_SYSTEM_TABLE **Smst);

//------------------------------------------------------------------------------

struct _EFI_SMM_BASE_PROTOCOL {
    EFI_SMM_REGISTER_HANDLER      Register;
    EFI_SMM_UNREGISTER_HANDLER    UnRegister;
    EFI_SMM_COMMUNICATE           Communicate;
    EFI_SMM_CALLBACK_SERVICE      RegisterCallback;
    EFI_SMM_INSIDE_OUT            InSmm;
    EFI_SMM_ALLOCATE_POOL         SmmAllocatePool;
    EFI_SMM_FREE_POOL             SmmFreePool;
    EFI_SMM_GET_SMST_LOCATION     GetSmstLocation;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_SMM_BASE_PROTOCOL
//------------------------------------------------------------------------------
