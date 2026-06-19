//------------------------------------------------------------------------------
// @file
// EFI Driver Diagnostics Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDx-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_DRIVER_DIAGNOSTICS_PROTOCOL
#define _H_EFI_DRIVER_DIAGNOSTICS_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
//------------------------------------------------------------------------------

#define EFI_DRIVER_DIAGNOSTICS_PROTOCOL_GUID  { 0x0784924F, 0xE296, 0x11D4, { 0x9A, 0x49, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D } }
#define EFI_DRIVER_DIAGNOSTICS2_PROTOCOL_GUID { 0x4D330321, 0x025F, 0x4AAC, { 0x90, 0xD8, 0x5E, 0xD9, 0x00, 0x17, 0x3B, 0x63 } }

//------------------------------------------------------------------------------

// EFI_DRIVER_DIAGNOSTIC_TYPE
typedef enum _EFI_DRIVER_DIAGNOSTIC_TYPE {
    EfiDriverDiagnosticTypeStandard         = 0,
    EfiDriverDiagnosticTypeExtended         = 1,
    EfiDriverDiagnosticTypeManufacturing    = 2,
    EfiDriverDiagnosticTypeCancel           = 3,
    EfiDriverDiagnosticTypeMaximum
} EFI_DRIVER_DIAGNOSTIC_TYPE;

struct _EFI_DRIVER_DIAGNOSTICS_PROTOCOL;
struct _EFI_DRIVER_DIAGNOSTICS2_PROTOCOL;
typedef struct _EFI_DRIVER_DIAGNOSTICS_PROTOCOL EFI_DRIVER_DIAGNOSTICS_PROTOCOL;
typedef struct _EFI_DRIVER_DIAGNOSTICS2_PROTOCOL EFI_DRIVER_DIAGNOSTICS2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_DRIVER_DIAGNOSTICS_RUN_DIAGNOSTICS)(IN EFI_DRIVER_DIAGNOSTICS_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL, IN EFI_DRIVER_DIAGNOSTIC_TYPE DiagnosticType, IN CHAR8 *Language, OUT EFI_GUID **ErrorType, OUT UINTN *BufferSize, OUT CHAR16 **Buffer); 
typedef EFI_STATUS (EFIAPI *EFI_DRIVER_DIAGNOSTICS2_RUN_DIAGNOSTICS)(IN EFI_DRIVER_DIAGNOSTICS2_PROTOCOL *This, IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE ChildHandle OPTIONAL, IN EFI_DRIVER_DIAGNOSTIC_TYPE DiagnosticType, IN CHAR8 *Language, OUT EFI_GUID **ErrorType, OUT UINTN *BufferSize, OUT CHAR16 **Buffer);

//------------------------------------------------------------------------------

// EFI
struct _EFI_DRIVER_DIAGNOSTICS_PROTOCOL {
    EFI_DRIVER_DIAGNOSTICS_RUN_DIAGNOSTICS       RunDiagnostics;
    CHAR8                                       *SupportedLanguages;
};

// UEFI
struct _EFI_DRIVER_DIAGNOSTICS2_PROTOCOL {
    EFI_DRIVER_DIAGNOSTICS2_RUN_DIAGNOSTICS      RunDiagnostics;
    CHAR8                                       *SupportedLanguages;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_DRIVER_DIAGNOSTICS_PROTOCOL
//------------------------------------------------------------------------------
