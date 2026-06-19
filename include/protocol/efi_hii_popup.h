//------------------------------------------------------------------------------
// @file
// EFI HII Popup Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_HII_POPUP_PROTOCOL
#define _H_EFI_HII_POPUP_PROTOCOL
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_hii_database.h>
//------------------------------------------------------------------------------

#define EFI_HII_POPUP_PROTOCOL_GUID    { 0x4311EDC0, 0x6054, 0x46D4, { 0x9E, 0x40, 0x89, 0x3E, 0xA9, 0x52, 0xFC, 0xCC } }

//------------------------------------------------------------------------------

typedef enum _EFI_HII_POPUP_STYLE {
    EfiHiiPopupStyleInfo,
    EfiHiiPopupStyleWarning,
    EfiHiiPopupStyleError
} EFI_HII_POPUP_STYLE;

typedef enum _EFI_HII_POPUP_TYPE {
    EfiHiiPopupTypeOk,
    EfiHiiPopupTypeOkCancel,
    EfiHiiPopupTypeYesNo,
    EfiHiiPopupTypeYesNoCancel
} EFI_HII_POPUP_TYPE;

typedef enum _EFI_HII_POPUP_SELECTION {
    EfiHiiPopupSelectionOk,
    EfiHiiPopupSelectionCancel,
    EfiHiiPopupSelectionYes,
    EfiHiiPopupSelectionNo
} EFI_HII_POPUP_SELECTION;

//------------------------------------------------------------------------------

struct _EFI_HII_POPUP_PROTOCOL;
typedef struct _EFI_HII_POPUP_PROTOCOL EFI_HII_POPUP_PROTOCOL;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI * EFI_HII_CREATE_POPUP)(IN EFI_HII_POPUP_PROTOCOL *This, IN EFI_HII_POPUP_STYLE PopupStyle, IN EFI_HII_POPUP_TYPE PopupType, EFI_HII_HANDLE HiiHandle, IN EFI_STRING_ID Message, OUT EFI_HII_POPUP_SELECTION *UserSelection OPTIONAL);

//------------------------------------------------------------------------------

struct _EFI_HII_POPUP_PROTOCOL {
    UINT64                   Revision;
    EFI_HII_CREATE_POPUP     CreatePopup;
};

//------------------------------------------------------------------------------
#endif // _H_EFI_HII_POPUP_PROTOCOL
//------------------------------------------------------------------------------
