//------------------------------------------------------------------------------
// @file
// EFI Form Browser 2 Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_FORM_BROWSER2_PROTOCOL
#define _H_EFI_FORM_BROWSER2_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_database.h>
//------------------------------------------------------------------------------

#define EFI_FORM_BROWSER2_PROTOCOL_GUID          { 0xB9D4C360, 0xBCFB, 0x4F9B, { 0x92, 0x98, 0x53, 0xC1, 0x36, 0x98, 0x22, 0x58 } }

#define EFI_HII_PLATFORM_SETUP_FORMSET_GUID      { 0x93039971, 0x8545, 0x4B04, { 0xB4, 0x5E, 0x32, 0xEB, 0x83, 0x26, 0x04, 0x0E } }
#define EFI_HII_DRIVER_HEALTH_FORMSET_GUID       { 0xF22FC20C, 0x8CF4, 0x45EB, { 0x8E, 0x06, 0xAD, 0x4E, 0x50, 0xB9, 0x5D, 0xD3 } }
#define EFI_HII_USER_CREDENTIAL_FORMSET_GUID     { 0x337F4407, 0x5AEE, 0x4B83, { 0xB2, 0xA7, 0x4E, 0xAD, 0xCA, 0x30, 0x88, 0xCD } }
#define EFI_HII_REST_STYLE_FORMSET_GUID          { 0x790217BD, 0xBECF, 0x485B, { 0x91, 0x70, 0x5F, 0xF7, 0x11, 0x31, 0x8B, 0x27 } }

#define EFI_BROWSER_ACTION_REQUEST_NONE      0
#define EFI_BROWSER_ACTION_REQUEST_RESET     1
#define EFI_BROWSER_ACTION_REQUEST_SUBMIT    2
#define EFI_BROWSER_ACTION_REQUEST_EXIT      3

//------------------------------------------------------------------------------

typedef UINTN EFI_BROWSER_ACTION_REQUEST;

typedef struct _EFI_SCREEN_DESCRIPTOR {
    UINTN          LeftColumn;
    UINTN          RightColumn;
    UINTN          TopRow;
    UINTN          BottomRow;
} EFI_SCREEN_DESCRIPTOR;

//------------------------------------------------------------------------------

struct _EFI_FORM_BROWSER2_PROTOCOL;
typedef struct _EFI_FORM_BROWSER2_PROTOCOL EFI_FORM_BROWSER2_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *EFI_SEND_FORM2)(IN CONST EFI_FORM_BROWSER2_PROTOCOL *This, IN EFI_HII_HANDLE *Handles, IN UINTN HandleCount, IN CONST EFI_GUID *FormsetGuid OPTIONAL, IN EFI_FORM_ID FormId OPTIONAL, IN CONST EFI_SCREEN_DESCRIPTOR *ScreenDimensions OPTIONAL, OUT EFI_BROWSER_ACTION_REQUEST *ActionRequest OPTIONAL);
typedef EFI_STATUS (EFIAPI *EFI_BROWSER_CALLBACK2)(IN CONST EFI_FORM_BROWSER2_PROTOCOL *This, IN OUT UINTN *ResultsDataSize, IN OUT EFI_STRING ResultsData, IN BOOLEAN RetrieveData, IN CONST EFI_GUID *VariableGuid OPTIONAL, IN CONST CHAR16 *VariableName OPTIONAL);

//------------------------------------------------------------------------------

typedef struct _EFI_FORM_BROWSER2_PROTOCOL {
    EFI_SEND_FORM2                     SendForm;
    EFI_BROWSER_CALLBACK2              BrowserCallback;
} EFI_FORM_BROWSER2_PROTOCOL;

//------------------------------------------------------------------------------
#endif // _H_EFI_FORM_BROWSER2_PROTOCOL
//------------------------------------------------------------------------------
