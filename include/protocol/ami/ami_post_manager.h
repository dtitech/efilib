//------------------------------------------------------------------------------
// @file
// AMI Post Manager Protocol
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_AMI_POST_MANAGER
#define _H_AMI_POST_MANAGER
//------------------------------------------------------------------------------
#include <efi_defs.h>
#include <protocol/efi_simple_text_input.h>
#include <protocol/efi_graphics_output.h>
#include <protocol/efi_hii_string.h>
//------------------------------------------------------------------------------

// 8A91B1E1-56C7-4ADC-ABEB-1C2CA1729EFF
#define AMI_POST_MANAGER_PROTOCOL_GUID { 0x8A91B1E1, 0x56C7, 0x4ADC, { 0xAB, 0xEB, 0x1C, 0x2C, 0xA1, 0x72, 0x9E, 0xFF } }

//------------------------------------------------------------------------------

// Coordinate attribute.
typedef enum _AMI_COORD_ATTRIBUTE {
    AttributeLeftTop,
    AttributeCenterTop,
    AttributeRightTop,
    AttributeRightCenter,
    AttributeRightBottom,
    AttributeCenterBottom,
    AttributeLeftBottom,
    AttributeLeftCenter,
    AttributeCenter,
    AttributeCustomised
} AMI_COORD_ATTRIBUTE;

// TSE post status.
typedef enum _AMI_TSE_POST_STATUS {
    BeforePostScreen,        // TSE loaded and yet to go to post screen
    InPostScreen,            // In the post screen
    InQuietBootScreen,       // In the quiet boot screen
    InBootTimeOut,           // Waiting for boot timeout
    EnteringTse,             // Entering TSE
    InTse,                   // Inside TSE
    InBbsPopup,              // Inside BBS popup
    ProceedToBoot            // Outside TSE and booting or in shell
} AMI_TSE_POST_STATUS;

typedef enum _AMI_MSGBOX_EX_CATEGORY {
    catNormal,
    catHelp,
    catQuery,
    catSuccess,
    catWarning,
    catError,
    catHalt,
    catProgress,
    catAttrClearScreen       = 0x1000
} AMI_MSGBOX_EX_CATEGORY;

typedef enum _AMI_POST_MENU_ATTRIBUTE {
    attrFocus                = 0,
    attrNonFocus             = 1,
    attrHidden               = 2,
    attrExitKey              = 3
} AMI_POST_MENU_ATTRIBUTE;

// Window types.
typedef enum _AMI_TSE_WINDOW_TYPE {
    wtypeSetup               = 0,
    wtypePostMenu            = 1
} AMI_TSE_WINDOW_TYPE;

// Message box types.
typedef enum _AMI_MSG_BOX_TYPE {
    btypeNull                = 0,
    btypeOk                  = 1,
    btypeOkCancel            = 2,
    btypeYesNo               = 3,
    btypeCustom              = 4
} AMI_MSG_BOX_TYPE;

// Message box selection results.
typedef enum _AMI_MSG_BOX_RESULT {
    bresOk                   = 0,
    bresCancel               = 1,
    bresYes                  = 0,
    bresNo                   = 1
} AMI_MSG_BOX_RESULT;

// Extended display message attributes.
typedef enum _AMI_POST_MESSAGE_EX_ATTRIBUTE {
    DontAdvanceToNextLine    = 0x00000001U
} AMI_POST_MESSAGE_EX_ATTRIBUTE;

// Progress box states.
typedef enum _AMI_PROGRESS_BOX_STATE {
    BoxStateInit             = 1,
    BoxStateUpdate           = 2,
    BoxStateClose            = 3
} AMI_PROGRESS_BOX_STATE;

typedef struct _AMI_POST_MGR_KEY {
    EFI_INPUT_KEY                           Key;
    UINT32                                  KeyShiftState;
} AMI_POST_MGR_KEY;

typedef VOID (EFIAPI *AMI_POST_MENU_CALLBACK)(IN VOID *Context);

typedef struct _AMI_POST_MENU_TEMPLATE {
    UINT16                                  ItemToken;
    AMI_POST_MGR_KEY                        Key;
    AMI_POST_MENU_CALLBACK                  Callback;
    VOID                                   *CallbackContext;
    UINT8                                   Attribute;
} AMI_POST_MENU_TEMPLATE;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_HANDSHAKE)();
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_MESSAGE)(IN CHAR16 *Message);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_MESSAGE_EX)(IN CHAR16 *Message, IN UINT32 Attribute);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_QUIET_BOOT_MESSAGE)(IN CHAR16 *Message, IN UINTN X, IN UINTN Y, IN INT32 Attribute, IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL Foreground, IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL Background);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_MSGBOX)(IN CHAR16 *Title, IN CHAR16 *Message, IN UINT8 MsgBoxType, OUT UINT8 *Result);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_SWITCH_TO_POST_SCREEN)();
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_SET_CURSOR_POSITION)(IN UINT64 PosX, IN UINT64 PosY);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_GET_CURSOR_POSITION)(OUT UINT64 *PosX, OUT UINT64 PosY);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_INIT_PROGRESS_BAR)(IN UINT64 PosX, IN UINT64 PosY, IN UINT64 Width, IN UINT64 Height, IN UINT64 Delta);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_SET_PROGRESS_BAR_POSITION)();
typedef INT32 (EFIAPI *AMI_POST_MANAGER_POST_STATUS)();
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_INFO_BOX)(IN CHAR16 *Title, IN CHAR16 *Message, IN UINT64 Timeout, OUT EFI_EVENT *Event);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_SET_ATTRIBUTE)(IN UINT8 Attribute);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_MENU)(IN EFI_HII_HANDLE HiiHandle, IN EFI_STRING_ID Title, IN EFI_STRING_ID Legend, IN AMI_POST_MENU_TEMPLATE *MenuData, IN UINT16 MenuCount, OUT UINT16 *Selection);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DISPLAY_MSGBOX_EX)(IN CHAR16 *Title, IN CHAR16 *Message, IN CHAR16 *Legend OPTIONAL, IN UINT32 Category, IN UINT8 Type, IN UINT16 *OptionPtrTokens, IN UINT16 OptionCount, AMI_POST_MGR_KEY *HotKeyList, UINT16 HotKeyListCount, OUT UINT8 *Result, OUT AMI_POST_MGR_KEY *OutKey);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_DRAW_PROGRESS_BAR)(IN UINT8 State, IN CHAR16 *Title, IN CHAR16 *Message, IN CHAR16 *Legend, UINT64 Percent, OUT VOID **Handle, OUT AMI_POST_MGR_KEY *OutKey);
typedef EFI_STATUS (EFIAPI *AMI_POST_MANAGER_GET_ATTRIBUTE)(OUT UINT8 *Attribute);

//------------------------------------------------------------------------------

typedef struct _AMI_POST_MANAGER_PROTOCOL {
    AMI_POST_MANAGER_HANDSHAKE                      Handshake;
    AMI_POST_MANAGER_DISPLAY_MESSAGE                DisplayPostMessage;
    AMI_POST_MANAGER_DISPLAY_MESSAGE_EX             DisplayPostMessageEx;
    AMI_POST_MANAGER_DISPLAY_QUIET_BOOT_MESSAGE     DisplayQuietBootMessage;
    AMI_POST_MANAGER_DISPLAY_MSGBOX                 DisplayMsgBox;
    AMI_POST_MANAGER_SWITCH_TO_POST_SCREEN          SwitchToPostScreen;
    AMI_POST_MANAGER_SET_CURSOR_POSITION            SetCursorPos;
    AMI_POST_MANAGER_GET_CURSOR_POSITION            GetCursorPos;
    AMI_POST_MANAGER_INIT_PROGRESS_BAR              InitProgressBar;
    AMI_POST_MANAGER_SET_PROGRESS_BAR_POSITION      SetProgressBarPosition;
    AMI_POST_MANAGER_POST_STATUS                    GetPostStatus;
    AMI_POST_MANAGER_DISPLAY_INFO_BOX               DisplayInfoBox;
    AMI_POST_MANAGER_SET_ATTRIBUTE                  SetAttribute;
    AMI_POST_MANAGER_DISPLAY_MENU                   DisplayPostMenu;
    AMI_POST_MANAGER_DISPLAY_MSGBOX_EX              DisplayMsgBoxEx;
    AMI_POST_MANAGER_DRAW_PROGRESS_BAR              DisplayProgress;
    AMI_POST_MANAGER_GET_ATTRIBUTE                  GetAttribute;
} AMI_POST_MANAGER_PROTOCOL;
 
//------------------------------------------------------------------------------
#endif // _H_AMI_POST_MANAGER
//------------------------------------------------------------------------------
