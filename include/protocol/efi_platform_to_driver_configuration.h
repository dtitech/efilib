//------------------------------------------------------------------------------
// @file
// EFI Platform to Driver Configuration Protocol
// ADDED: UEFI 2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL
#define _H_EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL_GUID { 0x642CD590, 0x8059, 0x4C0A, { 0xA9, 0x58, 0xC5, 0xEC, 0x07, 0xD2, 0x3C, 0x4B } }

//------------------------------------------------------------------------------

typedef enum _EFI_PLATFORM_CONFIGURATION_ACTION {
  EfiPlatformConfigurationActionNone                  = 0,
  EfiPlatformConfigurationActionStopController        = 1,
  EfiPlatformConfigurationActionRestartController     = 2,
  EfiPlatformConfigurationActionRestartPlatform       = 3,
  EfiPlatformConfigurationActionNvramFailed           = 4,
  EfiPlatformConfigurationActionUnsupportedGuid       = 5,
  EfiPlatformConfigurationActionMaximum
} EFI_PLATFORM_CONFIGURATION_ACTION;

struct _EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL;
typedef struct _EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_PLATFORM_TO_DRIVER_CONFIGURATION_QUERY)(IN EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL, IN UINTN *Instance, OUT EFI_GUID **ParameterTypeGuid, OUT VOID **ParameterBlock, OUT UINTN *ParameterBlockSize);
typedef EFI_STATUS (EFIAPI *EFI_PLATFORM_TO_DRIVER_CONFIGURATION_RESPONSE)(IN EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL, IN UINTN *Instance, IN EFI_GUID *ParameterTypeGuid, IN VOID *ParameterBlock, IN UINTN ParameterBlockSize, IN EFI_PLATFORM_CONFIGURATION_ACTION ConfigurationAction);

//------------------------------------------------------------------------------

struct _EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL {
    EFI_PLATFORM_TO_DRIVER_CONFIGURATION_QUERY        Query;
    EFI_PLATFORM_TO_DRIVER_CONFIGURATION_RESPONSE     Response;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_PLATFORM_TO_DRIVER_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
