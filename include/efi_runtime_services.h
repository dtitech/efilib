//------------------------------------------------------------------------------
// @file
// EFI Runtime Services definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_RUNTIME_SERVICES
#define _H_EFI_RUNTIME_SERVICES
//------------------------------------------------------------------------------
#include <guid/efi_win_certificate.h>
//------------------------------------------------------------------------------

#define EFI_RUNTIME_SERVICES_SIGNATURE      0x56524553544E5552llu
#define EFI_RUNTIME_SERVICES_REVISION       EFI_2_110_SPECIFICATION_VERSION

#define EFI_OPTIONAL_POINTER                               0x00000001

#define EFI_VARIABLE_AUTHENTICATION_3_CERT_ID_SHA256       1
#define EFI_VARIABLE_AUTHENTICATION_3_TIMESTAMP_TYPE       1
#define EFI_VARIABLE_AUTHENTICATION_3_NONCE_TYPE           2

// Variable Attributes
#define EFI_VARIABLE_NON_VOLATILE                          0x00000001
#define EFI_VARIABLE_BOOTSERVICE_ACCESS                    0x00000002
#define EFI_VARIABLE_RUNTIME_ACCESS                        0x00000004
#define EFI_VARIABLE_HARDWARE_ERROR_RECORD                 0x00000008
#define EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS            0x00000010
#define EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS 0x00000020
#define EFI_VARIABLE_APPEND_WRITE                          0x00000040
#define EFI_VARIABLE_ENHANCED_AUTHENTICATED_ACCESS         0x00000080

// Capsule Flags
#define CAPSULE_FLAGS_PERSIST_ACROSS_RESET                 0x00010000
#define CAPSULE_FLAGS_POPULATE_SYSTEM_TABLE                0x00020000
#define CAPSULE_FLAGS_INITIATE_RESET                       0x00040000

//------------------------------------------------------------------------------

typedef enum EFI_RESET_TYPE {
    EfiResetCold,
    EfiResetWarm,
    EfiResetShutdown,
    EfiResetPlatformSpecific
} EFI_RESET_TYPE;

typedef struct _EFI_VARIABLE_AUTHENTICATION_3_CERT_ID {
    UINT8                                   Type;
    UINT32                                  IdSize;
    UINT8                                   Id[];
} EFI_VARIABLE_AUTHENTICATION_3_CERT_ID;

typedef struct _EFI_VARIABLE_AUTHENTICATION_3_NONCE {
    UINT32                                  NonceSize;
    UINT8                                   Nonce[];
}  EFI_VARIABLE_AUTHENTICATION_3_NONCE;

// A counter-based authentication method descriptor template
typedef struct _EFI_VARIABLE_AUTHENTICATION {
    UINT64                                  MonotonicCount;
    WIN_CERTIFICATE_UEFI_GUID               AuthInfo;
} EFI_VARIABLE_AUTHENTICATION;

// A time-based authentication method descriptor template
typedef struct _EFI_VARIABLE_AUTHENTICATION_2 {
    EFI_TIME                                TimeStamp;
    WIN_CERTIFICATE_UEFI_GUID               AuthInfo;
} EFI_VARIABLE_AUTHENTICATION_2;

// An extensible implementation of the Variable Authentication structure.
typedef struct {
    UINT8                                   Version;
    UINT8                                   Type;
    UINT32                                  MetadataSize;
    UINT32                                  Flags;
} EFI_VARIABLE_AUTHENTICATION_3;

typedef struct EFI_CAPSULE_BLOCK_DESCRIPTOR {
    UINT64                                  Length;
    union {
        EFI_PHYSICAL_ADDRESS                DataBlock;
        EFI_PHYSICAL_ADDRESS                ContinuationPointer;
    } Union;
} EFI_CAPSULE_BLOCK_DESCRIPTOR;

typedef struct EFI_CAPSULE_HEADER {
    EFI_GUID                                CapsuleGuid;
    UINT32                                  HeaderSize;
    UINT32                                  Flags;
    UINT32                                  CapsuleImageSize;
} EFI_CAPSULE_HEADER;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_GET_TIME)(OUT EFI_TIME *Time, OUT EFI_TIME_CAPABILITIES *Capabilities);
typedef EFI_STATUS (EFIAPI *EFI_SET_TIME)(IN EFI_TIME *Time);
typedef EFI_STATUS (EFIAPI *EFI_GET_WAKEUP_TIME)(OUT BOOLEAN *Enabled, OUT BOOLEAN *Pending, OUT EFI_TIME *Time);
typedef EFI_STATUS (EFIAPI *EFI_SET_WAKEUP_TIME)(IN BOOLEAN Enable, IN EFI_TIME *Time);
typedef EFI_STATUS (EFIAPI *EFI_SET_VIRTUAL_ADDRESS_MAP)(IN UINTN MemoryMapSize, IN UINTN DescriptorSize, IN UINT32 DescriptorVersion, IN EFI_MEMORY_DESCRIPTOR *VirtualMap);
typedef EFI_STATUS (EFIAPI *EFI_CONVERT_POINTER)(IN UINTN DebugDisposition, IN VOID **Address);
typedef EFI_STATUS (EFIAPI *EFI_GET_VARIABLE)(IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid, OUT UINT32 *Attributes, IN OUT UINTN *DataSize, OUT VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_GET_NEXT_VARIABLE_NAME)(IN OUT UINTN *VariableNameSize, IN OUT CHAR16 *VariableName, IN OUT EFI_GUID *VendorGuid);
typedef EFI_STATUS (EFIAPI *EFI_SET_VARIABLE)(IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid, IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data);
typedef EFI_STATUS (EFIAPI *EFI_GET_NEXT_HIGH_MONO_COUNT)(OUT UINT32 *HighCount);
typedef EFI_STATUS (EFIAPI *EFI_RESET_SYSTEM)(IN EFI_RESET_TYPE ResetType, IN EFI_STATUS ResetStatus, IN UINTN DataSize, IN VOID *ResetData);
typedef EFI_STATUS (EFIAPI *EFI_UPDATE_CAPSULE)(IN EFI_CAPSULE_HEADER **CapsuleHeaderArray, IN UINTN CapsuleCount, IN EFI_PHYSICAL_ADDRESS ScatterGatherList);
typedef EFI_STATUS (EFIAPI *EFI_QUERY_CAPSULE_CAPABILITIES)(IN EFI_CAPSULE_HEADER **CapsuleHeaderArray, IN UINTN CapsuleCount, OUT UINT64 *MaximumCapsuleSize, OUT EFI_RESET_TYPE *ResetType);
typedef EFI_STATUS (EFIAPI *EFI_QUERY_VARIABLE_INFO)(IN UINT32 Attributes, OUT UINT64 *MaximumVariableStorageSize, OUT UINT64 *RemainingVariableStorageSize, OUT UINT64 *MaximumVariableSize);

//------------------------------------------------------------------------------

typedef struct EFI_RUNTIME_SERVICES {
    EFI_TABLE_HEADER                        Hdr;
    EFI_GET_TIME                            GetTime;
    EFI_SET_TIME                            SetTime;
    EFI_GET_WAKEUP_TIME                     GetWakeupTime;
    EFI_SET_WAKEUP_TIME                     SetWakeupTime;
    EFI_SET_VIRTUAL_ADDRESS_MAP             SetVirtualAddressMap;
    EFI_CONVERT_POINTER                     ConvertPointer;
    EFI_GET_VARIABLE                        GetVariable;
    EFI_GET_NEXT_VARIABLE_NAME              GetNextVariableName;
    EFI_SET_VARIABLE                        SetVariable;
    EFI_GET_NEXT_HIGH_MONO_COUNT            GetNextHighMonotonicCount;
    EFI_RESET_SYSTEM                        ResetSystem;
    // UEFI 2.0
    EFI_UPDATE_CAPSULE                      UpdateCapsule;
    EFI_QUERY_CAPSULE_CAPABILITIES          QueryCapsuleCapabilities;
    EFI_QUERY_VARIABLE_INFO                 QueryVariableInfo;
} EFI_RUNTIME_SERVICES;

//------------------------------------------------------------------------------
#endif // _H_EFI_RUNTIME_SERVICES
//------------------------------------------------------------------------------
