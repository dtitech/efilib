//------------------------------------------------------------------------------
// @file
// EFI Driver Configuration Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DRIVER_CONFIGURATION_PROTOCOL
#define _H_EFI_DRIVER_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DRIVER_CONFIGURATION_PROTOCOL_GUID   { 0x107A772B, 0xD5E1, 0x11D4, { 0x9A, 0x46, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define EFI_DRIVER_CONFIGURATION2_PROTOCOL_GUID  { 0xBFD7DC1D, 0x24F1, 0x40D9, { 0x82, 0xE7, 0x2E, 0x09, 0xBB, 0x6B, 0x4E, 0xBE } }

#define EFI_DRIVER_CONFIGURATION_SAFE_DEFAULTS             0x00000000
#define EFI_DRIVER_CONFIGURATION_MANUFACTURING_DEFAULTS    0x00000001
#define EFI_DRIVER_CONFIGURATION_CUSTOM_DEFAULTS           0x00000002
#define EFI_DRIVER_CONFIGURATION_PERORMANCE_DEFAULTS       0x00000003

//------------------------------------------------------------------------------

// _EFI_DRIVER_CONFIGURATION_ACTION_REQUIRED
typedef enum _EFI_DRIVER_CONFIGURATION_ACTION_REQUIRED {
    EfiDriverConfigurationActionNone                  = 0,
    EfiDriverConfigurationActionStopController        = 1,
    EfiDriverConfigurationActionRestartController     = 2,
    EfiDriverConfigurationActionRestartPlatform       = 3,
    EfiDriverConfigurationActionMaximum
} EFI_DRIVER_CONFIGURATION_ACTION_REQUIRED;

struct _EFI_DRIVER_CONFIGURATION_PROTOCOL;
typedef struct _EFI_DRIVER_CONFIGURATION_PROTOCOL EFI_DRIVER_CONFIGURATION_PROTOCOL;
typedef struct _EFI_DRIVER_CONFIGURATION_PROTOCOL EFI_DRIVER_CONFIGURATION2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DRIVER_CONFIGURATION_SET_OPTIONS)(IN EFI_DRIVER_CONFIGURATION_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL, IN CHAR8 *Language, OUT EFI_DRIVER_CONFIGURATION_ACTION_REQUIRED *ActionRequired);
typedef EFI_STATUS (EFIAPI *EFI_DRIVER_CONFIGURATION_OPTIONS_VALID)(IN EFI_DRIVER_CONFIGURATION_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_DRIVER_CONFIGURATION_FORCE_DEFAULTS)(IN EFI_DRIVER_CONFIGURATION_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL, IN UINT32 DefaultType, OUT EFI_DRIVER_CONFIGURATION_ACTION_REQUIRED *ActionRequired);

//------------------------------------------------------------------------------

struct _EFI_DRIVER_CONFIGURATION_PROTOCOL {
    EFI_DRIVER_CONFIGURATION_SET_OPTIONS         SetOptions;
    EFI_DRIVER_CONFIGURATION_OPTIONS_VALID       OptionsValid;
    EFI_DRIVER_CONFIGURATION_FORCE_DEFAULTS      ForceDefaults;
    CHAR8                                       *SupportedLanguages;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DRIVER_CONFIGURATION_PROTOCOL
//------------------------------------------------------------------------------
