//------------------------------------------------------------------------------
// @file
// EFI Form Browser Protocol
// ADDED: UEFI 2.1
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FORM_BROWSER_PROTOCOL
#define _H_EFI_FORM_BROWSER_PROTOCOL
//------------------------------------------------------------------------------
#include <protocol/efi_hii_database.h>
//------------------------------------------------------------------------------

#define EFI_FORM_BROWSER_PROTOCOL_GUID { 0xE5A1333E, 0xE1B4, 0x4E55, { 0xCE, 0xEB, 0x35, 0xC3, 0xEF, 0x13, 0x34, 0x43 } }

//------------------------------------------------------------------------------

typedef struct _EFI_SCREEN_DESCRIPTOR {
    UINTN          LeftColumn;
    UINTN          RightColumn;
    UINTN          TopRow;
    UINTN          BottomRow;
} EFI_SCREEN_DESCRIPTOR;

struct _EFI_FORM_BROWSER_PROTOCOL;
typedef struct _EFI_FORM_BROWSER_PROTOCOL EFI_FORM_BROWSER_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SEND_FORM)(IN CONST EFI_FORM_BROWSER_PROTOCOL *This, IN EFI_HII_HANDLE *Handle, IN UINTN HandleCount, IN BOOLEAN SingleUse, IN CONST EFI_SCREEN_DESCRIPTOR *ScreenDimensions OPTIONAL, OUT BOOLEAN *ResetRequired OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_BROWSER_CALLBACK )(IN CONST EFI_FORM_BROWSER_PROTOCOL *This, IN OUT UINTN *ResultsDataSize, IN OUT EFI_STRING ResultsData, IN BOOLEAN RetrieveData, IN CONST EFI_GUID *VariableGuid OPTIONAL, IN CONST CHAR16 *VariableName OPTIONAL);

//------------------------------------------------------------------------------

typedef struct _EFI_FORM_BROWSER_PROTOCOL {
    EFI_SEND_FORM                 SendForm;
    EFI_BROWSER_CALLBACK          BrowserCallback;
} EFI_FORM_BROWSER_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_FORM_BROWSER_PROTOCOL
//------------------------------------------------------------------------------
